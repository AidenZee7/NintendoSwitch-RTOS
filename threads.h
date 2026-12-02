// threads.h
// Date Created: 2023-07-26
// Date Updated: 2023-07-26
// Threads

#ifndef THREADS_H_
#define THREADS_H_

/************************************Includes***************************************/

#include "./G8RTOS/G8RTOS_Semaphores.h"


/************************************Includes***************************************/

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
        

// Periodic Events
void Get_Joystick(void);

// Aperiodic Events
void GPIOE_Handler(void);
void GPIOD_Handler(void);

/********************************Thread Functions***********************************/


#endif /* THREADS_H_ */

