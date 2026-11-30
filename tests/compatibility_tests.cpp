#include "ps4arch/compatibility.hpp"

#include <cassert>
#include <iostream>
#include <string>

int main() {
    using namespace ps4arch;

    const ConsoleProfile user_console{"CUH-1000A", "14.00", Southbridge::Aeolia};
    const auto user_report = evaluate_compatibility(user_console);
    assert(user_report.status == CompatibilityStatus::Untested);
    assert(!user_report.safe_to_launch);
    assert(!user_report.findings.empty());
    assert(user_report.evidence_urls.size() >= 2);

    const ConsoleProfile missing_data{"", "", Southbridge::Unknown};
    const auto missing_report = evaluate_compatibility(missing_data);
    assert(missing_report.status == CompatibilityStatus::Unknown);
    assert(!missing_report.safe_to_launch);

    const ConsoleProfile mismatch{"CUH-1000A", "14.00", Southbridge::Belize};
    const auto mismatch_report = evaluate_compatibility(mismatch);
    bool found_conflict = false;
    for (const auto& finding : mismatch_report.findings) {
        if (finding.find("conflicts") != std::string::npos) {
            found_conflict = true;
        }
    }
    assert(found_conflict);

    assert(parse_southbridge("AEOLIA") == Southbridge::Aeolia);
    assert(parse_southbridge("unknown-value") == Southbridge::Unknown);

    std::cout << "All PS4Arch compatibility tests passed.\n";
    return 0;
}
