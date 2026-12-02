#ifndef WHG_H_
#define WHG_H_

#include <stdint.h>
#include <stdbool.h>

// ===== DEFINES ===== 
#define SCREEN_W 240
#define SCREEN_H 320
#define OBSTACLE_COUNT 4
#define SPAWNPOINT_X 40
#define SPAWNPOINT_Y 160
#define PLAYER_SPEED 2
#define JOYSTICK_CENTER 2048
#define JOYSTICK_GRACE 500

// ENDZONES
#define ENDZONE_W 20

/*

#define PIPE_WIDTH 8
#define PIPE_GAP 100
#define PIPE_VELOCITY -1
#define BIRD_ACCELERATION 0.3f
#define BIRD_JUMP_VELOCITY -4.8f

#define BIRD_X_POS 120
#define PIPE_SPACING 120
*/

typedef enum{
    WHG_READY,
    WHG_PLAYING,
    WHG_WIN
} WHG_Game_State;

typedef struct{
    int16_t x; // centered at middle
    int16_t y; // centered at middle
    int16_t xsize;
    int16_t ysize;
} Player;

typedef struct{
    int16_t x; // centered at middle
    int16_t y; // centered at middle
    int16_t xsize;
    int16_t ysize;
    int16_t vx;
    int16_t vy;
} Obstacle;

typedef struct{
    Player player;
    Obstacle obstacles[OBSTACLE_COUNT];
    WHG_Game_State state;
} WHG_Game;

extern WHG_Game whggame;

void WHG_Init(void);
void WHG_CheckCollision(void);
void WHG_RespawnPlayer(void);
void WHG_CheckWin(void);
void WHG_MoveObstacles(void);
void WHG_MovePlayer(uint32_t joystick);


#endif

