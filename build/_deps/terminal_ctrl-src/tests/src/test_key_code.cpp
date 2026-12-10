#include "terminal_ctrl.hpp"

#include <cassert>
#include <string_view>
#include <utility>

namespace {

using terminal_ctrl::KeyCode;

constexpr std::pair<KeyCode, int> ENUM_VALUE_CASES[] {
    {KeyCode::UNKNOWN, -1},
    {KeyCode::KEY_a, 'a'},
    {KeyCode::KEY_z, 'z'},
    {KeyCode::KEY_A, 'A'},
    {KeyCode::KEY_Z, 'Z'},
    {KeyCode::KEY_0, '0'},
    {KeyCode::KEY_9, '9'},
    {KeyCode::KEY_SPACE, ' '},
    {KeyCode::KEY_ESCAPE, 27},
    {KeyCode::KEY_ENTER, 13},
    {KeyCode::KEY_TAB, 9},
    {KeyCode::KEY_BACKSPACE, 127},
    {KeyCode::KEY_INSERT, 1000},
    {KeyCode::KEY_HOME, 1001},
    {KeyCode::KEY_PGUP, 1002},
    {KeyCode::KEY_DELETE, 1003},
    {KeyCode::KEY_END, 1004},
    {KeyCode::KEY_PGDOWN, 1005},
    {KeyCode::KEY_UP, 1006},
    {KeyCode::KEY_DOWN, 1007},
    {KeyCode::KEY_LEFT, 1008},
    {KeyCode::KEY_RIGHT, 1009},
    {KeyCode::KEY_F1, 1010},
    {KeyCode::KEY_F12, 1021}
};

constexpr bool enum_values_match() {
    for (auto const& [key, expected] : ENUM_VALUE_CASES) {
        if (static_cast<int>(key) != expected) {
            return false;
        }
    }

    return true;
}

static_assert(enum_values_match());

constexpr std::pair<char, KeyCode> CHARACTER_MAPPING_CASES[] {
    {'\0', KeyCode::UNKNOWN},
    {'\b', KeyCode::KEY_BACKSPACE},
    {'\t', KeyCode::KEY_TAB},
    {'\n', KeyCode::KEY_ENTER},
    {'\r', KeyCode::KEY_ENTER},
    {'\x1B', KeyCode::KEY_ESCAPE},
    {'a', KeyCode::KEY_a},
    {'Z', KeyCode::KEY_Z},
    {'%', static_cast<KeyCode>('%')},
    {'[', static_cast<KeyCode>('[')},
    {' ', KeyCode::KEY_SPACE},
    {static_cast<char>(200), KeyCode::UNKNOWN}
};

constexpr bool character_mappings_match() {
    for (auto const& [character, expected] : CHARACTER_MAPPING_CASES) {
        if (terminal_ctrl::key_from_character(character) != expected) {
            return false;
        }
    }

    return true;
}

static_assert(character_mappings_match());

constexpr std::pair<KeyCode, bool> PRINTABLE_CASES[] {
    {KeyCode::KEY_SPACE, true},
    {KeyCode::KEY_a, true},
    {KeyCode::KEY_9, true},
    {KeyCode::KEY_Z, true},
    {static_cast<KeyCode>('%'), true},
    {static_cast<KeyCode>('['), true},
    {KeyCode::KEY_UP, false},
    {KeyCode::KEY_ESCAPE, false},
    {KeyCode::KEY_BACKSPACE, false}
};

constexpr bool printable_flags_match() {
    for (auto const& [key, expected] : PRINTABLE_CASES) {
        if (terminal_ctrl::is_printable_character(key) != expected) {
            return false;
        }
    }

    return true;
}

static_assert(printable_flags_match());

constexpr std::pair<KeyCode, std::string_view> STRING_CASES[] {
    {KeyCode::KEY_SPACE, "SPACE"},
    {KeyCode::KEY_UP, "UP"},
    {KeyCode::KEY_BACKSPACE, "BACKSPACE"},
    {KeyCode::UNKNOWN, "UNKNOWN"},
    {static_cast<KeyCode>('%'), "%"},
    {static_cast<KeyCode>('['), "["},
    {static_cast<KeyCode>('a'), "a"},
    {static_cast<KeyCode>('A'), "A"},
    {static_cast<KeyCode>('7'), "7"}
};

constexpr bool string_mappings_match() {
    for (auto const& [key, expected] : STRING_CASES) {
        if (terminal_ctrl::KeyCodeToString(key) != expected) {
            return false;
        }
    }

    return true;
}

static_assert(string_mappings_match());

} // namespace

int main() {
    // Space is named "SPACE", starts at '!' in ascii for this KeyCodeToString test.
    for (char value {'!'}; value <= '~'; ++value) {
        auto const name {
            terminal_ctrl::KeyCodeToString(static_cast<KeyCode>(value))
        };
        assert(name.size() == 1);
        assert(name.front() == value);
    }

    // here Space is considered as printable and character_from_key should give ' '.
    for (char value {' '}; value <= '~'; ++value) {
        auto const key {static_cast<KeyCode>(value)};
        assert(terminal_ctrl::is_printable_character(key));
        assert(terminal_ctrl::character_from_key(key) == value);
    }

    return 0;
}
