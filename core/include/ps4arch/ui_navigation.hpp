#pragma once

namespace ps4arch {

enum class Screen {
    Home,
    Hardware,
    Compatibility,
    Components,
    Boot,
    Logs,
    Settings
};

enum class UiCommand {
    OpenHome,
    OpenHardware,
    OpenCompatibility,
    OpenComponents,
    OpenBoot,
    OpenLogs,
    OpenSettings,
    Back
};

struct UiState {
    Screen active_screen = Screen::Home;
    Screen previous_screen = Screen::Home;
    bool confirmation_dialog_open = false;
};

// Framework-independent navigation reducer. Rendering, focus visuals, and
// controller event acquisition belong to the PS4 frontend adapter.
UiState reduce_ui_state(UiState state, UiCommand command);

} // namespace ps4arch
