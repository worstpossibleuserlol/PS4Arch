#pragma once

#include <string>
#include <vector>

namespace ps4arch {

enum class DriverArea {
    KernelPlatform,
    Graphics,
    Display,
    Storage,
    Controller,
    Audio,
    Network,
    Bluetooth,
    Thermal
};

enum class DriverEvidence {
    VerifiedForExactProfile,
    VerifiedForOtherProfile,
    Experimental,
    Unknown,
    NotApplicable
};

struct DriverRecord {
    std::string id;
    std::string name;
    DriverArea area = DriverArea::KernelPlatform;
    DriverEvidence evidence = DriverEvidence::Unknown;
    std::string upstream_url;
    std::string note;
    bool installation_allowed = false;
};

const std::vector<DriverRecord>& driver_catalog();
const char* to_string(DriverArea area);
const char* to_string(DriverEvidence evidence);

} // namespace ps4arch
