#include "ps4arch/background_driver_download.hpp"

#include <cassert>
#include <chrono>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <random>
#include <string>
#include <vector>

namespace {

std::filesystem::path make_temp_directory() {
    std::random_device random;
    const auto suffix = std::to_string(random()) + "-" +
        std::to_string(std::chrono::steady_clock::now().time_since_epoch().count());
    const auto path = std::filesystem::temp_directory_path() /
        ("ps4arch-download-test-" + suffix);
    std::filesystem::create_directories(path);
    return path;
}

void write_text(const std::filesystem::path& path, const std::string& value) {
    std::ofstream output(path, std::ios::binary | std::ios::trunc);
    assert(output.good());
    output.write(value.data(), static_cast<std::streamsize>(value.size()));
    output.close();
    assert(output.good());
}

ps4arch::DriverPackageArtifact fixture_package(
    const std::filesystem::path& directory,
    const std::string& payload) {
    const auto source = directory / "fixture-source.bin";
    write_text(source, payload);
    const auto digest = ps4arch::git_blob_sha1_file(source);
    std::filesystem::remove(source);

    ps4arch::DriverPackageArtifact package;
    package.id = "fixture";
    package.name = "Downloader test fixture";
    package.filename = "fixture.pkg.tar.zst";
    package.url =
        "https://raw.githubusercontent.com/DionKill/ps4-video-archlinux/"
        "051e0e5e0e4cf53a3806d7fb5c57e43111a1fbf4/repo/fixture.pkg.tar.zst";
    package.git_blob_sha1 = digest;
    package.size_bytes = payload.size();
    return package;
}

} // namespace

int main() {
    const auto packages = ps4arch::ps4_fat_liverpool_driver_packages();
    assert(packages.size() == 5);

    std::uint64_t total_bytes = 0;
    for (const auto& package : packages) {
        assert(!package.id.empty());
        assert(package.filename.find(".pkg.tar.zst") != std::string::npos);
        assert(package.architecture == "x86_64");
        assert(package.gpu_family == "Liverpool/Neo");
        assert(package.git_blob_sha1.size() == 40);
        total_bytes += package.size_bytes;
    }
    assert(total_bytes > 30ULL * 1024ULL * 1024ULL);

    const auto directory = make_temp_directory();
    const std::string good_payload = "payload";
    const auto package = fixture_package(directory, good_payload);
    assert(package.git_blob_sha1 == "47d05ff6403c8e6c3cf635ea6eb9263738432773");
    const auto output_directory = directory / "cache";

    int transfer_count = 0;
    ps4arch::DriverTransferFunction fake_transfer =
        [&transfer_count, good_payload](
            const ps4arch::DriverPackageArtifact&,
            const std::filesystem::path& partial,
            const ps4arch::DriverDownloadProgress& progress,
            const std::atomic_bool& cancel) {
            assert(!cancel.load());
            ++transfer_count;
            write_text(partial, good_payload);
            progress(good_payload.size(), good_payload.size());
        };

    ps4arch::BackgroundDriverDownloader downloader(output_directory, fake_transfer);
    std::string error;
    assert(downloader.start({package}, &error));
    downloader.wait();

    auto status = downloader.snapshot();
    assert(status.size() == 1);
    assert(status[0].state == ps4arch::DriverDownloadState::Complete);
    assert(std::filesystem::file_size(output_directory / package.filename) ==
           package.size_bytes);
    assert(transfer_count == 1);

    // A second run verifies and reuses the cached file instead of downloading again.
    assert(downloader.start({package}, &error));
    downloader.wait();
    status = downloader.snapshot();
    assert(status[0].state == ps4arch::DriverDownloadState::Complete);
    assert(status[0].message.find("Already cached") != std::string::npos);
    assert(transfer_count == 1);

    // Same-size tampering must fail the pinned Git blob checksum.
    const auto bad_directory = directory / "bad-cache";
    ps4arch::DriverTransferFunction bad_transfer =
        [](const ps4arch::DriverPackageArtifact&,
           const std::filesystem::path& partial,
           const ps4arch::DriverDownloadProgress& progress,
           const std::atomic_bool&) {
            write_text(partial, "PAYLOAD");
            progress(7, 7);
        };
    ps4arch::BackgroundDriverDownloader bad_downloader(bad_directory, bad_transfer);
    assert(bad_downloader.start({package}, &error));
    bad_downloader.wait();
    const auto bad_status = bad_downloader.snapshot();
    assert(bad_status[0].state == ps4arch::DriverDownloadState::Failed);
    assert(bad_status[0].message.find("checksum mismatch") != std::string::npos);
    assert(!std::filesystem::exists(bad_directory / package.filename));
    assert(!std::filesystem::exists(bad_directory / (package.filename + ".part")));

    // Caller-supplied URLs and paths cannot redirect the downloader elsewhere.
    auto unsafe = package;
    unsafe.filename = "../outside.pkg.tar.zst";
    unsafe.url =
        "https://raw.githubusercontent.com/DionKill/ps4-video-archlinux/"
        "051e0e5e0e4cf53a3806d7fb5c57e43111a1fbf4/repo/../outside.pkg.tar.zst";
    assert(!downloader.start({unsafe}, &error));
    assert(!error.empty());

    // Cancellation must leave no partial file and mark all pending packages cancelled.
    std::atomic_bool transfer_started{false};
    ps4arch::DriverTransferFunction waiting_transfer =
        [&transfer_started](
            const ps4arch::DriverPackageArtifact&,
            const std::filesystem::path&,
            const ps4arch::DriverDownloadProgress&,
            const std::atomic_bool& cancel) {
            transfer_started.store(true);
            while (!cancel.load()) {
                std::this_thread::sleep_for(std::chrono::milliseconds(1));
            }
            throw std::runtime_error("Download cancelled.");
        };
    auto second_package = package;
    second_package.id = "fixture-second";
    second_package.filename = "fixture-second.pkg.tar.zst";
    second_package.url =
        "https://raw.githubusercontent.com/DionKill/ps4-video-archlinux/"
        "051e0e5e0e4cf53a3806d7fb5c57e43111a1fbf4/repo/fixture-second.pkg.tar.zst";
    const auto cancel_directory = directory / "cancel-cache";
    ps4arch::BackgroundDriverDownloader cancel_downloader(
        cancel_directory, waiting_transfer);
    assert(cancel_downloader.start({package, second_package}, &error));
    for (int attempt = 0; attempt < 1000 && !transfer_started.load(); ++attempt) {
        std::this_thread::sleep_for(std::chrono::milliseconds(1));
    }
    assert(transfer_started.load());
    cancel_downloader.cancel();
    cancel_downloader.wait();
    const auto cancel_status = cancel_downloader.snapshot();
    assert(cancel_status.size() == 2);
    assert(cancel_status[0].state == ps4arch::DriverDownloadState::Cancelled);
    assert(cancel_status[1].state == ps4arch::DriverDownloadState::Cancelled);
    assert(!std::filesystem::exists(
        cancel_directory / (package.filename + ".part")));

    std::filesystem::remove_all(directory);
    std::cout << "All background driver download tests passed.\n";
    return 0;
}
