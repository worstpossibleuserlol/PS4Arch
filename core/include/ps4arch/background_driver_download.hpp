#pragma once

#include <atomic>
#include <cstdint>
#include <filesystem>
#include <functional>
#include <mutex>
#include <string>
#include <thread>
#include <vector>

namespace ps4arch {

struct DriverPackageArtifact {
    std::string id;
    std::string name;
    std::string filename;
    std::string url;
    std::string git_blob_sha1;
    std::uint64_t size_bytes = 0;
    std::string architecture = "x86_64";
    std::string gpu_family = "Liverpool/Neo";
    std::string compatibility_note;
};

enum class DriverDownloadState {
    Queued,
    Downloading,
    Verifying,
    Complete,
    Failed,
    Cancelled
};

struct DriverDownloadStatus {
    std::string id;
    std::string filename;
    DriverDownloadState state = DriverDownloadState::Queued;
    std::uint64_t downloaded_bytes = 0;
    std::uint64_t total_bytes = 0;
    std::string message;
};

using DriverDownloadProgress = std::function<void(std::uint64_t, std::uint64_t)>;
using DriverTransferFunction = std::function<void(
    const DriverPackageArtifact&,
    const std::filesystem::path&,
    const DriverDownloadProgress&,
    const std::atomic_bool&)>;

// Returns a fixed, commit-pinned set of PS4-patched x86_64 graphics packages.
// These target the Liverpool/Neo GPU family; they are not kernel modules.
std::vector<DriverPackageArtifact> ps4_fat_liverpool_driver_packages();

const char* to_string(DriverDownloadState state);

// Computes the Git blob SHA-1 (the same object format exposed by GitHub's
// repository contents API), including the "blob <size>\0" header.
std::string git_blob_sha1_file(const std::filesystem::path& path);

class BackgroundDriverDownloader {
public:
    explicit BackgroundDriverDownloader(
        std::filesystem::path cache_directory,
        DriverTransferFunction transfer = {});
    ~BackgroundDriverDownloader();

    BackgroundDriverDownloader(const BackgroundDriverDownloader&) = delete;
    BackgroundDriverDownloader& operator=(const BackgroundDriverDownloader&) = delete;

    // Starts one background worker. Only HTTPS URLs from the pinned
    // DionKill/ps4-video-archlinux commit are accepted.
    bool start(const std::vector<DriverPackageArtifact>& packages,
               std::string* error = nullptr);
    void cancel();
    void wait();

    bool running() const;
    std::vector<DriverDownloadStatus> snapshot() const;
    const std::filesystem::path& cache_directory() const noexcept;

private:
    void run(std::vector<DriverPackageArtifact> packages);
    void update_status(std::size_t index,
                       DriverDownloadState state,
                       std::uint64_t downloaded,
                       std::uint64_t total,
                       std::string message);

    std::filesystem::path cache_directory_;
    DriverTransferFunction transfer_;
    mutable std::mutex mutex_;
    std::vector<DriverDownloadStatus> statuses_;
    std::thread worker_;
    std::atomic_bool cancel_requested_{false};
    bool running_ = false;
};

} // namespace ps4arch
