#include "ps4arch/storage_preflight.hpp"

namespace ps4arch {

StoragePreflightResult validate_storage_target(const StorageTarget& target) {
    StoragePreflightResult result;

    if (target.device_path.empty()) {
        result.blockers.emplace_back("No storage device path was supplied.");
    }
    if (target.model.empty()) {
        result.blockers.emplace_back("The storage device model is unknown.");
    }
    if (target.size_bytes == 0) {
        result.blockers.emplace_back("The storage device capacity is unknown.");
    }
    if (!target.explicitly_selected_by_user) {
        result.blockers.emplace_back("The user has not explicitly selected this device.");
    }
    if (!target.removable) {
        result.blockers.emplace_back("The selected device is not identified as removable.");
    }
    if (target.is_console_internal_storage) {
        result.blockers.emplace_back("Writing to PS4 internal storage is prohibited by default.");
    }
    if (target.mounted) {
        result.blockers.emplace_back("The selected device is mounted; the write preflight is refused.");
    }
    if (target.confirmation_path.empty() ||
        target.confirmation_path != target.device_path) {
        result.blockers.emplace_back(
            "The final confirmation does not exactly match the selected device path.");
    }

    result.approved = result.blockers.empty();
    return result;
}

} // namespace ps4arch
