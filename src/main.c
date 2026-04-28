#include "terminal.h"
#include "game.h"

#include <stdio.h>

#include <stdbool.h>

int main(void) {
    terminal_init();
    
    // Clear terminal screen entirely before starting the loop
    printf("\x1b[2J"); 


    game_init();

    bool running = true;
    while (running) {
        game_render();
        running = game_update();
        
        // Use the cross-platform function we built in terminal.c!
        sleep_ms(30); 
    }


    terminal_restore();

    printf("\nThanks for playing!\n");
    return 0;
}
