#pragma once

#include "ps4arch/compatibility.hpp"

#include <string>
#include <vector>

namespace ps4arch {

struct BootArtifactSet {
    std::string loader_id;
    std::string kernel_id;
    std::string initramfs_id;
    std::string rootfs_id;
    std::string kernel_sha256;
    std::string initramfs_sha256;
    std::string rootfs_sha256;
    bool kernel_initramfs_pair_verified = false;
    bool hashes_verified = false;
    bool exact_hardware_firmware_test_passed = false;
    bool external_storage_target_confirmed = false;
    bool user_confirmed_launch = false;
};

struct BootPreflightResult {
    bool launch_allowed = false;
    std::vector<std::string> blockers;
};

// Pure preflight evaluation only. This function never opens devices, writes
// storage, sends a payload, or transfers control to a kernel.
BootPreflightResult evaluate_boot_preflight(
    CompatibilityStatus compatibility,
    const BootArtifactSet& artifacts
);

} // namespace ps4arch
