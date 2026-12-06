// Lab 3, uP2 Fall 2025
// Created: 2023-07-31
// Updated: 2025-07-09
// Lab 3 is intended to introduce you to RTOS concepts. In this, you will
// - configure the systick function
// - write asm functions for context switching
// - write semaphore functions
// - write scheduler functions to add threads / run scheduling algorithms
// - write critical section assembly functions

/************************************Includes***************************************/

#include "G8RTOS/G8RTOS.h"
#include "./MultimodDrivers/multimod.h"
#include "./MultimodDrivers/multimod_LaunchpadButtons.h"
#include "./MultimodDrivers/multimod_LaunchpadLED.h"
#include "./threads.h"
#include "./MiscFunctions/Shapes/inc/cube.h"
#include <inc/hw_ints.h>
#include <driverlib/fpu.h>
#include "./flappy.h"
#include "./whg.h"
#include "./console.h"


/************************************Includes***************************************/

/*************************************Defines***************************************/
/*************************************Defines***************************************/

/********************************Public Variables***********************************/

/********************************Public Variables***********************************/

/********************************Public Functions***********************************/


/********************************Public Functions***********************************/

/************************************MAIN*******************************************/




// Be sure to add in your source files from previous labs into "MultimodDrivers/src/"!
// If you made any modifications to the corresponding header files, be sure to update
// those, too.
int main(void) {
    float ffff = 8 / 3.0f; // random op

    // sysclock
    SysCtlClockSet(SYSCTL_SYSDIV_1 | SYSCTL_USE_OSC | SYSCTL_OSC_MAIN | SYSCTL_XTAL_16MHZ);

    //SysCtlClockSet(SYSCTL_SYSDIV_5 | SYSCTL_USE_PLL | SYSCTL_OSC_MAIN | SYSCTL_XTAL_16MHZ);

    // Initializes the necessary peripherals.
    UART_Init();
    BMI160_Init();
    OPT3001_Init();
    G8RTOS_Init();
    LaunchpadLED_Init();
    LaunchpadLED_PWMSetDuty(BLUE, 0.95f); // brightness
    LaunchpadButtons_Init();
    JOYSTICK_Init();
    JOYSTICK_IntEnable();
    MultimodButtons_Init();
    ST7789_Init();
    UART_BeagleBone_Init();
    G8RTOS_InitFIFO(0); // JOYSTICK_FIFO
    G8RTOS_InitFIFO(1); // SPAWNCOOR_FIFO
    G8RTOS_InitFIFO(2); // GAME_SELECTION

    /*

    Console console;

    console.selectedGame = GAME_WHG;

    switch(console.selectedGame){
        case GAME_FLAPPY:
            

            G8RTOS_AddThread(&Flappy_LogicThread, 0, "a");
            G8RTOS_AddThread(&Flappy_DrawThread, 0, "b");
            G8RTOS_AddThread(&Flappy_GameStatusThread, 0, "c");
            G8RTOS_AddThread(&Flappy_JumpThread, 0, "d");
        break;
        case GAME_WHG:
            

            G8RTOS_AddThread(&WHG_LogicThread, 0, "xxx");
            G8RTOS_AddThread(&WHG_DrawThread, 0, "k");
            G8RTOS_AddThread(&WHG_GameStatusThread, 0, "b");

        break;
    }
    */

    WHG_Init();
    Flappy_Init();

    G8RTOS_AddThread(&Idle_Thread, 100, "idle");
    G8RTOS_AddThread(&NS_GameSelection, 0, "sel");
    G8RTOS_AddThread(&NS_LogicThread, 0, "logic");
    G8RTOS_AddThread(&NS_DrawThread, 0, "draw");
    G8RTOS_AddThread(&NS_GameStatusThread, 0, "status");
    G8RTOS_AddThread(&Flappy_JumpThread, 0, "jump");
    // G8RTOS_AddThread(&NS_TestThread, 0, "test"); 
    G8RTOS_AddThread(&NS_UARTThread, 0, "uart"); 

    // Add threads, initialize semaphores here!  
    G8RTOS_Add_APeriodicEvent(&GPIOE_Handler, 1, INT_GPIOE);
    G8RTOS_Add_APeriodicEvent(&GPIOD_Handler, 1, INT_GPIOD);

    G8RTOS_Add_PeriodicEvent(Get_Joystick, 50, 25);
          
    // Init semaphore
    G8RTOS_InitSemaphore(&sem_UART, 1);
    G8RTOS_InitSemaphore(&sem_I2CA, 1);
    G8RTOS_InitSemaphore(&sem_SPI, 1);
    G8RTOS_InitSemaphore(&sem_KillCube, 1);
    G8RTOS_InitSemaphore(&sem_button, 1);
    
    G8RTOS_InitSemaphore(&sem_state, 1);
    G8RTOS_InitSemaphore(&sem_whgstate, 1);
    G8RTOS_InitSemaphore(&sem_console, 1);

    // Event Semaphores
    G8RTOS_InitSemaphore(&sem_PCA9555, 0);
    G8RTOS_InitSemaphore(&sem_joystick, 0);


    // Floating Point test
    FPUStackingDisable();

    // launch your RTOS!
    G8RTOS_Launch();

    // spin - the RTOS will take over now
    while (1);
}

/************************************MAIN*******************************************/
