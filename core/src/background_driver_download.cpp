#include "ps4arch/background_driver_download.hpp"

#include <curl/curl.h>
#include <openssl/evp.h>

#include <algorithm>
#include <array>
#include <cctype>
#include <fstream>
#include <iomanip>
#include <memory>
#include <mutex>
#include <set>
#include <sstream>
#include <stdexcept>
#include <string>
#include <system_error>
#include <utility>

namespace ps4arch {
namespace {

constexpr const char* kUpstreamCommit =
    "051e0e5e0e4cf53a3806d7fb5c57e43111a1fbf4";
const std::string kPinnedPackagePrefix =
    std::string("https://raw.githubusercontent.com/DionKill/ps4-video-archlinux/") +
    kUpstreamCommit + "/repo/";

bool is_hex_sha1(const std::string& value) {
    return value.size() == 40 &&
        std::all_of(value.begin(), value.end(), [](unsigned char ch) {
            return std::isxdigit(ch) != 0;
        });
}

bool is_safe_filename(const std::string& value) {
    if (value.empty() || value == "." || value == ".." ||
        value.find("..") != std::string::npos) {
        return false;
    }
    return std::all_of(value.begin(), value.end(), [](unsigned char ch) {
        return std::isalnum(ch) != 0 || ch == '.' || ch == '-' || ch == '_';
    });
}

bool valid_package(const DriverPackageArtifact& package, std::string* error) {
    const auto fail = [error](const std::string& message) {
        if (error != nullptr) *error = message;
        return false;
    };

    if (package.id.empty() || package.name.empty()) {
        return fail("Package id and display name are required.");
    }
    if (!is_safe_filename(package.filename) ||
        package.filename.find(".pkg.tar.zst") == std::string::npos) {
        return fail("Package filename is not a safe Arch package filename.");
    }
    if (package.url != kPinnedPackagePrefix + package.filename) {
        return fail("Package URL is not from the pinned PS4 graphics repository commit.");
    }
    if (!is_hex_sha1(package.git_blob_sha1)) {
        return fail("Package is missing a valid pinned Git blob SHA-1.");
    }
    if (package.size_bytes == 0) {
        return fail("Package size must be greater than zero.");
    }
    if (package.architecture != "x86_64") {
        return fail("Only the reviewed x86_64 PS4 package set is supported.");
    }
    return true;
}

struct CurlContext {
    std::ofstream output;
    DriverDownloadProgress progress;
    const std::atomic_bool* cancel = nullptr;
    std::uint64_t expected_size = 0;
    bool write_failed = false;
};

std::size_t curl_write(char* data, std::size_t size, std::size_t count,
                       void* user_data) {
    auto* context = static_cast<CurlContext*>(user_data);
    const std::size_t bytes = size * count;
    if (context == nullptr || context->cancel->load()) return 0;
    context->output.write(data, static_cast<std::streamsize>(bytes));
    if (!context->output) {
        context->write_failed = true;
        return 0;
    }
    return bytes;
}

int curl_progress(void* user_data, curl_off_t total, curl_off_t now,
                  curl_off_t, curl_off_t) {
    auto* context = static_cast<CurlContext*>(user_data);
    if (context == nullptr || context->cancel->load()) return 1;
    if (now > 0 &&
        static_cast<std::uint64_t>(now) > context->expected_size) {
        return 1;
    }
    if (context->progress) {
        const auto safe_total = total > 0 ? static_cast<std::uint64_t>(total) : 0;
        const auto safe_now = now > 0 ? static_cast<std::uint64_t>(now) : 0;
        context->progress(safe_now, safe_total);
    }
    return 0;
}

void curl_transfer(const DriverPackageArtifact& package,
                   const std::filesystem::path& partial_path,
                   const DriverDownloadProgress& progress,
                   const std::atomic_bool& cancel_requested) {
    static std::once_flag curl_init_flag;
    static CURLcode curl_init_result = CURLE_FAILED_INIT;
    std::call_once(curl_init_flag, [] {
        curl_init_result = curl_global_init(CURL_GLOBAL_DEFAULT);
    });
    if (curl_init_result != CURLE_OK) {
        throw std::runtime_error("libcurl initialization failed.");
    }

    CurlContext context;
    context.progress = progress;
    context.cancel = &cancel_requested;
    context.expected_size = package.size_bytes;
    context.output.open(partial_path, std::ios::binary | std::ios::trunc);
    if (!context.output) {
        throw std::runtime_error("Could not create the temporary download file.");
    }

    std::unique_ptr<CURL, decltype(&curl_easy_cleanup)> handle(
        curl_easy_init(), &curl_easy_cleanup);
    if (!handle) {
        throw std::runtime_error("Could not create a libcurl transfer handle.");
    }

    std::array<char, CURL_ERROR_SIZE> error_buffer{};
    curl_easy_setopt(handle.get(), CURLOPT_URL, package.url.c_str());
    curl_easy_setopt(handle.get(), CURLOPT_USERAGENT, "PS4Arch-driver-downloader/1.0");
    curl_easy_setopt(handle.get(), CURLOPT_FOLLOWLOCATION, 1L);
    curl_easy_setopt(handle.get(), CURLOPT_MAXREDIRS, 3L);
    curl_easy_setopt(handle.get(), CURLOPT_PROTOCOLS_STR, "https");
    curl_easy_setopt(handle.get(), CURLOPT_REDIR_PROTOCOLS_STR, "https");
    curl_easy_setopt(handle.get(), CURLOPT_SSL_VERIFYPEER, 1L);
    curl_easy_setopt(handle.get(), CURLOPT_SSL_VERIFYHOST, 2L);
    curl_easy_setopt(handle.get(), CURLOPT_FAILONERROR, 1L);
    curl_easy_setopt(handle.get(), CURLOPT_NOSIGNAL, 1L);
    curl_easy_setopt(handle.get(), CURLOPT_CONNECTTIMEOUT, 30L);
    curl_easy_setopt(handle.get(), CURLOPT_LOW_SPEED_LIMIT, 1024L);
    curl_easy_setopt(handle.get(), CURLOPT_LOW_SPEED_TIME, 60L);
    curl_easy_setopt(handle.get(), CURLOPT_MAXFILESIZE_LARGE,
                     static_cast<curl_off_t>(package.size_bytes));
    curl_easy_setopt(handle.get(), CURLOPT_ERRORBUFFER, error_buffer.data());
    curl_easy_setopt(handle.get(), CURLOPT_WRITEFUNCTION, curl_write);
    curl_easy_setopt(handle.get(), CURLOPT_WRITEDATA, &context);
    curl_easy_setopt(handle.get(), CURLOPT_XFERINFOFUNCTION, curl_progress);
    curl_easy_setopt(handle.get(), CURLOPT_XFERINFODATA, &context);
    curl_easy_setopt(handle.get(), CURLOPT_NOPROGRESS, 0L);

    const CURLcode result = curl_easy_perform(handle.get());
    context.output.flush();
    context.output.close();

    if (cancel_requested.load()) {
        throw std::runtime_error("Download cancelled.");
    }
    if (context.write_failed || !context.output) {
        throw std::runtime_error("Writing the temporary package file failed.");
    }
    if (result != CURLE_OK) {
        const std::string detail = error_buffer.front() != '\0'
            ? error_buffer.data() : curl_easy_strerror(result);
        throw std::runtime_error("HTTPS download failed: " + detail);
    }

    char* effective_url = nullptr;
    curl_easy_getinfo(handle.get(), CURLINFO_EFFECTIVE_URL, &effective_url);
    if (effective_url == nullptr ||
        std::string(effective_url) != package.url) {
        throw std::runtime_error("Download redirected away from its pinned upstream URL.");
    }
}

} // namespace

std::vector<DriverPackageArtifact> ps4_fat_liverpool_driver_packages() {
    return {
        {
            "lib32-libdrm-ps4",
            "32-bit libdrm for PS4 graphics",
            "lib32-libdrm-ps4-2.4.134.r16.gb97cbde1-1-x86_64.pkg.tar.zst",
            kPinnedPackagePrefix + "lib32-libdrm-ps4-2.4.134.r16.gb97cbde1-1-x86_64.pkg.tar.zst",
            "5ccb39d46d7b729faf3a8a4784b9ff57037fd639",
            179619,
            "x86_64",
            "Liverpool/Neo",
            "32-bit userspace support; not required by every application."
        },
        {
            "lib32-mesa-ps4",
            "32-bit Mesa PS4 graphics stack",
            "lib32-mesa-ps4-26.0.8.218186.60e95b78785.d225ad4-1-x86_64.pkg.tar.zst",
            kPinnedPackagePrefix + "lib32-mesa-ps4-26.0.8.218186.60e95b78785.d225ad4-1-x86_64.pkg.tar.zst",
            "ecfdf1526b49db92e5701811d408e280e1491f1d",
            12584873,
            "x86_64",
            "Liverpool/Neo",
            "32-bit userspace support; does not provide a kernel driver."
        },
        {
            "libdrm-ps4",
            "libdrm PS4 graphics interface",
            "libdrm-ps4-2.4.134.r16.gb97cbde1-1-x86_64.pkg.tar.zst",
            kPinnedPackagePrefix + "libdrm-ps4-2.4.134.r16.gb97cbde1-1-x86_64.pkg.tar.zst",
            "67c29a015cd05280ac31485678a8697082a9977e",
            379267,
            "x86_64",
            "Liverpool/Neo",
            "Userspace DRM library; kernel and firmware compatibility are separate."
        },
        {
            "mesa-ps4",
            "Mesa PS4 graphics stack",
            "mesa-ps4-26.0.8.218186.60e95b78785.d225ad4-1-x86_64.pkg.tar.zst",
            kPinnedPackagePrefix + "mesa-ps4-26.0.8.218186.60e95b78785.d225ad4-1-x86_64.pkg.tar.zst",
            "b8064c87e0295313869265f5dd0f9b2ea98a3daf",
            18780946,
            "x86_64",
            "Liverpool/Neo",
            "Patched userspace Mesa package; not evidence of full PS4 Fat boot support."
        },
        {
            "xf86-video-amdgpu-ps4",
            "X.Org AMDGPU PS4 display driver",
            "xf86-video-amdgpu-ps4-25.0.0.r8.g6f55663-1-x86_64.pkg.tar.zst",
            kPinnedPackagePrefix + "xf86-video-amdgpu-ps4-25.0.0.r8.g6f55663-1-x86_64.pkg.tar.zst",
            "b8c351e4fa51ea2bda51a355eefe768be903f370",
            95535,
            "x86_64",
            "Liverpool/Neo",
            "X.Org userspace driver; it does not install or validate the kernel amdgpu module."
        }
    };
}

const char* to_string(DriverDownloadState state) {
    switch (state) {
        case DriverDownloadState::Queued: return "queued";
        case DriverDownloadState::Downloading: return "downloading";
        case DriverDownloadState::Verifying: return "verifying";
        case DriverDownloadState::Complete: return "complete";
        case DriverDownloadState::Failed: return "failed";
        case DriverDownloadState::Cancelled: return "cancelled";
    }
    return "unknown";
}

std::string git_blob_sha1_file(const std::filesystem::path& path) {
    const auto file_size = std::filesystem::file_size(path);
    std::ifstream input(path, std::ios::binary);
    if (!input) {
        throw std::runtime_error("Could not open package for checksum verification.");
    }

    std::unique_ptr<EVP_MD_CTX, decltype(&EVP_MD_CTX_free)> context(
        EVP_MD_CTX_new(), &EVP_MD_CTX_free);
    if (!context || EVP_DigestInit_ex(context.get(), EVP_sha1(), nullptr) != 1) {
        throw std::runtime_error("Could not initialize the Git blob checksum.");
    }

    const std::string header = "blob " + std::to_string(file_size) + std::string(1, '\0');
    if (EVP_DigestUpdate(context.get(), header.data(), header.size()) != 1) {
        throw std::runtime_error("Could not process the Git blob checksum header.");
    }

    std::array<char, 64 * 1024> buffer{};
    while (input) {
        input.read(buffer.data(), static_cast<std::streamsize>(buffer.size()));
        const auto count = input.gcount();
        if (count > 0 &&
            EVP_DigestUpdate(context.get(), buffer.data(),
                             static_cast<std::size_t>(count)) != 1) {
            throw std::runtime_error("Could not process package checksum data.");
        }
    }
    if (!input.eof()) {
        throw std::runtime_error("Reading package for checksum verification failed.");
    }

    std::array<unsigned char, EVP_MAX_MD_SIZE> digest{};
    unsigned int digest_size = 0;
    if (EVP_DigestFinal_ex(context.get(), digest.data(), &digest_size) != 1 ||
        digest_size != 20) {
        throw std::runtime_error("Could not finalize the Git blob checksum.");
    }

    std::ostringstream result;
    result << std::hex << std::setfill('0');
    for (unsigned int index = 0; index < digest_size; ++index) {
        result << std::setw(2) << static_cast<unsigned int>(digest[index]);
    }
    return result.str();
}

BackgroundDriverDownloader::BackgroundDriverDownloader(
    std::filesystem::path cache_directory,
    DriverTransferFunction transfer)
    : cache_directory_(std::move(cache_directory)),
      transfer_(transfer ? std::move(transfer) : curl_transfer) {}

BackgroundDriverDownloader::~BackgroundDriverDownloader() {
    cancel();
    wait();
}

bool BackgroundDriverDownloader::start(
    const std::vector<DriverPackageArtifact>& packages,
    std::string* error) {
    {
        std::lock_guard<std::mutex> lock(mutex_);
        if (running_) {
            if (error != nullptr) *error = "A driver download is already running.";
            return false;
        }
    }
    if (worker_.joinable()) worker_.join();

    if (packages.empty()) {
        if (error != nullptr) *error = "No driver packages were selected.";
        return false;
    }

    std::set<std::string> ids;
    std::set<std::string> filenames;
    for (const auto& package : packages) {
        std::string validation_error;
        if (!valid_package(package, &validation_error)) {
            if (error != nullptr) *error = validation_error;
            return false;
        }
        if (!ids.insert(package.id).second ||
            !filenames.insert(package.filename).second) {
            if (error != nullptr) *error = "Duplicate package id or filename.";
            return false;
        }
    }

    {
        std::lock_guard<std::mutex> lock(mutex_);
        statuses_.clear();
        for (const auto& package : packages) {
            statuses_.push_back({
                package.id,
                package.filename,
                DriverDownloadState::Queued,
                0,
                package.size_bytes,
                "Waiting for the background worker."
            });
        }
        cancel_requested_.store(false);
        running_ = true;
    }

    try {
        worker_ = std::thread(&BackgroundDriverDownloader::run, this, packages);
    } catch (const std::exception& exception) {
        std::lock_guard<std::mutex> lock(mutex_);
        running_ = false;
        statuses_.clear();
        if (error != nullptr) *error = std::string("Could not start background worker: ") + exception.what();
        return false;
    }
    return true;
}

void BackgroundDriverDownloader::cancel() {
    cancel_requested_.store(true);
}

void BackgroundDriverDownloader::wait() {
    if (worker_.joinable()) worker_.join();
}

bool BackgroundDriverDownloader::running() const {
    std::lock_guard<std::mutex> lock(mutex_);
    return running_;
}

std::vector<DriverDownloadStatus> BackgroundDriverDownloader::snapshot() const {
    std::lock_guard<std::mutex> lock(mutex_);
    return statuses_;
}

const std::filesystem::path& BackgroundDriverDownloader::cache_directory() const noexcept {
    return cache_directory_;
}

void BackgroundDriverDownloader::update_status(
    std::size_t index,
    DriverDownloadState state,
    std::uint64_t downloaded,
    std::uint64_t total,
    std::string message) {
    std::lock_guard<std::mutex> lock(mutex_);
    if (index >= statuses_.size()) return;
    statuses_[index].state = state;
    statuses_[index].downloaded_bytes = downloaded;
    if (total > 0) statuses_[index].total_bytes = total;
    statuses_[index].message = std::move(message);
}

void BackgroundDriverDownloader::run(std::vector<DriverPackageArtifact> packages) {
    try {
        std::filesystem::create_directories(cache_directory_);
    } catch (const std::exception& exception) {
        for (std::size_t index = 0; index < packages.size(); ++index) {
            update_status(index, DriverDownloadState::Failed, 0,
                          packages[index].size_bytes,
                          std::string("Could not create driver cache: ") + exception.what());
        }
        std::lock_guard<std::mutex> lock(mutex_);
        running_ = false;
        return;
    }

    for (std::size_t index = 0; index < packages.size(); ++index) {
        const auto& package = packages[index];
        if (cancel_requested_.load()) {
            for (std::size_t pending = index; pending < packages.size(); ++pending) {
                update_status(pending, DriverDownloadState::Cancelled, 0,
                              packages[pending].size_bytes, "Cancelled before download.");
            }
            break;
        }

        const auto final_path = cache_directory_ / package.filename;
        auto partial_path = final_path;
        partial_path += ".part";

        try {
            if (std::filesystem::exists(final_path) &&
                std::filesystem::file_size(final_path) == package.size_bytes &&
                git_blob_sha1_file(final_path) == package.git_blob_sha1) {
                update_status(index, DriverDownloadState::Complete,
                              package.size_bytes, package.size_bytes,
                              "Already cached and checksum verified.");
                continue;
            }

            std::error_code ignored;
            std::filesystem::remove(final_path, ignored);
            std::filesystem::remove(partial_path, ignored);

            update_status(index, DriverDownloadState::Downloading, 0,
                          package.size_bytes, "Downloading from pinned upstream.");
            const auto progress = [this, index, expected = package.size_bytes](
                std::uint64_t downloaded, std::uint64_t total) {
                update_status(index, DriverDownloadState::Downloading,
                              downloaded, total > 0 ? total : expected,
                              "Downloading in background.");
            };
            transfer_(package, partial_path, progress, cancel_requested_);

            if (cancel_requested_.load()) {
                std::filesystem::remove(partial_path, ignored);
                update_status(index, DriverDownloadState::Cancelled, 0,
                              package.size_bytes, "Download cancelled.");
                for (std::size_t pending = index + 1; pending < packages.size(); ++pending) {
                    update_status(pending, DriverDownloadState::Cancelled, 0,
                                  packages[pending].size_bytes, "Cancelled before download.");
                }
                break;
            }

            update_status(index, DriverDownloadState::Verifying,
                          std::filesystem::file_size(partial_path),
                          package.size_bytes, "Verifying size and pinned Git blob checksum.");

            const auto actual_size = std::filesystem::file_size(partial_path);
            if (actual_size != package.size_bytes) {
                throw std::runtime_error("Downloaded file size does not match the pinned upstream file.");
            }
            const auto actual_sha1 = git_blob_sha1_file(partial_path);
            if (actual_sha1 != package.git_blob_sha1) {
                throw std::runtime_error("Git blob checksum mismatch; the partial download was rejected.");
            }

            std::filesystem::rename(partial_path, final_path);
            update_status(index, DriverDownloadState::Complete,
                          package.size_bytes, package.size_bytes,
                          "Downloaded and checksum verified; not installed.");
        } catch (const std::exception& exception) {
            std::error_code ignored;
            std::filesystem::remove(partial_path, ignored);
            if (cancel_requested_.load()) {
                update_status(index, DriverDownloadState::Cancelled, 0,
                              package.size_bytes, "Download cancelled.");
                for (std::size_t pending = index + 1; pending < packages.size(); ++pending) {
                    update_status(pending, DriverDownloadState::Cancelled, 0,
                                  packages[pending].size_bytes, "Cancelled before download.");
                }
                break;
            }
            update_status(index, DriverDownloadState::Failed, 0,
                          package.size_bytes, exception.what());
        }
    }

    std::lock_guard<std::mutex> lock(mutex_);
    running_ = false;
}

} // namespace ps4arch
