#ifndef CONSOLE_H_
#define CONSOLE_H_

#include <stdint.h>
#include <stdbool.h>

// ===== DEFINES ===== 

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

#endif

