#include "ps4arch/boot_preflight.hpp"

#include <cctype>

namespace ps4arch {
namespace {

bool is_sha256(const std::string& value) {
    if (value.size() != 64) {
        return false;
    }
    for (const unsigned char ch : value) {
        if (!std::isxdigit(ch)) {
            return false;
        }
    }
    return true;
}

} // namespace

BootPreflightResult evaluate_boot_preflight(
    CompatibilityStatus compatibility,
    const BootArtifactSet& artifacts
) {
    BootPreflightResult result;

    if (compatibility != CompatibilityStatus::Confirmed) {
        result.blockers.emplace_back(
            "The exact hardware and firmware profile is not confirmed.");
    }

    if (artifacts.loader_id.empty()) {
        result.blockers.emplace_back("No pinned loader artifact is selected.");
    }
    if (artifacts.kernel_id.empty()) {
        result.blockers.emplace_back("No pinned kernel artifact is selected.");
    }
    if (artifacts.initramfs_id.empty()) {
        result.blockers.emplace_back("No matching initramfs artifact is selected.");
    }
    if (artifacts.rootfs_id.empty()) {
        result.blockers.emplace_back("No root filesystem artifact is selected.");
    }

    if (!is_sha256(artifacts.kernel_sha256) ||
        !is_sha256(artifacts.initramfs_sha256) ||
        !is_sha256(artifacts.rootfs_sha256)) {
        result.blockers.emplace_back(
            "Each kernel, initramfs, and rootfs SHA-256 must be exactly 64 hexadecimal characters.");
    }

    if (!artifacts.kernel_initramfs_pair_verified) {
        result.blockers.emplace_back(
            "The kernel and initramfs pair has not been verified together.");
    }
    if (!artifacts.hashes_verified) {
        result.blockers.emplace_back(
            "Artifact checksums have not been cryptographically verified by the artifact adapter.");
    }
    if (!artifacts.exact_hardware_firmware_test_passed) {
        result.blockers.emplace_back(
            "No successful test record exists for this exact model and firmware.");
    }
    if (!artifacts.external_storage_target_confirmed) {
        result.blockers.emplace_back(
            "An explicit external storage target has not been confirmed.");
    }
    if (!artifacts.user_confirmed_launch) {
        result.blockers.emplace_back(
            "The user has not confirmed the final launch summary.");
    }

    result.launch_allowed = result.blockers.empty();
    return result;
}

} // namespace ps4arch
