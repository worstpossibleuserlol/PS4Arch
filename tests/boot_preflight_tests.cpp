#include "ps4arch/boot_preflight.hpp"

#include <cassert>
#include <iostream>
#include <string>

namespace {

ps4arch::BootArtifactSet complete_artifacts() {
    ps4arch::BootArtifactSet artifacts;
    artifacts.loader_id = "loader:test-pinned";
    artifacts.kernel_id = "kernel:test-pinned";
    artifacts.initramfs_id = "initramfs:matched-pair";
    artifacts.rootfs_id = "rootfs:test-pinned";
    artifacts.kernel_sha256 = std::string(64, 'a');
    artifacts.initramfs_sha256 = std::string(64, 'b');
    artifacts.rootfs_sha256 = std::string(64, 'c');
    artifacts.kernel_initramfs_pair_verified = true;
    artifacts.hashes_verified = true;
    artifacts.exact_hardware_firmware_test_passed = true;
    artifacts.external_storage_target_confirmed = true;
    artifacts.user_confirmed_launch = true;
    return artifacts;
}

} // namespace

int main() {
    using namespace ps4arch;

    const auto artifacts = complete_artifacts();

    const auto untested = evaluate_boot_preflight(
        CompatibilityStatus::Untested, artifacts);
    assert(!untested.launch_allowed);
    assert(!untested.blockers.empty());

    const auto confirmed = evaluate_boot_preflight(
        CompatibilityStatus::Confirmed, artifacts);
    assert(confirmed.launch_allowed);
    assert(confirmed.blockers.empty());

    auto missing_hash = artifacts;
    missing_hash.rootfs_sha256.clear();
    const auto hash_report = evaluate_boot_preflight(
        CompatibilityStatus::Confirmed, missing_hash);
    assert(!hash_report.launch_allowed);

    auto invalid_hash = artifacts;
    invalid_hash.rootfs_sha256 = "not-a-sha256";
    const auto invalid_hash_report = evaluate_boot_preflight(
        CompatibilityStatus::Confirmed, invalid_hash);
    assert(!invalid_hash_report.launch_allowed);

    auto mismatched_pair = artifacts;
    mismatched_pair.kernel_initramfs_pair_verified = false;
    const auto pair_report = evaluate_boot_preflight(
        CompatibilityStatus::Confirmed, mismatched_pair);
    assert(!pair_report.launch_allowed);

    std::cout << "All PS4Arch boot preflight tests passed.\n";
    return 0;
}
