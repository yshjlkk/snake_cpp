#include "terminal_ctrl.hpp"

#include <string_view>
#include <tuple>
#include <utility>

namespace {

using terminal_ctrl::KeyCode;
using terminal_ctrl::detail::key_from_csi_final;
using terminal_ctrl::detail::key_from_ss3_final;

constexpr std::pair<char, KeyCode> SS3_CASES[] {
    {'A', KeyCode::KEY_UP},
    {'B', KeyCode::KEY_DOWN},
    {'C', KeyCode::KEY_RIGHT},
    {'D', KeyCode::KEY_LEFT},
    {'H', KeyCode::KEY_HOME},
    {'F', KeyCode::KEY_END},
    {'P', KeyCode::KEY_F1},
    {'Q', KeyCode::KEY_F2},
    {'R', KeyCode::KEY_F3},
    {'S', KeyCode::KEY_F4},
    {'Z', KeyCode::UNKNOWN}
};

constexpr bool ss3_mappings_match() {
    for (auto const& [final, expected] : SS3_CASES) {
        if (key_from_ss3_final(final) != expected) {
            return false;
        }
    }

    return true;
}

static_assert(ss3_mappings_match());

constexpr std::tuple<std::string_view, char, KeyCode> CSI_CASES[] {
    {"", 'A', KeyCode::KEY_UP},
    {"", 'B', KeyCode::KEY_DOWN},
    {"", 'C', KeyCode::KEY_RIGHT},
    {"", 'D', KeyCode::KEY_LEFT},
    {"", 'H', KeyCode::KEY_HOME},
    {"", 'F', KeyCode::KEY_END},
    {"1;5", 'A', KeyCode::KEY_UP},
    {"1;5", '~', KeyCode::KEY_HOME},

    {"1", '~', KeyCode::KEY_HOME},
    {"2", '~', KeyCode::KEY_INSERT},
    {"3", '~', KeyCode::KEY_DELETE},
    {"4", '~', KeyCode::KEY_END},
    {"5", '~', KeyCode::KEY_PGUP},
    {"6", '~', KeyCode::KEY_PGDOWN},
    {"7", '~', KeyCode::KEY_HOME},
    {"8", '~', KeyCode::KEY_END},

    {"11", '~', KeyCode::KEY_F1},
    {"12", '~', KeyCode::KEY_F2},
    {"13", '~', KeyCode::KEY_F3},
    {"14", '~', KeyCode::KEY_F4},
    {"15", '~', KeyCode::KEY_F5},
    {"17", '~', KeyCode::KEY_F6},
    {"18", '~', KeyCode::KEY_F7},
    {"19", '~', KeyCode::KEY_F8},
    {"20", '~', KeyCode::KEY_F9},
    {"21", '~', KeyCode::KEY_F10},
    {"23", '~', KeyCode::KEY_F11},
    {"24", '~', KeyCode::KEY_F12},

    {"99", '~', KeyCode::UNKNOWN},
    {"", 'Z', KeyCode::UNKNOWN}
};

constexpr bool csi_mappings_match() {
    for (auto const& [parameters, final, expected] : CSI_CASES) {
        if (key_from_csi_final(parameters, final) != expected) {
            return false;
        }
    }

    return true;
}

static_assert(csi_mappings_match());

} // namespace

int main() {
    return 0;
}
