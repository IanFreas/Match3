#include "terminal.h"
#include "game.h"
#include <stdio.h>

#ifdef _WIN32
#include <windows.h>
#define SLEEP_MS(x) Sleep(x)
#else
#include <unistd.h>
#define SLEEP_MS(x) usleep((x) * 1000)
#endif

int main(void) {
    terminal_init();
    
    // Clear terminal screen entirely before starting the loop
    printf("\x1b[2J"); 

    game_init();

    bool running = true;
    while (running) {
        game_render();
        running = game_update();
        SLEEP_MS(30); // ~33 FPS to prevent pegging the CPU
    }

    terminal_restore();
    printf("\nThanks for playing!\n");
    return 0;
}
