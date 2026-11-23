// G8RTOS_Scheduler.c
// Date Created: 2023-07-25
// Date Updated: 2023-07-27
// Defines for scheduler functions

#include "../G8RTOS_Scheduler.h"

/************************************Includes***************************************/

#include <stdint.h>

#include "../G8RTOS_CriticalSection.h"

#include "inc/hw_types.h"
#include "inc/hw_ints.h"
#include "inc/hw_nvic.h"
#include "driverlib/systick.h"
#include "driverlib/sysctl.h"
#include "driverlib/interrupt.h"

/************************************Includes***************************************/

/********************************Private Variables**********************************/

// Thread Control Blocks - array to hold information for each thread
// initialize global variable here
static tcb_t threadControlBlocks[MAX_THREADS];

static ptcb_t pthreadControlBlocks[MAX_PTHREADS];

// Thread Stacks - array of arrays for individual stacks of each thread
// initialize global variable here
static int32_t threadStacks[MAX_THREADS][STACKSIZE];

#pragma DATA_SECTION(vectorTable, ".vtable")
static uint32_t vectorTable[155];

// initialize global variable here
static uint32_t numThreads;  // Current Number of Threads currently in the scheduler

// Current Number of Periodic Threads currently in the scheduler
static uint32_t NumberOfPThreads;

static uint32_t threadCounter = 0;


/********************************Private Variables**********************************/

/*******************************Private Functions***********************************/

static void InitSysTick(void) {
    SysTickEnable(); // Enables SysTick
    SysTickIntEnable(); // Enables interrupt for SysTick
    SysTickPeriodSet(SysCtlClockGet() / 1000); // Overflows every 1ms
    SysTickIntRegister(SysTick_Handler); // Assign ISR
    IntRegister(FAULT_PENDSV, PendSV_Handler); // Set PendSV (ISR)
}

/*******************************Private Functions***********************************/


/********************************Public Variables***********************************/

uint32_t SystemTime;

// reference currently running thread
tcb_t* CurrentlyRunningThread;

/********************************Public Variables***********************************/



/********************************Public Functions***********************************/



// G8RTOS_Init
// Initializes the RTOS by initializing system time.
// Return: void
void G8RTOS_Init() {
    // Initializes System Time
    SystemTime = 0;
    numThreads = 0;
    NumberOfPThreads = 0;
   
    uint32_t* newVTORTable = vectorTable;
    uint32_t* newTable = newVTORTable;
    uint32_t* oldTable = (uint32_t*) 0;

    for (int i = 0; i < 155; i++) {
        newTable[i] = oldTable[i];
    }

    HWREG(NVIC_VTABLE) = (uint32_t)newVTORTable;

}

// G8RTOS_Launch
// Launches the RTOS.
// Return: error codes, 0 if none
uint8_t G8RTOS_Launch() {
    // Set CurrentlyRunningThread
    CurrentlyRunningThread = &threadControlBlocks[0];

    // Init SysTick
    InitSysTick();

    // Set priorities of PendSV & SysTick to LOW
    IntPrioritySet(FAULT_SYSTICK, 0b11100000);
    IntPrioritySet(FAULT_PENDSV, 0b11100000);

    // Call G8RTOS_Start()
    G8RTOS_Start();
    return 0;
}

// G8RTOS_Scheduler
// Chooses next thread in the TCB. Round-robin scheduling.
// Return: void
void G8RTOS_Scheduler() {
    // Move to next thread
    CurrentlyRunningThread = CurrentlyRunningThread->nextTCB;

    // Base
    tcb_t* highestPriorityTCB = 0; // Set to nullptr
    tcb_t* checkPriorityTCB = CurrentlyRunningThread;

    // Find highest priority (0), must not be asleep, must not be blocked
    for(int i = 0; i < numThreads; i++){
        // If valid thread (non sleeping, awake)
        if(checkPriorityTCB->asleep == false && checkPriorityTCB->blocked == 0){
            // Replace if priority is higher
            if(highestPriorityTCB == 0 || highestPriorityTCB->priority > checkPriorityTCB->priority){ // > because 0 is highest
                highestPriorityTCB = checkPriorityTCB; // replacement
            }
        }
        checkPriorityTCB = checkPriorityTCB->nextTCB;
    }
    CurrentlyRunningThread = highestPriorityTCB;

}

// G8RTOS_AddThread
// - Adds threads to G8RTOS Scheduler
// - Checks if there are still available threads to insert to scheduler
// - Initializes the thread control block for the provided thread
// - Initializes the stack for the provided thread to hold a "fake context"
// - Sets stack thread control block stack pointer to top of thread stack
// - Sets up the next and previous thread control block pointers in a round robin fashion
// Param void* "threadToAdd": pointer to thread function address
// Return: scheduler error code
sched_ErrCode_t G8RTOS_AddThread(void (*threadToAdd)(void), uint8_t priority, char *name) {
    // so we can add threads in middle of OS
    int32_t IBit_State = StartCriticalSection();

    // Checks if available threads to insert to scheduler
    if(numThreads >= MAX_THREADS){
        EndCriticalSection(IBit_State);
        return -1; // THREAD_LIMIT_REACHED
    }
    numThreads++; // Increment
    threadCounter++; // For ID

    int insertIndex = -1;

    // Find index to insert
    for(int i = 0; i < MAX_THREADS; i++){
        if(threadControlBlocks[i].alive == false){
            insertIndex = i;
            break;
        }
    }

    // Init TCB for thread & Fake Context
    tcb_t* workingTCB = &threadControlBlocks[insertIndex];    

    if(numThreads == 1){ // If single thread
        workingTCB->nextTCB = workingTCB;
        workingTCB->prevTCB = workingTCB;
        CurrentlyRunningThread = workingTCB; // niche case when CurrentlyRunningThread is not initialized
        
    }
    else{   
        // New TCB
        workingTCB->nextTCB = CurrentlyRunningThread->nextTCB;
        workingTCB->prevTCB = CurrentlyRunningThread;

        // CurrentlyRunningThread
        CurrentlyRunningThread->nextTCB = workingTCB;

        // Next Node
        workingTCB->nextTCB->prevTCB = workingTCB;       
    }

    // Stack Initialization
    // Fill in fake values (except for thumb bit and PC)
    threadStacks[insertIndex][STACKSIZE-1] = 0x01000000; // Thumb bit
    threadStacks[insertIndex][STACKSIZE-2] = (int32_t)(threadToAdd); // R15 (PC)
    threadStacks[insertIndex][STACKSIZE-3] = 0x14141414; // R14 (LR)
    threadStacks[insertIndex][STACKSIZE-4] = 0x12121212; // R12
    threadStacks[insertIndex][STACKSIZE-5] = 0x03030303; // R3
    threadStacks[insertIndex][STACKSIZE-6] = 0x02020202; // R2
    threadStacks[insertIndex][STACKSIZE-7] = 0x01010101; // R1
    threadStacks[insertIndex][STACKSIZE-8] = 0x00000000; // R0
    threadStacks[insertIndex][STACKSIZE-9] = 0x11111111; // R11
    threadStacks[insertIndex][STACKSIZE-10] = 0x10101010; // R10
    threadStacks[insertIndex][STACKSIZE-11] = 0x09090909; // R9
    threadStacks[insertIndex][STACKSIZE-12] = 0x08080808; // R8
    threadStacks[insertIndex][STACKSIZE-13] = 0x07070707; // R7
    threadStacks[insertIndex][STACKSIZE-14] = 0x06060606; // R6
    threadStacks[insertIndex][STACKSIZE-15] = 0x05050505; // R5
    threadStacks[insertIndex][STACKSIZE-16] = 0x04040404; // R4

    // Sets SP
    workingTCB->stackPointer = &threadStacks[insertIndex][STACKSIZE-16];

    // Improved TCB Fields
    workingTCB->blocked = 0;
    workingTCB->priority = priority;
    workingTCB->alive = true;
    workingTCB->asleep = false;
    workingTCB->sleepCount = 0;
    workingTCB->threadID = threadCounter;
    for(int i = 0; i < MAX_NAME_LENGTH; i++){
        if(name[i] == '\0'){
            break; // undefined behavior
        }
        workingTCB->name[i] = name[i];
    }
    workingTCB->name[MAX_NAME_LENGTH-1] = '\0';

    EndCriticalSection(IBit_State);
    return 0;
}

// G8RTOS_Add_APeriodicEvent
// Param void* "AthreadToAdd": pointer to thread function address
// Param uint8_t "priority": Priorit of aperiodic event, [1..6]
// Param int32_t "IRQn": Interrupt request number that references the vector table. [0..155].
// Return: sched_ErrCode_t
sched_ErrCode_t G8RTOS_Add_APeriodicEvent(void (*AthreadToAdd)(void), uint8_t priority, int32_t IRQn) {
    int32_t IBit_State = StartCriticalSection(); // interrupt may occur when priority / enable interrupt is not set yet

    // Check for boundary errors
    if(IRQn < 1 || IRQn > 154 || priority < 1 || priority > 6){
        EndCriticalSection(IBit_State);
        return -1; // Error
    }

    // Fill in the memory address to run AthreadtoAdd during interrupts
    uint32_t* vectors = (uint32_t *)HWREG(NVIC_VTABLE);
    vectors[IRQn] = (uint32_t)AthreadToAdd; // Athread is the "ISR"

    // Set priority
    IntPrioritySet(IRQn, priority); // reg only looks at upper 3 bits << FIX THIS AFTER

    // Enable interrupt
    IntEnable(IRQn);

    EndCriticalSection(IBit_State);

    return 0;
}

// G8RTOS_Add_PeriodicEvent
// Adds periodic threads to G8RTOS Scheduler
// Function will initialize a periodic event struct to represent event.
// The struct will be added to a linked list of periodic events
// Param void* "PThreadToAdd": void-void function for P thread handler
// Param uint32_t "period": period of P thread to add
// Param uint32_t "execution": When to execute the periodic thread
// Return: sched_ErrCode_t
sched_ErrCode_t G8RTOS_Add_PeriodicEvent(void (*PThreadToAdd)(void), uint32_t period, uint32_t execution) {
    if(NumberOfPThreads >= MAX_PTHREADS){
        return -1; // max pthreads
    }

    ptcb_t* pt = &pthreadControlBlocks[NumberOfPThreads];

    // Shared fields
    pt->handler = PThreadToAdd;
    pt->period = period;
    pt->executeTime = execution;


    // If no pthreads (edge case)
    if(NumberOfPThreads == 0){
        pt->previousPTCB = pt;
        pt->nextPTCB = pt;
    }
    else{
        pt->nextPTCB = &pthreadControlBlocks[0];
        pt->previousPTCB = &pthreadControlBlocks[NumberOfPThreads-1];
        pt->previousPTCB->nextPTCB = pt;
        pt->nextPTCB->previousPTCB = pt;
    }

    // Increment NumPThreads
    NumberOfPThreads++;

    return NO_ERROR;   
}

// G8RTOS_KillThread
// Param uint32_t "threadID": ID of thread to kill
// Return: sched_ErrCode_t
sched_ErrCode_t G8RTOS_KillThread(threadID_t threadID) {
    // this modifies the doubly linked list. if it's interrupted then things could get corrupted
    int32_t IBit_State = StartCriticalSection();

    // Only remove if there's multiple threads
    if(numThreads <= 1){
        EndCriticalSection(IBit_State);
        return -1; // error
    }

    // Search for ThreadID
    tcb_t* pt = CurrentlyRunningThread; // start here, since array may have holes from dead threads
    for(int i = 0; i < numThreads; i++){
        if(pt->threadID != threadID){
            pt = pt->nextTCB;
        }
        else{
            pt->alive = false; // alive should be false

            // update pointers accordingly
            pt->prevTCB->nextTCB = pt->nextTCB;
            pt->nextTCB->prevTCB = pt->prevTCB;
            
            // if thread being killed is currently running thread
            if(CurrentlyRunningThread == pt){
                HWREG(NVIC_INT_CTRL) |= NVIC_INT_CTRL_PEND_SV; // call context switch
            }

            // decrement numThreads
            numThreads--;

            EndCriticalSection(IBit_State);
            return 0;
        }
    }

    EndCriticalSection(IBit_State);

    return -1; // if thread does not exist   	
}

// G8RTOS_KillSelf
// Kills currently running thread.
// Return: sched_ErrCode_t
sched_ErrCode_t G8RTOS_KillSelf() {
    return G8RTOS_KillThread(CurrentlyRunningThread->threadID);
}

// sleep
// Puts current thread to sleep
// Param uint32_t "durationMS": how many systicks to sleep for
void sleep(uint32_t durationMS) {
    CurrentlyRunningThread->sleepCount = SystemTime + durationMS; // Time it should wake up
    CurrentlyRunningThread->asleep = true; // Mark it as asleep
    HWREG(NVIC_INT_CTRL) |= NVIC_INT_CTRL_PEND_SV; // Trigger context switch immediately
}

// G8RTOS_GetThreadID
// Gets current thread ID.
// Return: threadID_t
threadID_t G8RTOS_GetThreadID(void) {
    return CurrentlyRunningThread->threadID;        //Returns the thread ID
}

// G8RTOS_GetNumberOfThreads
// Gets number of threads.
// Return: uint32_t
uint32_t G8RTOS_GetNumberOfThreads(void) {
    return numThreads;         //Returns the number of threads
}

// SysTick_Handler
// Increments system time, sets PendSV flag to start scheduler.
// Return: void
void SysTick_Handler() {
    // Increment system time
    SystemTime++;

    // Wake up all threads that need to be woken
    for(int i = 0; i < MAX_THREADS; i++){
        if(threadControlBlocks[i].sleepCount <= SystemTime && threadControlBlocks[i].asleep == true){
            threadControlBlocks[i].asleep = false;
        }
    }

    // Check for Periodic Events
    // If at least one
    if(NumberOfPThreads >= 1){
        ptcb_t* periodicPt = &pthreadControlBlocks[0];    
        for(int i = 0; i < NumberOfPThreads; i++){
            if(periodicPt->executeTime <= SystemTime){
                periodicPt->executeTime += periodicPt->period;
                periodicPt->handler(); // Execute the ISR
            }
        periodicPt = periodicPt->nextPTCB;
        }  
    }  

    // Sets PendSV flag (mark as pending)
    HWREG(NVIC_INT_CTRL) |= NVIC_INT_CTRL_PEND_SV;

}

