#include "terminal.h"
#include <stdio.h>
#include <stdlib.h>
#include <threads.h> // Modern C23 Standard threading for sleep
#include <time.h>

#ifdef _WIN32
// ==========================================
// WINDOWS IMPLEMENTATION
// ==========================================
#include <windows.h>
#include <conio.h>

static DWORD orig_out_mode;
static DWORD orig_in_mode;
static HANDLE hOut;

static HANDLE hIn;

void sleep_ms(int ms) {
    Sleep(ms);
}

void terminal_init(void) {
    hOut = GetStdHandle(STD_OUTPUT_HANDLE);
    hIn = GetStdHandle(STD_INPUT_HANDLE);
    GetConsoleMode(hOut, &orig_out_mode);
    GetConsoleMode(hIn, &orig_in_mode);
    SetConsoleMode(hOut, orig_out_mode | ENABLE_VIRTUAL_TERMINAL_PROCESSING);
}

void terminal_restore(void) {
    SetConsoleMode(hOut, orig_out_mode);
    SetConsoleMode(hIn, orig_in_mode);
}

KeyInput get_keypress(void) {
    if (_kbhit()) {
        int ch = _getch();
        if (ch == 0 || ch == 224) {
            switch (_getch()) {
                case 72: return KEY_UP;
                case 80: return KEY_DOWN;
                case 75: return KEY_LEFT;
                case 77: return KEY_RIGHT;
            }
        }
        if (ch == ' ') return KEY_SPACE;
        if (ch == 'q' || ch == 'Q') return KEY_QUIT;
    }
    return KEY_NONE;
}

#else
// ==========================================
// LINUX / POSIX IMPLEMENTATION (Alacritty/Zellij Compatible)
// ==========================================
#include <termios.h>
#include <unistd.h>
#include <fcntl.h>

static struct termios orig_termios;

// Modern C23 Standard Sleep (No POSIX macros required!)
void sleep_ms(int ms) {
    struct timespec ts;
    ts.tv_sec = ms / 1000;
    ts.tv_nsec = (ms % 1000) * 1000000;
    thrd_sleep(&ts, nullptr); // 'nullptr' is a C23 keyword
}

void terminal_init(void) {
    tcgetattr(STDIN_FILENO, &orig_termios);
    struct termios raw = orig_termios;
    raw.c_lflag &= ~(ECHO | ICANON);
    tcsetattr(STDIN_FILENO, TCSAFLUSH, &raw);

    // Non-blocking for real-time updates inside multiplexers
    int flags = fcntl(STDIN_FILENO, F_GETFL, 0);
    fcntl(STDIN_FILENO, F_SETFL, flags | O_NONBLOCK);
}

void terminal_restore(void) {
    tcsetattr(STDIN_FILENO, TCSAFLUSH, &orig_termios);
}


KeyInput get_keypress(void) {
    char c;
    if (read(STDIN_FILENO, &c, 1) == 1) {
        if (c == '\033') {
            char seq[2];
            // Read the rest of the ANSI escape sequence for arrow keys
            if (read(STDIN_FILENO, &seq[0], 1) == 1 && read(STDIN_FILENO, &seq[1], 1) == 1) {
                if (seq[0] == '[') {
                    switch (seq[1]) {
                        case 'A': return KEY_UP;
                        case 'B': return KEY_DOWN;
                        case 'C': return KEY_RIGHT;
                        case 'D': return KEY_LEFT;
                    }
                }
            }
        }
        if (c == ' ') return KEY_SPACE;
        if (c == 'q' || c == 'Q') return KEY_QUIT;
    }
    return KEY_NONE;
}
#endif
