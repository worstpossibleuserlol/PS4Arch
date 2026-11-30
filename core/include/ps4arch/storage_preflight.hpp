#pragma once

#include <cstdint>
#include <string>
#include <vector>

namespace ps4arch {

struct StorageTarget {
    std::string device_path;
    std::string model;
    std::uint64_t size_bytes = 0;
    bool removable = false;
    bool mounted = false;
    bool is_console_internal_storage = false;
    bool explicitly_selected_by_user = false;
    std::string confirmation_path;
};

struct StoragePreflightResult {
    bool approved = false;
    std::vector<std::string> blockers;
};

// Validates a proposed external target only. It never opens, formats, mounts,
// partitions, or writes to a storage device.
StoragePreflightResult validate_storage_target(const StorageTarget& target);

} // namespace ps4arch
