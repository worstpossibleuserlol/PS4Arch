#include "ps4arch/background_driver_download.hpp"

#include <chrono>
#include <filesystem>
#include <iostream>
#include <string>
#include <thread>

namespace {

void print_usage(const char* program) {
    std::cout
        << "Usage: " << program << " --profile ps4-fat-liverpool [--output DIRECTORY]\n"
        << "Downloads pinned PS4 Liverpool/Neo Arch graphics packages in a background worker.\n"
        << "Packages are cached only; nothing is installed or written to a console drive.\n";
}

} // namespace

int main(int argc, char** argv) {
    std::string profile;
    std::filesystem::path output = "PS4Arch-DriverCache";

    for (int index = 1; index < argc; ++index) {
        const std::string argument = argv[index];
        if (argument == "--help" || argument == "-h") {
            print_usage(argv[0]);
            return 0;
        }
        if (argument == "--profile" && index + 1 < argc) {
            profile = argv[++index];
            continue;
        }
        if (argument == "--output" && index + 1 < argc) {
            output = argv[++index];
            continue;
        }
        std::cerr << "Unknown or incomplete option: " << argument << "\n";
        print_usage(argv[0]);
        return 2;
    }

    if (profile != "ps4-fat-liverpool") {
        std::cerr << "A supported profile is required: ps4-fat-liverpool.\n";
        print_usage(argv[0]);
        return 2;
    }

    std::cout
        << "PS4Arch background graphics package download\n"
        << "Target: PS4 Fat / Liverpool GPU family (x86_64 userspace packages)\n"
        << "Important: this only fetches userspace graphics packages. It does not\n"
        << "validate Aeolia/Belize kernel support, install packages, or make Linux boot.\n"
        << "Cache: " << output.string() << "\n\n";

    ps4arch::BackgroundDriverDownloader downloader(output);
    std::string error;
    const auto packages = ps4arch::ps4_fat_liverpool_driver_packages();
    if (!downloader.start(packages, &error)) {
        std::cerr << "Could not start downloader: " << error << "\n";
        return 1;
    }

    while (downloader.running()) {
        const auto statuses = downloader.snapshot();
        for (const auto& status : statuses) {
            std::cout << "\r[" << ps4arch::to_string(status.state) << "] "
                      << status.filename << " "
                      << status.downloaded_bytes << "/" << status.total_bytes
                      << " bytes                                      \n";
        }
        std::this_thread::sleep_for(std::chrono::milliseconds(500));
    }
    downloader.wait();

    bool failed = false;
    std::cout << "\nDownload results:\n";
    for (const auto& status : downloader.snapshot()) {
        std::cout << "- " << status.filename << ": "
                  << ps4arch::to_string(status.state)
                  << " — " << status.message << "\n";
        if (status.state != ps4arch::DriverDownloadState::Complete) {
            failed = true;
        }
    }

    if (failed) {
        std::cerr << "\nOne or more packages were not downloaded and verified. "
                     "No package was installed.\n";
        return 1;
    }

    std::cout << "\nAll selected packages are cached and checksum-verified. "
                 "They have not been installed.\n";
    return 0;
}
