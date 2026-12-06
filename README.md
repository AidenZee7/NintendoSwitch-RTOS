# Video Link
https://www.youtube.com/shorts/TrTnUEcq91M

# Project Overview
A handheld gaming console inspired by the Nintendo Switch, developed using a TM4C123 ARM Cortex-M4 microcontroller running on my custom real-time operating system and a BeagleBone Black running Linux. Like the switch, the console features hot-swappable microSD game cartridges, a facial ID lockscreen, and two playable games implemented from scratch.

# Real-Time Operating System
The device runs on a custom preemptive, multithreaded RTOS developed for the ARM Cortex-M4 architecture. The RTOS implements priority-based and round-robin scheduling, thread control blocks organized using a doubly linked list, and context switching written in ARM Assembly using the SysTick and PendSV interrupts.

Additionally, semaphores, mutexes, FIFOs, critical sections, thread sleeping, thread creation/deletion, and periodic and aperiodic events were implemented to support concurrent execution. Separate threads handle game logic, LCD rendering, UART communication, cartridge selection, and user input. Semaphores protect shared game structures and hardware peripherals from concurrent access.

# Game Cartridge Logic

The BeagleBone Black runs Linux on a microSD and contains a USB port. The game cartridge is simply another microSD that contains a text file for the game that can be plugged into that USB through an adapter. I created a directory in the BeagleBone so I could use it as a mount point and mounted the microSD card's file system to the directory (read-only). This needs to be done in order to access the files since the BeagleBone doesn't attach files to a directory automatically. A problem I ran into was the sudo commands needed to to mount/unmount the SD card. After a while, it requires a sudo password. To solve this, I created a custom configuration file to grant the program to use the specific mount/unmount commands without a sudo password.

Whenever a microSD card is inserted, the beagle reads the text file to identify which game it is. If it a different game, it sends a designated number to the Tiva via UART, and the Tiva handles the switching logic.

# Facial Detection Logic

This uses my laptop's camera to capture images and the BeagleBone to process them through a TCP socket connection (with my laptop as the server and the Beagle as the client). Since the images are too large, the laptop grayscales them to send it over the BeagleBone via WiFi. The BeagleBone uses the Haar Cascade classifier from OpenCV to detect faces. It then sends back the coordinates and dimensions of the face back to the laptop to draw bounding boxes on the camera feed. When a face is detected, the BeagleBone sends a designated number to the Tiva via UART, which handles the lockscreen logic. A UART mutex was needed here as the cartridge and face detection both shared the same UART peripheral.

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
