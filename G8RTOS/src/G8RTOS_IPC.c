// G8RTOS_IPC.c
// Date Created: 2023-07-25
// Date Updated: 2023-07-27
// Defines for FIFO functions for interprocess communication

#include "../G8RTOS_IPC.h"

/************************************Includes***************************************/

#include "../G8RTOS_Semaphores.h"

/************************************Includes***************************************/

/******************************Data Type Definitions********************************/

#define FIFO_SIZE 16
#define MAX_NUMBER_OF_FIFOS 4

/******************************Data Type Definitions********************************/

/****************************Data Structure Definitions*****************************/

typedef struct G8RTOS_FIFO_t {
    int32_t buffer[FIFO_SIZE];
    int32_t *head;
    int32_t *tail;
    uint32_t lostData;
    semaphore_t currentSize;
    semaphore_t mutex;
} G8RTOS_FIFO_t;

/****************************Data Structure Definitions*****************************/

/***********************************Externs*****************************************/
/***********************************Externs*****************************************/

/********************************Public Variables***********************************/

static G8RTOS_FIFO_t FIFOs[MAX_NUMBER_OF_FIFOS];

/********************************Public Variables***********************************/

/********************************Public Functions***********************************/

// G8RTOS_InitFIFO
// Initializes FIFO, points head & tai to relevant buffer
// memory addresses.
// Param "FIFO_index": Index of FIFO block
// Return: int32_t, -1 if error (i.e. FIFO full), 0 if okay
int32_t G8RTOS_InitFIFO(uint32_t FIFO_index) {
    // Check if FIFOs full
    if(FIFO_index >= MAX_NUMBER_OF_FIFOS){
        return -1; // FIFO Full
    }

    // Point head/tail to default location (0)
    FIFOs[FIFO_index].head = &FIFOs[FIFO_index].buffer[0];
    FIFOs[FIFO_index].tail = &FIFOs[FIFO_index].buffer[0];

    // Initialize semaphores
    G8RTOS_InitSemaphore(&FIFOs[FIFO_index].currentSize, 0); // Nothing in yet
    G8RTOS_InitSemaphore(&FIFOs[FIFO_index].mutex, 1); // Nothing in yet

    return 0; // okay
}

// G8RTOS_ReadFIFO
// Reads data from head pointer of FIFO.
// Param "FIFO_index": Index of FIFO block
// Return: int32_t, data at head pointer
int32_t G8RTOS_ReadFIFO(uint32_t FIFO_index) {
    // Check if FIFO is empty, if it is, mark as blocked and move on. Must be first because 
    // if no data, it will be stuck, and producer needs mutex to write
    G8RTOS_WaitSemaphore(&FIFOs[FIFO_index].currentSize);

    // Check if FIFO is already being read by another thread, if it is, mark as blocked and move on
    G8RTOS_WaitSemaphore(&FIFOs[FIFO_index].mutex);

    int32_t returnData = *(FIFOs[FIFO_index].head);

    // Increment head pointer w/ circular buffer
    // Circular Buffer case
    if(FIFOs[FIFO_index].head == &FIFOs[FIFO_index].buffer[FIFO_SIZE - 1]){
        FIFOs[FIFO_index].head = &FIFOs[FIFO_index].buffer[0];
    }
    else{
        FIFOs[FIFO_index].head++; // Contiguous, next memory address
    }
    G8RTOS_SignalSemaphore(&FIFOs[FIFO_index].mutex); // Release mutex

    // No currentSize signal semaphore, as the data has been read now and is garbage

    return returnData;
}

// G8RTOS_WriteFIFO
// Writes data to tail of buffer.
// Param "FIFO_index": Index of FIFO block
// Return: 0/-1, 0 if success, -1 if error
// Head - oldest element, (READ), Tail - next insertion spot (WRITE)
int32_t G8RTOS_WriteFIFO(uint32_t FIFO_index, uint32_t data) {
    // If index is invalid throw a -1
    if(FIFO_index >= MAX_NUMBER_OF_FIFOS){
        return -1;
    } 

    // Check if FIFO is already being read/written by another thread, if it is, mark as blocked and move on
    G8RTOS_WaitSemaphore(&FIFOs[FIFO_index].mutex);  

    // Note: needs to be FIFO_SIZE-1 since, another thread could read, decrement currentSize before taking the mutex, then context switch,
    // leaving one less currentsize without actually reading it yet
    if(FIFOs[FIFO_index].currentSize >=FIFO_SIZE - 1){ // If full
        FIFOs[FIFO_index].lostData++; // Increase lost data

        // Increase head pointer during overwrites
        if(FIFOs[FIFO_index].head == &FIFOs[FIFO_index].buffer[FIFO_SIZE-1]){
            FIFOs[FIFO_index].head = &FIFOs[FIFO_index].buffer[0];
        }
        else{
            FIFOs[FIFO_index].head++;
        }
    }
    
    // Write data to FIFO
    *(FIFOs[FIFO_index].tail) = data;

    // Increment tail
    // Circular buffer edge case
    if(FIFOs[FIFO_index].tail == &FIFOs[FIFO_index].buffer[FIFO_SIZE-1]){
        FIFOs[FIFO_index].tail = &FIFOs[FIFO_index].buffer[0];
    }
    else{
        FIFOs[FIFO_index].tail++;
    }

    // Only increase current size if it was not full
    if(FIFOs[FIFO_index].currentSize < FIFO_SIZE - 1){
        G8RTOS_SignalSemaphore(&FIFOs[FIFO_index].currentSize); // Increase currentSize after something has written
    }    

    G8RTOS_SignalSemaphore(&FIFOs[FIFO_index].mutex);
    
    return 0; // Success

}

// CONTRADICTORY INFO, "larger than FIFOSIZE-1 inc data value and overwrite" lab doc - "throw error code"
/********************************Public Functions***********************************/
