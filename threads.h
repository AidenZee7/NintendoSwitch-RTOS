// threads.h
// Date Created: 2023-07-26
// Date Updated: 2023-07-26
// Threads

#ifndef THREADS_H_
#define THREADS_H_

/************************************Includes***************************************/

#include "./G8RTOS/G8RTOS_Semaphores.h"


/************************************Includes***************************************/

#define TILE_SIZE 20

#define WHG_TILE_LIGHT 0xFFFF
#define WHG_TILE_DARK  0xF69A
#define WHG_SAFE_GREEN 0xA734

#define FLAPPY_SKY          0xEE4F
#define FLAPPY_YELLOW       0x2EFF
#define FLAPPY_ORANGE       0x1C7F
#define FLAPPY_PIPE_LIGHT   0x4732
#define FLAPPY_PIPE_GREEN   0x45A7
#define FLAPPY_PIPE_DARK    0x2BC2

/***********************************Semaphores**************************************/

semaphore_t sem_UART;
semaphore_t sem_I2CA;
semaphore_t sem_SPI;
semaphore_t sem_KillCube;
semaphore_t sem_PCA9555; 
semaphore_t sem_joystick;
semaphore_t sem_button;
semaphore_t sem_state;
semaphore_t sem_whgstate;
semaphore_t sem_console;

/***********************************Semaphores**************************************/


/********************************Thread Functions***********************************/

void Idle_Thread(void);
/*
void Flappy_LogicThread(void);
void Flappy_DrawThread(void);
void Flappy_GameStatusThread(void);
void Flappy_JumpThread(void);

void WHG_LogicThread(void);
void WHG_DrawThread(void);
void WHG_GameStatusThread(void);
*/
void NS_TestThread(void);
void NS_GameSelection(void);
void NS_LogicThread(void);
void NS_DrawThread(void);
void NS_GameStatusThread(void);
void Flappy_JumpThread(void);
void NS_UARTThread(void);
void WHG_DrawBackground(void);
void WHG_RestoreBackground(int x, int y, int w, int h);
void Flappy_DrawBird(int x, int y);
void Flappy_DrawPipe(int x, int y, int h);
        

// Periodic Events
void Get_Joystick(void);

// Aperiodic Events
void GPIOE_Handler(void);
void GPIOD_Handler(void);

/********************************Thread Functions***********************************/


#endif /* THREADS_H_ */

