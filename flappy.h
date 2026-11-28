#ifndef FLAPPY_H_
#define FLAPPY_H_

#include <stdint.h>
#include <stdbool.h>

// ===== DEFINES ===== 
#define SCREEN_W 240
#define SCREEN_H 320
#define PIPE_WIDTH 16
#define PIPE_GAP 100
#define PIPE_VELOCITY -1
#define BIRD_ACCELERATION 0.3f
#define BIRD_JUMP_VELOCITY -4.8f
#define PIPE_COUNT 3
#define BIRD_X_POS 120
#define PIPE_SPACING 120

typedef enum{
    FLAPPY_READY,
    FLAPPY_PLAYING,
    FLAPPY_WIN,
    FLAPPY_LOST
} Flappy_Game_State;

typedef struct{
    float vy;
    int16_t x;
    float y;
    int16_t xsize;
    int16_t ysize;
} Flappy_Bird;

typedef struct{
    int16_t gap_pos; // gap_pos is the bottom edge
    int16_t x; // x is the left edge
    bool passed;
} Pipe;

typedef struct{
    int score;
    Flappy_Bird flappy_bird;
    Pipe pipes[PIPE_COUNT];
    Flappy_Game_State state;
} Flappy_Game;

extern Flappy_Game game;

void Flappy_Init(void);
void Flappy_CheckCollision(void);
void Flappy_CheckWin(void);
void Flappy_MovePipes(void);
void Flappy_DoBirdJump(void);
void Flappy_HandleBirdGravity(void);
void Flappy_CheckPipes(void);

#endif

