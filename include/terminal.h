#ifndef TERMINAL_H
#define TERMINAL_H

typedef enum {
    KEY_NONE,
    KEY_UP,
    KEY_DOWN,
    KEY_LEFT,
    KEY_RIGHT,
    KEY_SPACE,
    KEY_QUIT
} KeyInput;

void terminal_init(void);
void terminal_restore(void);
KeyInput get_keypress(void);

void sleep_ms(int ms);

#endif // TERMINAL_H
