#include "ps4arch/compatibility.hpp"

#include <iostream>
#include <string>

namespace {

void print_usage(const char* executable) {
    std::cerr
        << "Usage: " << executable
        << " --model CUH-1000A --firmware 14.00 --southbridge aeolia\n";
}

} // namespace

int main(int argc, char** argv) {
    ps4arch::ConsoleProfile profile;

    for (int index = 1; index < argc; ++index) {
        const std::string argument = argv[index];
        if (index + 1 >= argc) {
            print_usage(argv[0]);
            return 2;
        }

        const std::string value = argv[++index];
        if (argument == "--model") {
            profile.model = value;
        } else if (argument == "--firmware") {
            profile.firmware = value;
        } else if (argument == "--southbridge") {
            profile.southbridge = ps4arch::parse_southbridge(value);
        } else {
            print_usage(argv[0]);
            return 2;
        }
    }

    if (profile.model.empty()) {
        print_usage(argv[0]);
        return 2;
    }

    const auto report = ps4arch::evaluate_compatibility(profile);
    std::cout << "PS4Arch compatibility report\n"
              << "Model: " << profile.model << "\n"
              << "Firmware: " << (profile.firmware.empty() ? "unknown" : profile.firmware) << "\n"
              << "Southbridge: " << ps4arch::to_string(profile.southbridge) << "\n"
              << "Status: " << ps4arch::to_string(report.status) << "\n"
              << "Launch permitted: " << (report.safe_to_launch ? "yes" : "no") << "\n"
              << report.headline << "\n";

    for (const auto& finding : report.findings) {
        std::cout << "- " << finding << "\n";
    }
    for (const auto& url : report.evidence_urls) {
        std::cout << "Evidence: " << url << "\n";
    }

    return report.status == ps4arch::CompatibilityStatus::Confirmed ? 0 : 1;
}
