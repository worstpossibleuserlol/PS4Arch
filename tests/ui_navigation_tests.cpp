#include "ps4arch/ui_navigation.hpp"

#include <cassert>
#include <iostream>

int main() {
    using namespace ps4arch;

    UiState state;
    assert(state.active_screen == Screen::Home);

    state = reduce_ui_state(state, UiCommand::OpenHardware);
    assert(state.active_screen == Screen::Hardware);
    assert(state.previous_screen == Screen::Home);

    state = reduce_ui_state(state, UiCommand::OpenCompatibility);
    assert(state.active_screen == Screen::Compatibility);
    assert(state.previous_screen == Screen::Hardware);

    state = reduce_ui_state(state, UiCommand::Back);
    assert(state.active_screen == Screen::Hardware);

    state.confirmation_dialog_open = true;
    state = reduce_ui_state(state, UiCommand::Back);
    assert(!state.confirmation_dialog_open);
    assert(state.active_screen == Screen::Hardware);

    std::cout << "All PS4Arch UI navigation tests passed.\n";
    return 0;
}
