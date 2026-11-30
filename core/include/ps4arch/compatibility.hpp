#pragma once

#include <string>
#include <vector>

namespace ps4arch {

enum class Southbridge {
    Unknown,
    Aeolia,
    Belize,
    Baikal
};

enum class CompatibilityStatus {
    Confirmed,
    Partial,
    Untested,
    Unknown,
    Incompatible
};

struct ConsoleProfile {
    std::string model;
    std::string firmware;
    Southbridge southbridge = Southbridge::Unknown;
};

struct CompatibilityReport {
    CompatibilityStatus status = CompatibilityStatus::Unknown;
    std::string headline;
    std::vector<std::string> findings;
    std::vector<std::string> evidence_urls;
    bool safe_to_launch = false;
};

Southbridge parse_southbridge(const std::string& value);
const char* to_string(Southbridge value);
const char* to_string(CompatibilityStatus value);

// Conservative by design: the function only reports Confirmed when an exact
// test record exists. Unknown or untested combinations never become launchable.
CompatibilityReport evaluate_compatibility(const ConsoleProfile& profile);

} // namespace ps4arch
