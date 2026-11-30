#include "ps4arch/compatibility.hpp"

#include <algorithm>
#include <cctype>

namespace ps4arch {
namespace {

std::string lowercase(std::string value) {
    std::transform(value.begin(), value.end(), value.begin(),
        [](unsigned char ch) { return static_cast<char>(std::tolower(ch)); });
    return value;
}

bool starts_with(const std::string& value, const std::string& prefix) {
    return value.size() >= prefix.size() &&
           value.compare(0, prefix.size(), prefix) == 0;
}

} // namespace

Southbridge parse_southbridge(const std::string& value) {
    const auto normalized = lowercase(value);
    if (normalized == "aeolia") return Southbridge::Aeolia;
    if (normalized == "belize") return Southbridge::Belize;
    if (normalized == "baikal") return Southbridge::Baikal;
    return Southbridge::Unknown;
}

const char* to_string(Southbridge value) {
    switch (value) {
        case Southbridge::Aeolia: return "Aeolia";
        case Southbridge::Belize: return "Belize";
        case Southbridge::Baikal: return "Baikal";
        default: return "Unknown";
    }
}

const char* to_string(CompatibilityStatus value) {
    switch (value) {
        case CompatibilityStatus::Confirmed: return "confirmed";
        case CompatibilityStatus::Partial: return "partial";
        case CompatibilityStatus::Untested: return "untested";
        case CompatibilityStatus::Incompatible: return "incompatible";
        default: return "unknown";
    }
}

CompatibilityReport evaluate_compatibility(const ConsoleProfile& profile) {
    CompatibilityReport report;

    const bool fat_10xx = starts_with(profile.model, "CUH-10");
    const bool fat_11xx = starts_with(profile.model, "CUH-11");
    const bool known_aeolia_family = fat_10xx || fat_11xx;

    if (known_aeolia_family) {
        report.status = CompatibilityStatus::Untested;
        report.headline = "Aeolia hardware detected; an exact PS4Arch boot combination is not validated.";
        report.findings.emplace_back(
            "CUH-10xx and CUH-11xx are treated as Aeolia-family models in the reviewed PS4 Linux references.");
        report.findings.emplace_back(
            "The Linux psX project's PS4 status table marks Aeolia kernel, graphics, network, audio, and power results as untested.");
        report.findings.emplace_back(
            "The reviewed X-F1REBALL-X Arch distribution guide marks CUH-10xx/Aeolia as untested.");
        report.findings.emplace_back(
            "A separate 6.15.4 kernel fork lists some Aeolia models, but does not provide an exact validation record for this profile.");

        if (profile.southbridge != Southbridge::Unknown &&
            profile.southbridge != Southbridge::Aeolia) {
            report.findings.emplace_back(
                "The supplied southbridge conflicts with the CUH-10xx family mapping; verify the hardware identification.");
        }

        if (profile.model == "CUH-1000A" && profile.firmware == "14.00") {
            report.findings.emplace_back(
                "CUH-1000A on firmware 14.00 has no exact confirmed test record in the reviewed sources.");
            report.findings.emplace_back(
                "The X-F1REBALL-X guide documents its loader for firmware 5.05–13.52; that range does not confirm firmware 14.00.");
        } else if (profile.firmware.empty()) {
            report.findings.emplace_back(
                "Firmware version was not supplied, so firmware-specific loader support cannot be assessed.");
        }

        report.evidence_urls = {
            "https://github.com/meerzulee/linux-psx",
            "https://github.com/X-F1REBALL-X/PS4-Linux",
            "https://github.com/danyboy666/ps4-linux-12xx"
        };
        report.safe_to_launch = false;
        return report;
    }

    report.status = CompatibilityStatus::Unknown;
    report.headline = "No exact hardware test record is available for the supplied profile.";
    report.findings.emplace_back(
        "PS4Arch does not infer compatibility from a similar console model or a kernel filename.");
    if (profile.model.empty()) {
        report.findings.emplace_back("Console model is missing.");
    }
    if (profile.firmware.empty()) {
        report.findings.emplace_back("Firmware version is missing.");
    }
    if (profile.southbridge == Southbridge::Unknown) {
        report.findings.emplace_back("Southbridge is unknown.");
    }
    report.safe_to_launch = false;
    return report;
}

} // namespace ps4arch
