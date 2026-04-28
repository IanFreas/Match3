#include "game.h"
#include "terminal.h"
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Game State
static char board[GRID_SIZE][GRID_SIZE];
static int cursor_x = 0;
static int cursor_y = 0;
static bool selected = false;
static int sel_x = -1;
static int sel_y = -1;
static int matches_made = 0;

static const char chars[3] = {'R', 'G', 'B'};

static char get_random_gem(void) {
    return chars[rand() % 3];
}

// Ensure no pre-existing matches on initialization
static void fill_board(void) {
    for (int y = 0; y < GRID_SIZE; y++) {
        for (int x = 0; x < GRID_SIZE; x++) {
            do {
                board[y][x] = get_random_gem();
            } while ((x >= 2 && board[y][x] == board[y][x-1] && board[y][x] == board[y][x-2]) ||
                     (y >= 2 && board[y][x] == board[y-1][x] && board[y][x] == board[y-2][x]));
        }
    }
}

void game_init(void) {
    srand((unsigned int)time(nullptr));
    fill_board();
}

static void print_gem(char gem, bool highlight) {
    const char* color = "\x1b[0m"; // default
    if (gem == 'R') color = "\x1b[31m";
    if (gem == 'G') color = "\x1b[32m";
    if (gem == 'B') color = "\x1b[34m";

    const char* bg = highlight ? "\x1b[47m" : ""; // white background if highlighted
    printf("%s%s %c \x1b[0m", bg, color, gem);
}

void game_render(void) {
    printf("\x1b[H"); // Move cursor to top left (prevents flicker)
    printf("=== MATCH 3 ===  [Matches: %d/%d]\n", matches_made, TARGET_MATCHES);
    printf("Arrows: Move | Space: Select | Q: Quit\n\n");

    for (int y = 0; y < GRID_SIZE; y++) {
        for (int x = 0; x < GRID_SIZE; x++) {
            bool highlight = (x == cursor_x && y == cursor_y) || (selected && x == sel_x && y == sel_y);
            print_gem(board[y][x], highlight);
        }
        printf("\n");
    }
}

[[nodiscard]] static bool resolve_matches(void) {
    bool found_match = false;
    bool remove[GRID_SIZE][GRID_SIZE] = {{false}};

    // Find Horizontal Matches
    for (int y = 0; y < GRID_SIZE; y++) {
        for (int x = 0; x < GRID_SIZE - 2; x++) {
            if (board[y][x] == board[y][x+1] && board[y][x] == board[y][x+2]) {
                remove[y][x] = remove[y][x+1] = remove[y][x+2] = true;
                found_match = true;
            }
        }
    }

    // Find Vertical Matches
    for (int y = 0; y < GRID_SIZE - 2; y++) {
        for (int x = 0; x < GRID_SIZE; x++) {
            if (board[y][x] == board[y+1][x] && board[y][x] == board[y+2][x]) {
                remove[y][x] = remove[y+1][x] = remove[y+2][x] = true;
                found_match = true;
            }
        }
    }

    if (!found_match) return false;

    matches_made++; // Increment score
    
    // Drop gems
    for (int x = 0; x < GRID_SIZE; x++) {
        int write_y = GRID_SIZE - 1;
        for (int y = GRID_SIZE - 1; y >= 0; y--) {
            if (!remove[y][x]) {
                board[write_y][x] = board[y][x];
                write_y--;
            }
        }
        // Fill top
        while (write_y >= 0) {
            board[write_y][x] = get_random_gem();
            write_y--;
        }
    }

    return true;
}

static void try_swap(int dx, int dy) {
    int nx = (sel_x + dx + GRID_SIZE) % GRID_SIZE;
    int ny = (sel_y + dy + GRID_SIZE) % GRID_SIZE;

    // Swap
    char temp = board[sel_y][sel_x];
    board[sel_y][sel_x] = board[ny][nx];
    board[ny][nx] = temp;

    // v1.1
    // Adding in a 1 second sleep to show what's actually happening on the screen
    
    game_render();
    sleep_ms(3000);

    // If no match occurs, revert swap
    if (!resolve_matches()) {
        temp = board[sel_y][sel_x];
        board[sel_y][sel_x] = board[ny][nx];
        board[ny][nx] = temp;
    } else {
        // Handle cascade (chain reactions)
        while(resolve_matches()) {}
    }

    selected = false; 
    cursor_x = nx;
    cursor_y = ny;
}

bool game_update(void) {
    if (matches_made >= TARGET_MATCHES) {
        printf("\n\x1b[32mYOU WIN!\x1b[0m\n");
        return false;
    }

    KeyInput key = get_keypress();
    if (key == KEY_QUIT) return false;

    if (key == KEY_SPACE) {
        if (!selected) {
            selected = true;
            sel_x = cursor_x;
            sel_y = cursor_y;
        } else {
            selected = false; // Toggle off
        }
    }

    int dx = 0, dy = 0;
    if (key == KEY_UP) dy = -1;
    if (key == KEY_DOWN) dy = 1;
    if (key == KEY_LEFT) dx = -1;
    if (key == KEY_RIGHT) dx = 1;

    if (dx != 0 || dy != 0) {
        if (selected) {
            try_swap(dx, dy);
        } else {
            // Apply wrap-around rules via modulo arithmetic
            cursor_x = (cursor_x + dx + GRID_SIZE) % GRID_SIZE;
            cursor_y = (cursor_y + dy + GRID_SIZE) % GRID_SIZE;
        }
    }

    return true;
}
