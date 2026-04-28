#ifndef GAME_H
#define GAME_H

constexpr int GRID_SIZE = 10;
constexpr int TARGET_MATCHES = 10;

void game_init(void);
void game_render(void);
bool game_update(void); // Returns false if the game is over/quit

#endif // GAME_H
