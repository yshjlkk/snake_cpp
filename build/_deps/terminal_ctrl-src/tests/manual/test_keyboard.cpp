#include "terminal_ctrl.hpp"

#include <iostream>

int main() {
    terminal_ctrl::RawModeGuard raw_mode;

    std::cout << "Press keys to see their KeyCode. Press Escape to quit.\n";

    for (;;) {
        terminal_ctrl::KeyCode const key {terminal_ctrl::get_key_blocking()};
        std::cout << key << '\n';

        if (key == terminal_ctrl::KeyCode::KEY_ESCAPE) {
            break;
        }
    }

    return 0;
}
