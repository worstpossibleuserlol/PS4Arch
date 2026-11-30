#include "ps4arch/ui_navigation.hpp"

namespace ps4arch {
namespace {

void open_screen(UiState& state, Screen destination) {
    state.previous_screen = state.active_screen;
    state.active_screen = destination;
}

} // namespace

UiState reduce_ui_state(UiState state, UiCommand command) {
    switch (command) {
        case UiCommand::OpenHome: open_screen(state, Screen::Home); break;
        case UiCommand::OpenHardware: open_screen(state, Screen::Hardware); break;
        case UiCommand::OpenCompatibility: open_screen(state, Screen::Compatibility); break;
        case UiCommand::OpenComponents: open_screen(state, Screen::Components); break;
        case UiCommand::OpenBoot: open_screen(state, Screen::Boot); break;
        case UiCommand::OpenLogs: open_screen(state, Screen::Logs); break;
        case UiCommand::OpenSettings: open_screen(state, Screen::Settings); break;
        case UiCommand::Back:
            if (state.confirmation_dialog_open) {
                state.confirmation_dialog_open = false;
            } else if (state.active_screen != Screen::Home) {
                state.active_screen = state.previous_screen == state.active_screen
                    ? Screen::Home
                    : state.previous_screen;
            }
            break;
    }
    return state;
}

} // namespace ps4arch
