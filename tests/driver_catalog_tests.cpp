#include "ps4arch/driver_catalog.hpp"

#include <cassert>
#include <iostream>
#include <set>

int main() {
    const auto& records = ps4arch::driver_catalog();
    assert(records.size() >= 8);

    std::set<std::string> ids;
    for (const auto& record : records) {
        assert(!record.id.empty());
        assert(!record.name.empty());
        assert(!record.upstream_url.empty());
        assert(ids.insert(record.id).second);
        // The registry is descriptive only until the exact hardware profile
        // and artifact licenses are verified.
        assert(!record.installation_allowed);
    }

    std::cout << "All PS4Arch driver catalog tests passed.\n";
    return 0;
}
