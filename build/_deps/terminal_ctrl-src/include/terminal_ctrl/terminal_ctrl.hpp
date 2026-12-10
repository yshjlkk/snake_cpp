#pragma once

#include <string_view>
#include <iostream>
#include <array>
#include <cstdio>
#include <cstdlib>
#include <optional>

#ifdef _WIN32
	#include <windows.h>  // for WinAPI and Sleep()
    #include <minwindef.h>
    #include <wincon.h>
    #include <conio.h>    // for _getch() and _kbhit()
#else
	#include <termios.h>
    #include <unistd.h>
    #include <sys/ioctl.h>
    #include <sys/select.h>
    #include <cerrno>
	#include <time.h>   /* for nanosleep() */
#endif

namespace terminal_ctrl {

enum class ColorCode {
	BLACK,
	BLUE,
	GREEN,
	CYAN,
	RED,
	MAGENTA,
	BROWN,
	GREY,
	DARKGREY,
	LIGHTBLUE,
	LIGHTGREEN,
	LIGHTCYAN,
	LIGHTRED,
	LIGHTMAGENTA,
	YELLOW,
	WHITE
};

enum class FontStyle {
    NORMAL,
    BOLD,
    FAINT,
    ITALIC,
    UNDERLINE,
    BLINK,
    INVERSE,
    HIDDEN,
    STRIKETHROUGH
};

constexpr std::string_view ansi_code_from_font_style(FontStyle const style) {
    switch (style)
    {
        case FontStyle::NORMAL: return "\033[0m";
        case FontStyle::BOLD: return "\033[1m";
        case FontStyle::FAINT: return "\033[2m";
        case FontStyle::ITALIC: return "\033[3m";
        case FontStyle::UNDERLINE: return "\033[4m";
        case FontStyle::BLINK: return "\033[5m";
        case FontStyle::INVERSE: return "\033[7m";
        case FontStyle::HIDDEN: return "\033[8m";
        case FontStyle::STRIKETHROUGH: return "\033[9m";
        default: return "\033[0m"; // Normal
    }
}

constexpr std::string_view color_code_to_string_view(ColorCode const color_code) {
    switch (color_code) {
        case ColorCode::BLACK: return "BLACK";
        case ColorCode::BLUE: return "BLUE";
        case ColorCode::GREEN: return "GREEN";
        case ColorCode::RED: return "RED";
        case ColorCode::CYAN: return "CYAN";
        case ColorCode::MAGENTA: return "MAGENTA";
        case ColorCode::BROWN: return "BROWN";
        case ColorCode::GREY: return "GREY";
        case ColorCode::DARKGREY: return "DARKGREY";
        case ColorCode::LIGHTBLUE: return "LIGHTBLUE";
        case ColorCode::LIGHTGREEN: return "LIGHTGREEN";
        case ColorCode::LIGHTCYAN: return "LIGHTCYAN";
        case ColorCode::LIGHTRED: return "LIGHTRED";
        case ColorCode::LIGHTMAGENTA: return "LIGHTMAGENTA";
        case ColorCode::YELLOW: return "YELLOW";
        case ColorCode::WHITE: return "WHITE";
    }
    return "UNKNOWN";
}

constexpr std::string_view ansi_code_from_color_code(ColorCode const color) {
    switch (color)
    {
        case ColorCode::BLACK: return "\033[22;30m";
        case ColorCode::RED: return "\033[22;31m";
        case ColorCode::GREEN: return "\033[22;32m";
        case ColorCode::BROWN: return "\033[22;33m";
        case ColorCode::BLUE: return "\033[22;34m";
        case ColorCode::MAGENTA: return "\033[22;35m";
        case ColorCode::CYAN: return "\033[22;36m";
        case ColorCode::GREY: return "\033[22;37m";

        case ColorCode::DARKGREY: return "\033[1;30m";
        case ColorCode::LIGHTRED: return "\033[1;31m";
        case ColorCode::LIGHTGREEN: return "\033[1;32m";
        case ColorCode::YELLOW: return "\033[1;33m";
        case ColorCode::LIGHTBLUE: return "\033[1;34m";
        case ColorCode::LIGHTMAGENTA: return "\033[1;35m";
        case ColorCode::LIGHTCYAN: return "\033[1;36m";
        case ColorCode::WHITE: return "\033[1;37m";

        default: return "\033[22;37m"; // Grey
    }
}

constexpr std::string_view background_ansi_code_from_color_code(ColorCode const color) {
    switch (color)
    {
        case ColorCode::BLACK: return "\033[40m";
        case ColorCode::RED: return "\033[41m";
        case ColorCode::GREEN: return "\033[42m";
        case ColorCode::YELLOW: return "\033[43m";
        case ColorCode::BLUE: return "\033[44m";
        case ColorCode::MAGENTA: return "\033[45m";
        case ColorCode::CYAN: return "\033[46m";
        case ColorCode::WHITE: return "\033[47m";
        default: return "\033[40m"; // Black
    }
}

constexpr std::string_view font_style_to_string_view(FontStyle const style) {
	switch (style)
	{
		case FontStyle::NORMAL: return "NORMAL";
		case FontStyle::BOLD: return "BOLD";
		case FontStyle::FAINT: return "FAINT";
		case FontStyle::ITALIC: return "ITALIC";
		case FontStyle::UNDERLINE: return "UNDERLINE";
		case FontStyle::BLINK: return "BLINK";
		case FontStyle::INVERSE: return "INVERSE";
		case FontStyle::HIDDEN: return "HIDDEN";
		case FontStyle::STRIKETHROUGH: return "STRIKETHROUGH";
	}
	return "UNKNOWN";
}

#if !defined(_WIN32)
// Constant for ANSI sequences on non-Windows systems
constexpr std::string_view ANSI_CLS {"\033[2J\033[3J"};
constexpr std::string_view ANSI_ATTRIBUTE_RESET {"\033[0m"};

constexpr std::string_view ANSI_CONSOLE_TITLE_PRE {"\033]0};"};
constexpr std::string_view ANSI_CONSOLE_TITLE_POST {"\007"};

constexpr std::string_view ANSI_CURSOR_HIDE {"\033[?25l"};
constexpr std::string_view ANSI_CURSOR_SHOW {"\033[?25h"};
constexpr std::string_view ANSI_CURSOR_HOME {"\033[H"};
#endif

inline bool get_cursor_position(unsigned int& x, unsigned int& y) {
#if defined(_WIN32)
    const HANDLE consoleHandle { GetStdHandle(STD_OUTPUT_HANDLE) };
    CONSOLE_SCREEN_BUFFER_INFO csbi;
    if (!GetConsoleScreenBufferInfo(consoleHandle, &csbi)) return false;
    x = static_cast<unsigned int>(csbi.dwCursorPosition.X) + 1;
    y = static_cast<unsigned int>(csbi.dwCursorPosition.Y) + 1;
#else
    //Use ANSI "\033[6n"; will print something like: "\033[X;YR" to the console

    char buf[30]={0};
    int i, pow;
    char ch {};

    struct termios term, restore;

    tcgetattr(0, &term);
    tcgetattr(0, &restore);
    term.c_lflag &= ~(ICANON|ECHO);
    tcsetattr(0, TCSANOW, &term);

    write(1, "\033[6n", 4);

    for(i = 0, ch = 0; ch != 'R'; i++)
    {
        if (!read(0, &ch, 1)) {
            tcsetattr(0, TCSANOW, &restore);
            // Error reading response from terminal
            return false;
        }
        buf[i] = ch;
    }

    if (i < 2) {
        tcsetattr(0, TCSANOW, &restore);
        // Error reading response from terminal
        return false;
    }

    x = 0;
    for( i -= 2, pow = 1; buf[i] != ';'; i--, pow *= 10) {
        x += ( buf[i] - '0' ) * pow;
    }

    y = 0;
    for( i-- , pow = 1; buf[i] != '['; i--, pow *= 10) {
        y += ( buf[i] - '0' ) * pow;
    }

    // sscanf(buff, "\x1b[%d;%dR", x, y);

    tcsetattr(0, TCSANOW, &restore);
#endif
    return true;
}

inline bool set_cursor_position(unsigned int const x, unsigned int const y) {
#if defined(_WIN32)
    const HANDLE consoleHandle { GetStdHandle(STD_OUTPUT_HANDLE) };
    // Windows uses 0-based coordinates
    COORD coord { static_cast<SHORT>(x-1), static_cast<SHORT>(y-1) };
    return SetConsoleCursorPosition(consoleHandle, coord);
#else
    // Use ANSI escape codes
    printf("\033[%d;%dH", y, x);
    return true;
#endif
}

inline bool get_terminal_size(unsigned int &width, unsigned int &height) {
#if defined(_WIN32)
    CONSOLE_SCREEN_BUFFER_INFO csbi;
    if (!GetConsoleScreenBufferInfo(GetStdHandle(STD_OUTPUT_HANDLE), &csbi)) return false;
    width = static_cast<unsigned int>(csbi.srWindow.Right - csbi.srWindow.Left + 1);
    height = static_cast<unsigned int>(csbi.srWindow.Bottom - csbi.srWindow.Top + 1);
#else

    struct winsize w;
    ioctl(0, TIOCGWINSZ, &w);
    width = w.ws_col;
    height = w.ws_row;

#ifdef TIOCGSIZE
    // ttysize should be obsolete, but it's still used in some systems
    struct ttysize ts;
    ioctl(STDIN_FILENO, TIOCGSIZE, &ts);
    width = ts.ts_cols;
    height = ts.ts_lines;
#elif defined(TIOCGWINSZ)
    struct winsize ts;
    ioctl(STDIN_FILENO, TIOCGWINSZ, &ts);
    width = ts.ws_col;
    height = ts.ws_row;
#else
    // Error: unable to get terminal size
    return false;
#endif // TIOCGSIZE
#endif // _WIN32
    return true;
}

// Based on https://learn.microsoft.com/en-us/windows/console/clearing-the-screen
inline bool clear_screen() {
#if defined(_WIN32)
    const HANDLE consoleHandle { GetStdHandle(STD_OUTPUT_HANDLE) };
    CONSOLE_SCREEN_BUFFER_INFO csbi;
    DWORD chars_written;
    COORD upper_left { 0, 0 };

    if (!GetConsoleScreenBufferInfo(consoleHandle, &csbi)) return false;
    const DWORD console_size { static_cast<DWORD>(csbi.dwSize.X) * static_cast<DWORD>(csbi.dwSize.Y) };
    if (!FillConsoleOutputCharacter(consoleHandle, ' ', console_size, upper_left, &chars_written)) return false;
    if (!FillConsoleOutputAttribute(consoleHandle, csbi.wAttributes, console_size, upper_left, &chars_written)) return false;
    SetConsoleCursorPosition(consoleHandle, upper_left);
#else
    std::cout << ANSI_CLS << ANSI_CURSOR_HOME;
#endif
    return true;
}

inline void sleep(unsigned int const milliseconds) {
#if defined(_WIN32)
    Sleep(milliseconds);
#else
    struct timespec ts;
    ts.tv_sec = milliseconds / 1000;
    ts.tv_nsec = (milliseconds % 1000) * 1000000L;
    nanosleep(&ts, nullptr);
#endif
}

inline void set_title(std::string_view const& title) {
#if defined(_WIN32)
    SetConsoleTitle(title.data());
#else
    std::cout << ANSI_CONSOLE_TITLE_PRE << title << ANSI_CONSOLE_TITLE_POST;
#endif
}


inline void set_cursor_visibility(bool visible) {
#if defined(_WIN32)
	const HANDLE consoleHandle { GetStdHandle(STD_OUTPUT_HANDLE) };
	CONSOLE_CURSOR_INFO structCursorInfo;
	GetConsoleCursorInfo(consoleHandle, &structCursorInfo);
	structCursorInfo.bVisible = visible;
	SetConsoleCursorInfo(consoleHandle, &structCursorInfo);
#else
	std::cout << (visible ? ANSI_CURSOR_SHOW : ANSI_CURSOR_HIDE);
#endif
}

inline void set_text_color(ColorCode const color) {
#if defined(_WIN32)
    const HANDLE consoleHandle { GetStdHandle(STD_OUTPUT_HANDLE) };
    CONSOLE_SCREEN_BUFFER_INFO csbi {};
	GetConsoleScreenBufferInfo(consoleHandle, &csbi);
    // Foreground colors take up the least significant byte
	SetConsoleTextAttribute(consoleHandle, (csbi.wAttributes & 0xFFF0) | static_cast<WORD>(color));
#else
    std::cout << ansi_code_from_color_code(color);
#endif
}

inline void set_background_color(ColorCode const color) {
#if defined(_WIN32)
    const HANDLE consoleHandle { GetStdHandle(STD_OUTPUT_HANDLE) };
    CONSOLE_SCREEN_BUFFER_INFO csbi {};
    GetConsoleScreenBufferInfo(consoleHandle, &csbi);
    // Background colors take the second least significant byte
    SetConsoleTextAttribute(consoleHandle, (csbi.wAttributes & 0xFF0F) | (static_cast<WORD>(color) << 4));
#else
    std::cout << background_ansi_code_from_color_code(color);
#endif
}

inline void set_font_style(FontStyle const style) {
    std::cout << ansi_code_from_font_style(style);
}

// Must be call at the beginning of the program in order to save the default attributes and work properly on windows
inline unsigned int save_default_attributes()
{
#if defined(_WIN32)
	static bool initialized {false};
	static WORD attributes;

	if (!initialized) {
		CONSOLE_SCREEN_BUFFER_INFO csbi;
		GetConsoleScreenBufferInfo(GetStdHandle(STD_OUTPUT_HANDLE), &csbi);
		attributes = csbi.wAttributes;
		initialized = true;
	}
	return attributes;
#else
    return 0;
#endif
}

inline void restore_default_attributes() {
#if defined(_WIN32)
    SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), save_default_attributes());
#else
    std::cout << ANSI_ATTRIBUTE_RESET;
#endif
}

enum class KeyCode : int {
    UNKNOWN = -1,

    KEY_a = 'a',
    KEY_b = 'b',
    KEY_c = 'c',
    KEY_d = 'd',
    KEY_e = 'e',
    KEY_f = 'f',
    KEY_g = 'g',
    KEY_h = 'h',
    KEY_i = 'i',
    KEY_j = 'j',
    KEY_k = 'k',
    KEY_l = 'l',
    KEY_m = 'm',
    KEY_n = 'n',
    KEY_o = 'o',
    KEY_p = 'p',
    KEY_q = 'q',
    KEY_r = 'r',
    KEY_s = 's',
    KEY_t = 't',
    KEY_u = 'u',
    KEY_v = 'v',
    KEY_w = 'w',
    KEY_x = 'x',
    KEY_y = 'y',
    KEY_z = 'z',

    KEY_A = 'A',
    KEY_B = 'B',
    KEY_C = 'C',
    KEY_D = 'D',
    KEY_E = 'E',
    KEY_F = 'F',
    KEY_G = 'G',
    KEY_H = 'H',
    KEY_I = 'I',
    KEY_J = 'J',
    KEY_K = 'K',
    KEY_L = 'L',
    KEY_M = 'M',
    KEY_N = 'N',
    KEY_O = 'O',
    KEY_P = 'P',
    KEY_Q = 'Q',
    KEY_R = 'R',
    KEY_S = 'S',
    KEY_T = 'T',
    KEY_U = 'U',
    KEY_V = 'V',
    KEY_W = 'W',
    KEY_X = 'X',
    KEY_Y = 'Y',
    KEY_Z = 'Z',

    KEY_0 = '0',
    KEY_1 = '1',
    KEY_2 = '2',
    KEY_3 = '3',
    KEY_4 = '4',
    KEY_5 = '5',
    KEY_6 = '6',
    KEY_7 = '7',
    KEY_8 = '8',
    KEY_9 = '9',

    KEY_SPACE = ' ',
    KEY_ESCAPE = 27,
    KEY_ENTER = 13,
    KEY_TAB = 9,
    KEY_BACKSPACE = 127,

    KEY_INSERT = 1000,
    KEY_HOME,
    KEY_PGUP,
    KEY_DELETE,
    KEY_END,
    KEY_PGDOWN,
    KEY_UP,
    KEY_DOWN,
    KEY_LEFT,
    KEY_RIGHT,

    KEY_F1,
    KEY_F2,
    KEY_F3,
    KEY_F4,
    KEY_F5,
    KEY_F6,
    KEY_F7,
    KEY_F8,
    KEY_F9,
    KEY_F10,
    KEY_F11,
    KEY_F12
};

namespace detail {

constexpr bool is_printable_ascii(int const value) noexcept {
    return value >= ' ' && value <= '~';
}

constexpr KeyCode key_from_ascii(int const value) noexcept {
    switch (value) {
        case 8: return KeyCode::KEY_BACKSPACE;
        case 9: return KeyCode::KEY_TAB;
        case 10:
        case 13: return KeyCode::KEY_ENTER;
        case 27: return KeyCode::KEY_ESCAPE;
        default:
            return is_printable_ascii(value)
                ? static_cast<KeyCode>(value)
                : KeyCode::UNKNOWN;
    }
}

} // namespace detail

constexpr KeyCode key_from_character(char const character) noexcept {
    return detail::key_from_ascii(static_cast<unsigned char>(character));
}

constexpr bool is_printable_character(KeyCode const key) noexcept {
    return detail::is_printable_ascii(static_cast<int>(key));
}

constexpr char character_from_key(KeyCode const key) noexcept {
    return static_cast<char>(key);
}

namespace detail {

struct NamedKey {
    KeyCode code;
    std::string_view name;
};

inline constexpr NamedKey NAMED_KEYS[] {
    {KeyCode::KEY_ESCAPE, "ESCAPE"},
    {KeyCode::KEY_ENTER, "ENTER"},
    {KeyCode::KEY_TAB, "TAB"},
    {KeyCode::KEY_BACKSPACE, "BACKSPACE"},
    {KeyCode::KEY_SPACE, "SPACE"},
    {KeyCode::KEY_INSERT, "INSERT"},
    {KeyCode::KEY_HOME, "HOME"},
    {KeyCode::KEY_PGUP, "PGUP"},
    {KeyCode::KEY_DELETE, "DELETE"},
    {KeyCode::KEY_END, "END"},
    {KeyCode::KEY_PGDOWN, "PGDOWN"},
    {KeyCode::KEY_UP, "UP"},
    {KeyCode::KEY_DOWN, "DOWN"},
    {KeyCode::KEY_LEFT, "LEFT"},
    {KeyCode::KEY_RIGHT, "RIGHT"},
    {KeyCode::KEY_F1, "F1"},
    {KeyCode::KEY_F2, "F2"},
    {KeyCode::KEY_F3, "F3"},
    {KeyCode::KEY_F4, "F4"},
    {KeyCode::KEY_F5, "F5"},
    {KeyCode::KEY_F6, "F6"},
    {KeyCode::KEY_F7, "F7"},
    {KeyCode::KEY_F8, "F8"},
    {KeyCode::KEY_F9, "F9"},
    {KeyCode::KEY_F10, "F10"},
    {KeyCode::KEY_F11, "F11"},
    {KeyCode::KEY_F12, "F12"}
};

inline constexpr std::string_view PRINTABLE_ASCII {
    " !\"#$%&'()*+,-./"
    "0123456789:;<=>?@"
    "ABCDEFGHIJKLMNOPQRSTUVWXYZ[\\]^_`"
    "abcdefghijklmnopqrstuvwxyz{|}~"
};

constexpr std::string_view key_code_to_string(KeyCode const key) {
    for (auto const& named : NAMED_KEYS) {
        if (named.code == key) {
            return named.name;
        }
    }

    if (is_printable_character(key)) {
        auto const index {
            static_cast<std::size_t>(static_cast<int>(key) - ' ')
        };
        return PRINTABLE_ASCII.substr(index, 1);
    }

    return "UNKNOWN";
}

} // namespace detail

constexpr std::string_view KeyCodeToString(KeyCode const key) {
    return detail::key_code_to_string(key);
}

// Stream operator for KeyCode
inline std::ostream& operator<<(std::ostream& os, KeyCode const key) {
    return os << KeyCodeToString(key);
}

// Puts stdin into non-canonical, no-echo mode on POSIX so key presses can be
// read without waiting for Enter. On Windows this is intentionally a no-op:
// _getch() already reads without line buffering or echo.
//
// If stdin is not a terminal, tcgetattr() fails and the guard stays inactive.
// The destructor restores the previous terminal settings, with an atexit
// fallback for normal process termination.
class RawModeGuard {
public:
    RawModeGuard() {
#if !defined(_WIN32)
        if (tcgetattr(STDIN_FILENO, &previous_termios_) != 0) {
            return;
        }

        termios raw_mode {previous_termios_};
        raw_mode.c_lflag &= ~(ICANON | ECHO);

        // read() returns immediately; select() controls the actual waiting.
        raw_mode.c_cc[VMIN] = 0;
        raw_mode.c_cc[VTIME] = 0;

        if (tcsetattr(STDIN_FILENO, TCSANOW, &raw_mode) != 0) {
            return;
        }

        active_ = true;

        if (!at_exit_registered_) {
            at_exit_termios_ = previous_termios_;
            at_exit_registered_ = true;
            std::atexit(restore_at_exit);
        }
#endif
    }

    ~RawModeGuard() {
#if !defined(_WIN32)
        restore();
#endif
    }

    RawModeGuard(RawModeGuard const&) = delete;
    RawModeGuard& operator=(RawModeGuard const&) = delete;
    RawModeGuard(RawModeGuard&&) = delete;
    RawModeGuard& operator=(RawModeGuard&&) = delete;

private:
#if !defined(_WIN32)
    void restore() {
        if (active_) {
            tcsetattr(STDIN_FILENO, TCSANOW, &previous_termios_);
            active_ = false;
        }
    }

    static void restore_at_exit() {
        if (at_exit_registered_) {
            tcsetattr(STDIN_FILENO, TCSANOW, &at_exit_termios_);
            at_exit_registered_ = false;
        }
    }

    inline static termios at_exit_termios_ {};
    inline static bool at_exit_registered_ {false};

    termios previous_termios_ {};
    bool active_ {false};
#endif
};

namespace detail {

#if defined(_WIN32)

constexpr KeyCode key_from_windows_code(int const code) {
    switch (code) {
        case 71: return KeyCode::KEY_HOME;
        case 72: return KeyCode::KEY_UP;
        case 73: return KeyCode::KEY_PGUP;
        case 75: return KeyCode::KEY_LEFT;
        case 77: return KeyCode::KEY_RIGHT;
        case 79: return KeyCode::KEY_END;
        case 80: return KeyCode::KEY_DOWN;
        case 81: return KeyCode::KEY_PGDOWN;
        case 82: return KeyCode::KEY_INSERT;
        case 83: return KeyCode::KEY_DELETE;

        case 59: return KeyCode::KEY_F1;
        case 60: return KeyCode::KEY_F2;
        case 61: return KeyCode::KEY_F3;
        case 62: return KeyCode::KEY_F4;
        case 63: return KeyCode::KEY_F5;
        case 64: return KeyCode::KEY_F6;
        case 65: return KeyCode::KEY_F7;
        case 66: return KeyCode::KEY_F8;
        case 67: return KeyCode::KEY_F9;
        case 68: return KeyCode::KEY_F10;
        case 133: return KeyCode::KEY_F11;
        case 134: return KeyCode::KEY_F12;

        default: return KeyCode::UNKNOWN;
    }
}

inline KeyCode key_from_byte(int const code) {
    return key_from_ascii(code);
}

#else

// Waits up to `milliseconds` for one byte from stdin.
// Returns false on timeout, EOF, or select/read failure. A timeout of 0 polls.
inline bool read_with_timeout(unsigned char& byte, long const milliseconds) {
    fd_set descriptors;
    FD_ZERO(&descriptors);
    FD_SET(STDIN_FILENO, &descriptors);

    timeval timeout {};
    timeout.tv_sec = milliseconds / 1000;
    timeout.tv_usec = (milliseconds % 1000) * 1000;

    if (select(STDIN_FILENO + 1, &descriptors, nullptr, nullptr, &timeout) <= 0) {
        return false;
    }

    return read(STDIN_FILENO, &byte, 1) == 1;
}

// Waits indefinitely for one byte from stdin.
// Retries select() after EINTR. Returns false on EOF or select/read failure.
inline bool read_byte_blocking(unsigned char& byte) {
    for (;;) {
        fd_set descriptors;
        FD_ZERO(&descriptors);
        FD_SET(STDIN_FILENO, &descriptors);

        if (select(STDIN_FILENO + 1, &descriptors, nullptr, nullptr, nullptr) < 0) {
            if (errno == EINTR) {
                continue;
            }
            return false;
        }

        return read(STDIN_FILENO, &byte, 1) == 1;
    }
}

inline constexpr unsigned char SS3_INTRODUCER {'O'};
inline constexpr unsigned char CSI_INTRODUCER {'['};
inline constexpr std::size_t MAX_CSI_PARAMETER_BYTES {16};
inline constexpr long SEQUENCE_TIMEOUT_MS {30};

// CSI: ESC [ <parameters> <final>
//   Parameters are bytes 0x30..0x3F, final byte is 0x40..0x7E.
//   Example: ESC [ A = Up
//            ESC [ 5 ~ = PageUp
//            ESC [ 1 ; 5 A = modified Up (modifier ignored here)
//
// SS3: ESC O <final>
//   Example: ESC O A = Up
//            ESC O P = F1
struct AnsiParameterKey {
    std::string_view parameter;
    KeyCode key;
};

inline constexpr AnsiParameterKey ANSI_PARAMETER_KEYS[] {
    {"1", KeyCode::KEY_HOME},
    {"2", KeyCode::KEY_INSERT},
    {"3", KeyCode::KEY_DELETE},
    {"4", KeyCode::KEY_END},
    {"5", KeyCode::KEY_PGUP},
    {"6", KeyCode::KEY_PGDOWN},
    {"7", KeyCode::KEY_HOME},
    {"8", KeyCode::KEY_END},
    {"11", KeyCode::KEY_F1},
    {"12", KeyCode::KEY_F2},
    {"13", KeyCode::KEY_F3},
    {"14", KeyCode::KEY_F4},
    {"15", KeyCode::KEY_F5},
    {"17", KeyCode::KEY_F6},
    {"18", KeyCode::KEY_F7},
    {"19", KeyCode::KEY_F8},
    {"20", KeyCode::KEY_F9},
    {"21", KeyCode::KEY_F10},
    {"23", KeyCode::KEY_F11},
    {"24", KeyCode::KEY_F12}
};

constexpr KeyCode key_from_ss3_final(char const final) noexcept {
    switch (final) {
        case 'A': return KeyCode::KEY_UP;
        case 'B': return KeyCode::KEY_DOWN;
        case 'C': return KeyCode::KEY_RIGHT;
        case 'D': return KeyCode::KEY_LEFT;
        case 'H': return KeyCode::KEY_HOME;
        case 'F': return KeyCode::KEY_END;
        case 'P': return KeyCode::KEY_F1;
        case 'Q': return KeyCode::KEY_F2;
        case 'R': return KeyCode::KEY_F3;
        case 'S': return KeyCode::KEY_F4;
        default: return KeyCode::UNKNOWN;
    }
}

constexpr KeyCode key_from_csi_final(std::string_view const parameters, char const final) {
    switch (final) {
        case 'A': return KeyCode::KEY_UP;
        case 'B': return KeyCode::KEY_DOWN;
        case 'C': return KeyCode::KEY_RIGHT;
        case 'D': return KeyCode::KEY_LEFT;
        case 'H': return KeyCode::KEY_HOME;
        case 'F': return KeyCode::KEY_END;
        case '~': {
            auto const separator {parameters.find(';')};
            auto const parameter {parameters.substr(0, separator)};

            for (auto const& entry : ANSI_PARAMETER_KEYS) {
                if (entry.parameter == parameter) {
                    return entry.key;
                }
            }

            return KeyCode::UNKNOWN;
        }
        default: return KeyCode::UNKNOWN;
    }
}

inline KeyCode read_escape_sequence() {
    unsigned char second {};
    if (!read_with_timeout(second, SEQUENCE_TIMEOUT_MS)) {
        return KeyCode::KEY_ESCAPE;
    }

    if (second == SS3_INTRODUCER) {
        unsigned char final {};
        if (!read_with_timeout(final, SEQUENCE_TIMEOUT_MS)) {
            return KeyCode::UNKNOWN;
        }

        return key_from_ss3_final(static_cast<char>(final));
    }

    if (second != CSI_INTRODUCER) {
        return KeyCode::KEY_ESCAPE;
    }

    std::array<char, MAX_CSI_PARAMETER_BYTES> parameters {};
    std::size_t parameter_count {};

    // Keep reading until the final byte (0x40..0x7E) or timeout.
    unsigned char byte {};
    while (read_with_timeout(byte, SEQUENCE_TIMEOUT_MS)) {
        if (byte >= 0x40 && byte <= 0x7E) {
            return key_from_csi_final(
                std::string_view {parameters.data(), parameter_count},
                static_cast<char>(byte)
            );
        }

        if (parameter_count >= parameters.size()) {
            return KeyCode::UNKNOWN;
        }

        parameters[parameter_count] = static_cast<char>(byte);
        ++parameter_count;
    }

    return KeyCode::UNKNOWN;
}

inline KeyCode key_from_posix_byte(unsigned char const byte) {
    if (byte == 27) {
        return read_escape_sequence();
    }

    return key_from_ascii(static_cast<int>(byte));
}

#endif

} // namespace detail

inline std::optional<KeyCode> get_key_non_blocking() {
#if defined(_WIN32)
    if (!_kbhit()) {
        return std::nullopt;
    }

    int const first {_getch()};
    if (first == 0 || first == 224) {
        if (!_kbhit()) {
            return std::nullopt;
        }

        return detail::key_from_windows_code(_getch());
    }

    return detail::key_from_byte(first);
#else
    unsigned char byte {};
    if (!detail::read_with_timeout(byte, 0)) {
        return std::nullopt;
    }

    return detail::key_from_posix_byte(byte);
#endif
}

inline KeyCode get_key_blocking() {
#if defined(_WIN32)
    // infinite loop on purpose
    // will return from inside the loop when a key is pressed
    // use for loop syntax instead of while(true) to avoid compiler warnings
    for (;;) {
        int const first {_getch()};
        KeyCode const key {
            first == 0 || first == 224
                ? detail::key_from_windows_code(_getch())
                : detail::key_from_byte(first)
        };

        if (key != KeyCode::UNKNOWN) {
            return key;
        }
    }
#else
    for (;;) {
        unsigned char byte {};
        if (!detail::read_byte_blocking(byte)) {
            return KeyCode::UNKNOWN;
        }

        KeyCode const key {detail::key_from_posix_byte(byte)};
        if (key != KeyCode::UNKNOWN) {
            return key;
        }
    }
#endif
}

} // namespace terminal_ctrl
