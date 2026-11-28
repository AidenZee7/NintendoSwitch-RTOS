// G8RTOS_Threads.c
// Date Created: 2023-07-25
// Date Updated: 2025-07-09
// Defines for thread functions.

/************************************Includes***************************************/

#include "./threads.h"
#include "./flappy.h"

#include "./MultimodDrivers/multimod.h"
#include "./MiscFunctions/Shapes/inc/cube.h"
#include "./MiscFunctions/LinAlg/inc/linalg.h"
#include "./MiscFunctions/LinAlg/inc/quaternions.h"
#include "./MiscFunctions/LinAlg/inc/vect3d.h"

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

/************************************Includes***************************************/

/*************************************Defines***************************************/
// Assumes that the system clock is 16 MHz.
#define delay_0_1_s     (1600000/3)

/*************************************Defines***************************************/
#define JOYSTICK_FIFO 0
#define SPAWNCOOR_FIFO 1
/********************************Public Functions***********************************/
extern uint32_t SystemTime;

// Does nothing, lowest priority
void Idle_Thread(void){
    while(1);
}

void Flappy_LogicThread(void){
    while(1){
        G8RTOS_WaitSemaphore(&sem_state);
        if(game.state == FLAPPY_PLAYING){
            Flappy_HandleBirdGravity();
            Flappy_MovePipes();
            Flappy_CheckCollision();
            Flappy_CheckPipes();
            Flappy_CheckWin();
        }
        G8RTOS_SignalSemaphore(&sem_state);
        sleep(30);
    }
}

void Flappy_DrawThread(void){
    Flappy_Game previous;
    Flappy_Game current;
    bool firstDraw = true;

    while(1){
        G8RTOS_WaitSemaphore(&sem_state);
        current = game;
        G8RTOS_SignalSemaphore(&sem_state);
        

        if(firstDraw){
            G8RTOS_WaitSemaphore(&sem_SPI);
            ST7789_Fill(ST7789_BLACK);
            G8RTOS_SignalSemaphore(&sem_SPI);
            previous = current;
            firstDraw = false;
        }
        else{
            if(current.state == FLAPPY_PLAYING){
                G8RTOS_WaitSemaphore(&sem_SPI);

                // Erase old bird
                ST7789_DrawRectangle(
                    previous.flappy_bird.x - (previous.flappy_bird.xsize / 2), 
                    previous.flappy_bird.y - (previous.flappy_bird.ysize / 2), 
                    previous.flappy_bird.xsize, 
                    previous.flappy_bird.ysize, 
                    ST7789_BLACK);

                // Erase old pipes
                for(int i = 0; i < PIPE_COUNT; i++){
                    // Check for clipping
                    if(previous.pipes[i].x < 0 || previous.pipes[i].x + PIPE_WIDTH >= SCREEN_W){
                        continue;
                    }

                    // Top pipe
                    ST7789_DrawRectangle(
                        previous.pipes[i].x, 
                        0, 
                        PIPE_WIDTH, // width
                        previous.pipes[i].gap_pos - PIPE_GAP, // height
                        ST7789_BLACK);

                    // Bottom pipe
                    ST7789_DrawRectangle(
                        previous.pipes[i].x, 
                        previous.pipes[i].gap_pos, 
                        PIPE_WIDTH, // width
                        SCREEN_H - previous.pipes[i].gap_pos, // height
                        ST7789_BLACK);
                }

                // Draw bird
                ST7789_DrawRectangle(
                current.flappy_bird.x - (current.flappy_bird.xsize / 2), 
                current.flappy_bird.y - (current.flappy_bird.ysize / 2), 
                current.flappy_bird.xsize, 
                current.flappy_bird.ysize, 
                ST7789_BLUE);

                // Draw pipes
                for(int i = 0; i < PIPE_COUNT; i++){
                    // Check for clipping
                    if(current.pipes[i].x < 0 || current.pipes[i].x + PIPE_WIDTH >= SCREEN_W){
                        continue;
                    }

                    // Top pipe
                    ST7789_DrawRectangle(
                        current.pipes[i].x, 
                        0, 
                        PIPE_WIDTH, // width
                        current.pipes[i].gap_pos - PIPE_GAP, // height
                        ST7789_GREEN);

                    // Bottom pipe
                    ST7789_DrawRectangle(
                        current.pipes[i].x, 
                        current.pipes[i].gap_pos, 
                        PIPE_WIDTH, // width
                        SCREEN_H - current.pipes[i].gap_pos, // height
                        ST7789_GREEN);
                }

                G8RTOS_SignalSemaphore(&sem_SPI);
                previous = current;
            }
        }
        sleep(50);
    }
}

void Flappy_GameStatusThread(void){
    while(1){
        G8RTOS_WaitSemaphore(&sem_joystick);
        G8RTOS_WaitSemaphore(&sem_state);
        if(game.state == FLAPPY_READY){
            game.state = FLAPPY_PLAYING;
        }
        if(game.state == FLAPPY_LOST || game.state == FLAPPY_WIN){
            Flappy_Init();
            G8RTOS_WaitSemaphore(&sem_SPI);
            ST7789_Fill(ST7789_BLACK);
            G8RTOS_SignalSemaphore(&sem_SPI);
            game.state = FLAPPY_READY;
        }
        G8RTOS_SignalSemaphore(&sem_state);        
    }
}

void Flappy_JumpThread(void){
    while(1){
        G8RTOS_WaitSemaphore(&sem_PCA9555);
        G8RTOS_WaitSemaphore(&sem_state);
        if(game.state == FLAPPY_PLAYING){
            Flappy_DoBirdJump();
        }
        G8RTOS_SignalSemaphore(&sem_state);
    }
}

// Periodic Events
void Get_Joystick(void){
    G8RTOS_WriteFIFO(0, JOYSTICK_GetXY());
}

// Aperiodic Events
void GPIOE_Handler(void){
    GPIOIntClear(GPIO_PORTE_BASE, GPIO_PIN_4);
    G8RTOS_SignalSemaphore(&sem_PCA9555);
}

void GPIOD_Handler(void){
    GPIOIntClear(GPIO_PORTD_BASE, GPIO_PIN_2);
    G8RTOS_SignalSemaphore(&sem_joystick);
}



/********************************Public Functions***********************************/
