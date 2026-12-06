#ifndef CONSOLE_H_
#define CONSOLE_H_

#include <stdint.h>
#include <stdbool.h>

// ===== UART KEYS ===== 
#define UART_UNLOCK_FACE 4
#define UART_LOCK_FACE 5

typedef enum{
    NONE = 0,
    GAME_FLAPPY = 1,
    GAME_WHG = 2
} GameSelection;

typedef enum{
    CONSOLE_LOCKED,
    CONSOLE_HOME,
    CONSOLE_PLAYING
} ConsoleSelection;

typedef struct{
    GameSelection selectedGame;
    ConsoleSelection consoleState;
    bool unlockedFace;
} Console;

extern Console console;

void Console_DrawLockScreen(bool unlocked);
void Console_DrawImage(uint16_t x, uint16_t y, const uint16_t *img, uint16_t w, uint16_t h);
void Console_DrawHomeScreen(GameSelection selected);

#endif

