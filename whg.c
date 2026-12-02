#include "whg.h"
#include "threads.h"
#include <stdlib.h>

WHG_Game whggame;

void WHG_Init(void){
    // Initialize player
    whggame.player.x = SPAWNPOINT_X;
    whggame.player.y = SPAWNPOINT_Y;
    whggame.player.xsize = 16;
    whggame.player.ysize = 16;

    // Initialize obstacles
    whggame.obstacles[0].x = 80;
    whggame.obstacles[1].x = 120;
    whggame.obstacles[2].x = 160;
    whggame.obstacles[3].x = 200;
    whggame.obstacles[0].y = 80;
    whggame.obstacles[1].y = 120;
    whggame.obstacles[2].y = 160;
    whggame.obstacles[3].y = 200;
    for(int i = 0; i < OBSTACLE_COUNT; i++){
        whggame.obstacles[i].xsize = 9;
        whggame.obstacles[i].ysize = 9;
    }
    whggame.obstacles[0].vx = 0;
    whggame.obstacles[1].vx = 0;
    whggame.obstacles[2].vx = 16;
    whggame.obstacles[3].vx = -16;
    whggame.obstacles[0].vy = 16;
    whggame.obstacles[1].vy = -16;
    whggame.obstacles[2].vy = 0;
    whggame.obstacles[3].vy = 0;

    // Initialize state
    whggame.state = WHG_READY;
}

void WHG_CheckCollision(void){
    // Hit obstacle
    for(int i = 0; i < OBSTACLE_COUNT; i++){
        if(
            // Horizontal Overlap
            (whggame.obstacles[i].x - whggame.obstacles[i].xsize/2 < // obstacle left edge
            whggame.player.x + whggame.player.xsize/2) && // player right edge

            (whggame.obstacles[i].x + whggame.obstacles[i].xsize/2 > // obstacle right edge
            whggame.player.x - whggame.player.xsize/2) && // player left edge

            // Vertical Overlap
            (whggame.obstacles[i].y - whggame.obstacles[i].ysize/2 < // obstacle top edge
            whggame.player.y + whggame.player.ysize/2) && // player bottom edge

            (whggame.obstacles[i].y + whggame.obstacles[i].ysize/2 > // obstacle bottom edge
            whggame.player.y - whggame.player.ysize/2) // player top edge
        ){
            // Respawn Player
            WHG_RespawnPlayer();
        }
    }   
}

void WHG_CheckWin(void){
    if(whggame.player.x + whggame.player.xsize/2 >= SCREEN_W - ENDZONE_W){
        whggame.state = WHG_WIN;
    }
}

void WHG_MoveObstacles(void){
    for(int i = 0; i < OBSTACLE_COUNT; i++){
        // Move
        whggame.obstacles[i].x += whggame.obstacles[i].vx;
        whggame.obstacles[i].y += whggame.obstacles[i].vy;

        // Clamp and switch directions
        // X cases
        if(whggame.obstacles[i].x - whggame.obstacles[i].xsize/2 <= ENDZONE_W){
            whggame.obstacles[i].x = ENDZONE_W + whggame.obstacles[i].xsize/2;
            whggame.obstacles[i].vx = -whggame.obstacles[i].vx;
        }
        if(whggame.obstacles[i].x + whggame.obstacles[i].xsize/2 >= SCREEN_W - ENDZONE_W){
            whggame.obstacles[i].x = SCREEN_W - ENDZONE_W - whggame.obstacles[i].xsize/2;
            whggame.obstacles[i].vx = -whggame.obstacles[i].vx;
        }
        // Y cases
        if(whggame.obstacles[i].y - whggame.obstacles[i].ysize/2 <= 0){
            whggame.obstacles[i].y = whggame.obstacles[i].ysize/2;
            whggame.obstacles[i].vy = -whggame.obstacles[i].vy;
        }
        if(whggame.obstacles[i].y + whggame.obstacles[i].ysize/2 >= SCREEN_H){
            whggame.obstacles[i].y = SCREEN_H - whggame.obstacles[i].ysize/2;
            whggame.obstacles[i].vy = -whggame.obstacles[i].vy;
        }
    }
}

void WHG_RespawnPlayer(void){
    whggame.player.x = SPAWNPOINT_X;
    whggame.player.y = SPAWNPOINT_Y;
}

void WHG_MovePlayer(uint32_t joystick){
    int32_t joyX = (joystick & 0xFFFF);
    int32_t joyY = (joystick >> 16);

    // X movement
    if(joyX > JOYSTICK_CENTER + JOYSTICK_GRACE){
        whggame.player.x -= PLAYER_SPEED;
    }
    else if(joyX < JOYSTICK_CENTER - JOYSTICK_GRACE){
        whggame.player.x += PLAYER_SPEED;
    }

    // Y movement
    if(joyY > JOYSTICK_CENTER + JOYSTICK_GRACE){
        whggame.player.y += PLAYER_SPEED;
    }
    else if(joyY < JOYSTICK_CENTER - JOYSTICK_GRACE){
        whggame.player.y -= PLAYER_SPEED;
    }

    // Clamp X
    if(whggame.player.x - whggame.player.xsize/2 < 0){
        whggame.player.x = whggame.player.xsize/2;
    }
    if(whggame.player.x + whggame.player.xsize/2 > SCREEN_W){
        whggame.player.x = SCREEN_W - whggame.player.xsize/2;
    }

    // Clamp Y
    if(whggame.player.y - whggame.player.ysize/2 < 0){
        whggame.player.y = whggame.player.ysize/2;
    }
    if(whggame.player.y + whggame.player.ysize/2 > SCREEN_H){
        whggame.player.y = SCREEN_H - whggame.player.ysize/2;
    }
}



