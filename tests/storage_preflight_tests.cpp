#include "ps4arch/storage_preflight.hpp"

#include <cassert>
#include <iostream>

namespace {

ps4arch::StorageTarget external_drive() {
    ps4arch::StorageTarget target;
    target.device_path = "/dev/example-usb";
    target.model = "External USB SSD";
    target.size_bytes = 500ULL * 1000ULL * 1000ULL * 1000ULL;
    target.removable = true;
    target.mounted = false;
    target.is_console_internal_storage = false;
    target.explicitly_selected_by_user = true;
    target.confirmation_path = target.device_path;
    return target;
}

} // namespace

int main() {
    using namespace ps4arch;

    const auto valid = validate_storage_target(external_drive());
    assert(valid.approved);
    assert(valid.blockers.empty());

    auto internal = external_drive();
    internal.is_console_internal_storage = true;
    assert(!validate_storage_target(internal).approved);

    auto mounted = external_drive();
    mounted.mounted = true;
    assert(!validate_storage_target(mounted).approved);

    auto not_removable = external_drive();
    not_removable.removable = false;
    assert(!validate_storage_target(not_removable).approved);

    auto unconfirmed = external_drive();
    unconfirmed.confirmation_path = "/dev/another-device";
    assert(!validate_storage_target(unconfirmed).approved);

    auto not_selected = external_drive();
    not_selected.explicitly_selected_by_user = false;
    assert(!validate_storage_target(not_selected).approved);

    std::cout << "All PS4Arch storage preflight tests passed.\n";
    return 0;
}
