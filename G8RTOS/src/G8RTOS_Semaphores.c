// G8RTOS_Semaphores.c
// Date Created: 2023-07-25
// Date Updated: 2023-07-27
// Defines for semaphore functions

#include "../G8RTOS_Semaphores.h"

/************************************Includes***************************************/

#include "../G8RTOS_CriticalSection.h"
#include "../G8RTOS_Scheduler.h"
#include "inc/hw_types.h"
#include "inc/hw_nvic.h"

/************************************Includes***************************************/

/******************************Data Type Definitions********************************/
/******************************Data Type Definitions********************************/

/****************************Data Structure Definitions*****************************/
/****************************Data Structure Definitions*****************************/

/***********************************Externs*****************************************/
/***********************************Externs*****************************************/

/********************************Public Variables***********************************/

int32_t IBit_State;

/********************************Public Variables***********************************/

/********************************Public Functions***********************************/

// G8RTOS_InitSemaphore
// Initializes semaphore to a value. This is a critical section!
// Param "s": Pointer to semaphore
// Param "value": Value to initialize semaphore to
// Return: void
void G8RTOS_InitSemaphore(semaphore_t* s, int32_t value) {
    // Disable interrupts
    IBit_State = StartCriticalSection(); // IBit_State holds previous PRIMASK

    // Sets semaphore to value
    *s = value;

    // Enable interupts
    EndCriticalSection(IBit_State);
}



// G8RTOS_WaitSemaphore
// Waits on the semaphore to become available, decrements value by 1. This is a
// critical section!
// Currently spin-locks.
// Param "s": Pointer to semaphore
// Return: void

// Grabs semaphore
void G8RTOS_WaitSemaphore(semaphore_t* s) {
    // Disable interrupts
    IBit_State = StartCriticalSection(); // IBit_State holds previous PRIMASK
    
    (*s)--; // Decrement first now, because semaphore tracks how many blocked threads there are

    // If semaphore isn't available
    if(*s < 0){
        CurrentlyRunningThread->blocked = s; // Mark as blocked
        HWREG(NVIC_INT_CTRL) |= NVIC_INT_CTRL_PEND_SV; // Immediately context switch, since it's blocked
    }
  
    // Enable interupts
    EndCriticalSection(IBit_State);
}

// G8RTOS_SignalSemaphore
// Signals that the semaphore has been released by incrementing the value by 1.
// This is a critical section!
// Param "s": Pointer to semaphore
// Return: void

// Releases semaphore
void G8RTOS_SignalSemaphore(semaphore_t* s) {
    // Disable interrupts
    IBit_State = StartCriticalSection(); // IBit_State holds previous PRIMASK

    (*s)++; // Return semaphore

    // Now free up the first blocked thread in scheduler
    tcb_t* tracker = CurrentlyRunningThread->nextTCB; // Pointer to find next blocked thread

    if((*s) <= 0){ // If there are any threads waiting on this semaphore
        // Finds next blocked thread
        while(tracker->blocked != s){ 
            tracker = tracker->nextTCB;
        }
        tracker->blocked = 0;
    }

    // Enable interupts
    EndCriticalSection(IBit_State);
}

/********************************Public Functions***********************************/
