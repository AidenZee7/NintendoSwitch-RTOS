# Video Link
https://www.youtube.com/shorts/TrTnUEcq91M

# Project Overview
A handheld gaming console inspired by the Nintendo Switch, developed using a TM4C123 ARM Cortex-M4 microcontroller running on my custom real-time operating system and a BeagleBone Black running Linux. Like the switch, the console features hot-swappable microSD game cartridges, a facial ID lockscreen, and two playable games implemented from scratch.

August 2026 - December 2026 | 3,000 lines of code | 120 hours

# [RTOS] Custom Real-Time Operating System Kernel
The device runs on a custom preemptive, multithreaded RTOS developed for the ARM Cortex-M4 architecture. The RTOS implements priority-based and round-robin scheduling, thread control blocks organized using a doubly linked list, and context switching written in ARM Assembly using the SysTick and PendSV interrupts.

Additionally, semaphores, mutexes, FIFOs, critical sections, thread sleeping, thread creation/deletion, and periodic and aperiodic events were implemented to support concurrent execution. Separate threads handle game logic, LCD rendering, UART communication, cartridge selection, and user input. Semaphores protect shared game structures and hardware peripherals from concurrent access.

# Architecture
<img width="902" height="462" alt="image" src="https://github.com/user-attachments/assets/746753af-6ddc-410b-83d7-e2e90455c19b" />

# Images
<table>
  <tr>
    <td align="center">
      <img src="https://github.com/user-attachments/assets/9b10c2ec-8879-4788-8024-11acb7c4850c" width="250"><br>
      <b>OpenCV Facial Detection</b>
    </td>
    <td align="center">
      <img src="https://github.com/user-attachments/assets/6d20863b-fd36-4db5-a4c7-d0b908647b84" width="250"><br>
      <b>Game Screen</b>
    </td>
    <td align="center">
      <img src="https://github.com/user-attachments/assets/441e1635-e833-4e3a-81d9-c06d02959a62" width="250"><br>
      <b>World's Hardest Game</b>
    </td>
  </tr>
  <tr>
    <td align="center">
      <img src="https://github.com/user-attachments/assets/30bee2b2-161d-4364-95a5-d810c9ae9a6c" width="250"><br>
      <b>Flappy Bird</b>
    </td>
    <td align="center">
      <img src="https://github.com/user-attachments/assets/a781b00b-4fd9-4baf-a643-1a07072737ef" width="250"><br>
      <b>No Game Detected</b>
    </td>
    <td align="center">
      <img src="https://github.com/user-attachments/assets/e2a12b3a-8656-4a88-a236-f8e018aa1f80" width="250"><br>
      <b>Lockscreen</b>
    </td>
  </tr>
</table>



# Nintendo Switch Design
I created 7 threads with priority-based scheduling as certain threads like jumping logic are more important than a drawing thread

* **Flappy_JumpThread() (Highest)** - Handles the button presses for flappy bird; needs to be the highest priority to minimize input delay for Flappy Bird

* **NS_UARTThread() (High)** - Handles UART communication from the BeagleBone. The BeagleBone sends signals whenever a game cartridges is switched and whenever a face is detected. This needs high priority to make sure communication is processed quickly

* **NS_GameSelection() (High)** - Handles game switching. This thread is always blocked until the UART fills the FIFO with a game selection. Needs to be high priority to support responsive game switching

* **NS_LogicThread() (Medium)** - Handles both game logic for both games. Does calculations every 30ms and then sleeps. Needs to have decent priority since updating the game needs to take precedence over game rendering

* **NS_GameStatusThread (Medium)** - Handles game states (like win/lose or restart). This thread is blocked on a semaphore until a joystick press (interrupt) occurs for a restart. Separating this from the game logic thread allows game state transitions to be event-driven rather than polled

* **NS_DrawThread (Low)** - Handles all LCD rendering. Drawing with SPI is very time consuming since it draws sequentially, this thread has a lower priority than user input, UART communication, and game logic

* **Idle_Thread (Lowest)** - "Throwaway" thread that ensures that the scheduler always has a valid thread to execute. It has the lowest priority so that it never takes precedence over a real thread

# Featured Games
**Flappy Bird:**
Bird movement with button-triggered jumping and gravity (w/ acceleration)
Randomized pipe gaps and continuous obstacle recycling
15 points to win

Original Game: https://flappy-bird-web.appspot.com/

**World's Hardest Game:** 
2D Player movement w/ joystick
Automatically respawns after death
Get to the other side without touching the blue obstacles to win

Original Game: https://www.coolmathgames.com/0-worlds-hardest-game?variant=next

# **[RTOS] Thread Control Blocks**
Each thread has its own TCB, which stores info about the thread for the scheduler. 
* stackPointer - stores a pointer to the thread's stack containing registers
* nextTCB - next tcb in linked list
* prevTCB - next tcb in linked list
* blocked - pointer to semaphore the thread is waiting on. if it's 0, it is not blocked
* priority - for the scheduler to decide which thread to run. 0 is the highest priority, 255 is the highest lowest
* alive - if alive, it is assigned to a thread
* asleep - indicates if thread is sleeping
* sleepCount - stores time when sleeping thread should wake up
* name - name of thread for debugging
* threadID - unique identifier for thread for termination

```
typedef struct tcb_t {
    int32_t* stackPointer;
    struct tcb_t* nextTCB;
    struct tcb_t* prevTCB;
    semaphore_t* blocked;
    uint8_t priority;
    bool alive;
    bool asleep;
    uint32_t sleepCount;
    char name[MAX_NAME_LENGTH];
    threadID_t threadID;
} tcb_t;
```
  
# [RTOS] SysTick
Internal timer that runs every 1 ms. Triggers PendSV (to context switch), wakes up sleeping threads that need to be woken up, and checks for periodic threads

# [RTOS] PendSV
Handles the context switching (written in assembly). Disables interrupts (since context switching cannot happen here without corrupting data), pushes remaining callee-saved registers (SysTick pushes caller-saved automatically), pushes the current stack pointer into the current tcb's sp to save it, calls the scheduler, grabs the new thread's stack pointer and stores it into the cpu's SP, pops registers, enables interrupts, then finally branches to the new thread.

# [RTOS] Critical Section
Protects sequential instructions that needs to be executed atomically. Entering a critical section disables interrupts (which also disables context switching), and enables the interrupts once the critical section has been exited. Written in assembly

# [RTOS] Semaphores, Mutexes, and Synchronization
Used for synchronization, since threads need to share resources in a multi-threaded OS. Whenever a thread needs a peripheral like UART, for example, other threads cannot use that and must wait until the thread is done using it. This is done by implementing init, wait, and signal semaphore functions. My semaphore here is just simply a signed 32-bit integer to track how many threads are waiting on a resource. I also use Mutexes here in the nintendo switch, but it is very similar to a binary semaphore, so I use a semaphore initialized to 1 to act as a mutex.

* **WaitSemaphore()** - Grabs semaphore. Immediately enters a critical section and decrements the semaphore. If the semaphore is negative (isn't available), it immediately blocks the thread that is waiting on the semaphore and triggers a context switches for efficiency. Whenever the semaphore is available, the thread will be unblocked.  
* **SignalSemaphore()** - Returns semaphore. Immediately enters a critical section and increments the semaphore. Loops through the doubly linked list of TCBs to find the next blocked thread that relies on this semaphore, and unblocks it.  
* **InitSemaphore()** - Just assigns a value to the semaphore within a critical section  

# [RTOS] Scheduler
Chooses the next thread to run in the TCB based on priority. Moves onto the next thread, finds the highest priority that is not asleep and blocked, and sets CurrentlyRunningThread to the highest priority TCB.

# [RTOS] Sleeping & Blocking
Both of these are here to improve CPU efficiency. Instead of a thread waiting for a semaphore to be released and constantly poll when it's running, the scheduler will take it out of consideration until the semaphore is available for that thread
* **Sleeping** - allows a thread to temporarily stop executing
* **Blocking** - occurs when a thread is waiting on a semaphore
  
# [RTOS] Inter-process Communication & FIFOs
The FIFO is needed as it lets threads read and send data to each other. It's just a simple implementation of a FIFO with size and mutex fields. The currentSize semaphore tracks the amount of unread data and blocks threads from trying to read an empty FIFO, and the mutex ensures that only one thread can read/write to the FIFO at a time
```
typedef struct G8RTOS_FIFO_t {
    int32_t buffer[FIFO_SIZE];
    int32_t *head;
    int32_t *tail;
    uint32_t lostData;
    semaphore_t currentSize;
    semaphore_t mutex;
} G8RTOS_FIFO_t;
```
* **InitFIFO()** - sets the head/tail pointers, size semaphore to 0, and mutex semaphore to 1
* **ReadFIFO()** - waits on the size semaphore to ensure there's data available to read, grabs the mutex, reads the data from the head, moves the head, releases the mutex, and returns the data
* **WriteFIFO()** - grabs the mutex, writes the data to the tail, moves the tail, signals the size semaphore (if FIFO wasn't full), and releases the mutex. The oldest data is written if it is at capacity

# [RTOS] Dynamic Threading, Aperiodic/Periodic Threads
Allows threads to be created and terminated while the RTOS is running. Since this involves modifying the doubly linked list of TCBs, these operations are performed within critical sections to prevent the scheduler from accessing a partially modified linked list

* **AddThread()** - Searches through the TCB array for an available slot (alive is false), initializes the TCB and its stack, assigns a priority and unique thread ID, and finally inserts the TCB into the doubly linked list by updating the surrounding TCB pointers
* **KillThread()** - Searches the doubly linked list to find the thread with the specified thread ID. Sets alive false and removes it from the linked list. If the thread being killed is the currently running thread, it triggers a context switch
* **KillSelf()** - Allows the currently running thread to terminate itself by calling KillThread() with its own thread ID

**Periodic Threads** - Allow tasks to execute at fixed time intervals. These are stored in a separate doubly linked list of Periodic Thread Control Blocks (PTCBs), which contain the function pointer, execution period, and next execution time. Every 1 ms, the SysTick handler traverses this linked list and checks whether any periodic events need to execute. If so, it executes the corresponding function and increments its next execution time by its period

**Aperiodic Threads** - Allow functions to execute in response to hardware events rather than at fixed time intervals. The interrupt vector table is relocated from flash memory to SRAM so that interrupt handlers can be registered at runtime. Add_APeriodicEvent() registers the function in the corresponding interrupt vector table entry, configures the interrupt priority, and enables the interrupt

```
typedef struct ptcb_t {
    void (*handler)(void);
    struct ptcb_t *previousPTCB;
    struct ptcb_t *nextPTCB;
    uint32_t period;
    uint32_t executeTime;
    uint32_t currentTime;
} ptcb_t;
```

# Game Cartridge Logic

The BeagleBone Black runs Linux on a microSD and contains a USB port. The game cartridge is simply another microSD that contains a text file for the game that can be plugged into that USB through an adapter. I created a directory in the BeagleBone so I could use it as a mount point and mounted the microSD card's file system to the directory (read-only). This needs to be done in order to access the files since the BeagleBone doesn't attach files to a directory automatically. A problem I ran into was the sudo commands needed to to mount/unmount the SD card. After a while, it requires a sudo password. To solve this, I created a custom configuration file to grant the program to use the specific mount/unmount commands without a sudo password.

Whenever a microSD card is inserted, the beagle reads the text file to identify which game it is. If it a different game, it sends a designated number to the Tiva via UART, and the Tiva handles the switching logic.

# Facial Detection Logic

This uses my laptop's camera to capture images and the BeagleBone to process them through a TCP socket connection (with my laptop as the server and the Beagle as the client). Since the images are too large, the laptop grayscales them to send it over the BeagleBone via WiFi. The BeagleBone uses the Haar Cascade classifier from OpenCV to detect faces. It then sends back the coordinates and dimensions of the face back to the laptop to draw bounding boxes on the camera feed. When a face is detected, the BeagleBone sends a designated number to the Tiva via UART, which handles the lockscreen logic. A UART mutex was needed here as the cartridge and face detection both shared the same UART peripheral.

