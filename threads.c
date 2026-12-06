// G8RTOS_Threads.c
// Date Created: 2023-07-25
// Date Updated: 2025-07-09
// Defines for thread functions.

/************************************Includes***************************************/

#include "./threads.h"
#include "./flappy.h"
#include "./whg.h"
#include "./console.h"
#include <driverlib/uart.h>
#include <inc/hw_memmap.h>
#include "./MultimodDrivers/multimod.h"
#include "./MiscFunctions/Shapes/inc/cube.h"
#include "./MiscFunctions/LinAlg/inc/linalg.h"
#include "./MiscFunctions/LinAlg/inc/quaternions.h"
#include "./MiscFunctions/LinAlg/inc/vect3d.h"
#include "./MultimodDrivers/GFX_Library.h"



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

/*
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

void WHG_LogicThread(void){
    while(1){
        uint32_t joy = G8RTOS_ReadFIFO(0);
        G8RTOS_WaitSemaphore(&sem_whgstate);
        if(whggame.state == WHG_PLAYING){
            WHG_MovePlayer(joy);
            WHG_MoveObstacles();
            WHG_CheckCollision();
            WHG_CheckWin();
        }
        G8RTOS_SignalSemaphore(&sem_whgstate);
        sleep(30);
    }
}

void WHG_DrawThread(void){
    WHG_Game previous;
    WHG_Game current;
    bool firstDraw = true;

    while(1){
        G8RTOS_WaitSemaphore(&sem_whgstate);
        current = whggame;
        G8RTOS_SignalSemaphore(&sem_whgstate);

        G8RTOS_WaitSemaphore(&sem_SPI);

        if(firstDraw){
            ST7789_Fill(ST7789_BLACK);
            // Endzones
            ST7789_DrawRectangle(SCREEN_W - ENDZONE_W - 20, 0, 2, SCREEN_H, ST7789_GREEN);
            firstDraw = false;
        }
        else{
            // Erase old player
            ST7789_DrawRectangle(
                previous.player.x - previous.player.xsize/2,
                previous.player.y - previous.player.ysize/2,
                previous.player.xsize,
                previous.player.ysize,
                ST7789_BLACK
            );

            // Erase old obstacles
            for(int i = 0; i < OBSTACLE_COUNT; i++){
                ST7789_DrawRectangle(
                    previous.obstacles[i].x - previous.obstacles[i].xsize/2,
                    previous.obstacles[i].y - previous.obstacles[i].ysize/2,
                    previous.obstacles[i].xsize,
                    previous.obstacles[i].ysize,
                    ST7789_BLACK
                );
            }
        }

        // Draw player
        ST7789_DrawRectangle(
            current.player.x - current.player.xsize/2,
            current.player.y - current.player.ysize/2,
            current.player.xsize,
            current.player.ysize,
            ST7789_RED
        );

        // Draw obstacles
        for(int i = 0; i < OBSTACLE_COUNT; i++){
            ST7789_DrawRectangle(
                current.obstacles[i].x - current.obstacles[i].xsize/2,
                current.obstacles[i].y - current.obstacles[i].ysize/2,
                current.obstacles[i].xsize,
                current.obstacles[i].ysize,
                ST7789_BLUE
            );
        }

        // Endzones
        ST7789_DrawRectangle(SCREEN_W - ENDZONE_W - 20, 0, 2, SCREEN_H, ST7789_GREEN);

        G8RTOS_SignalSemaphore(&sem_SPI);

        previous = current;
        sleep(30);
    }
}

void WHG_GameStatusThread(void){
    while(1){
        G8RTOS_WaitSemaphore(&sem_joystick);
        G8RTOS_WaitSemaphore(&sem_whgstate);
        if(whggame.state == WHG_READY){
            whggame.state = WHG_PLAYING;
        }
        if(whggame.state == WHG_WIN){ // replay
            WHG_Init();
            G8RTOS_WaitSemaphore(&sem_SPI);
            ST7789_Fill(ST7789_BLACK);
            G8RTOS_SignalSemaphore(&sem_SPI);
            whggame.state = WHG_READY;
        }
        G8RTOS_SignalSemaphore(&sem_whgstate);        
    }
}

*/

void NS_LogicThread(void){
    while(1){

        G8RTOS_WaitSemaphore(&sem_console);

        // Sleep if not in game state
        if(console.consoleState != CONSOLE_PLAYING){
            G8RTOS_SignalSemaphore(&sem_console);
            sleep(30);
            continue;
        }

        switch(console.selectedGame){

            case GAME_FLAPPY:

                G8RTOS_WaitSemaphore(&sem_state);

                if(game.state == FLAPPY_PLAYING && console.consoleState == CONSOLE_PLAYING){
                    Flappy_HandleBirdGravity();
                    Flappy_MovePipes();
                    Flappy_CheckCollision();
                    Flappy_CheckPipes();
                    Flappy_CheckWin();
                }

                G8RTOS_SignalSemaphore(&sem_state);
                break;

            case GAME_WHG: {

                G8RTOS_SignalSemaphore(&sem_console);

                uint32_t joy = G8RTOS_ReadFIFO(0);

                G8RTOS_WaitSemaphore(&sem_console);

                if(console.selectedGame == GAME_WHG && console.consoleState == CONSOLE_PLAYING){

                    G8RTOS_WaitSemaphore(&sem_whgstate);

                    if(whggame.state == WHG_PLAYING){
                        WHG_MovePlayer(joy);
                        WHG_MoveObstacles();
                        WHG_CheckCollision();
                        WHG_CheckWin();
                    }

                    G8RTOS_SignalSemaphore(&sem_whgstate);
                }
                break;
            }

            case NONE:
                break;
        }

        G8RTOS_SignalSemaphore(&sem_console);

        sleep(30);
    }
}


void WHG_DrawBackground(void){

    for(int y = 0; y < SCREEN_H; y += TILE_SIZE){
        for(int x = 0; x < SCREEN_W; x += TILE_SIZE){

            uint16_t color;

            if(x < ENDZONE_W || x >= SCREEN_W - ENDZONE_W){
                color = WHG_SAFE_GREEN;
            }
            else if((x / TILE_SIZE + y / TILE_SIZE) % 2 == 0){
                color = WHG_TILE_LIGHT;
            }
            else{
                color = WHG_TILE_DARK;
            }

            ST7789_DrawRectangle(x, y, TILE_SIZE,
                                 TILE_SIZE, color);
        }
    }
}


void WHG_RestoreBackground(int x, int y, int w, int h){

    int xEnd = x + w;
    int yEnd = y + h;

    if(x < 0) x = 0;
    if(y < 0) y = 0;
    if(xEnd > SCREEN_W) xEnd = SCREEN_W;
    if(yEnd > SCREEN_H) yEnd = SCREEN_H;

    for(int row = y; row < yEnd; row++){

        int col = x;

        while(col < xEnd){

            uint16_t color;

            if(col < ENDZONE_W ||
               col >= SCREEN_W - ENDZONE_W){
                color = WHG_SAFE_GREEN;
            }
            else if((col / TILE_SIZE +
                     row / TILE_SIZE) % 2 == 0){
                color = WHG_TILE_LIGHT;
            }
            else{
                color = WHG_TILE_DARK;
            }

            // Find the next tile boundary
            int nextCol = ((col / TILE_SIZE) + 1) * TILE_SIZE;

            if(nextCol > xEnd){
                nextCol = xEnd;
            }

            ST7789_DrawRectangle(col, row,
                                 nextCol - col, 1, color);

            col = nextCol;
        }
    }
}

void Flappy_DrawBird(int x, int y){
    ST7789_DrawRectangle(x + 1, y + 1, 7, 7, ST7789_BLACK);

    // Body
    ST7789_DrawRectangle(x + 2, y + 2, 5, 5, FLAPPY_YELLOW);

    // Eye
    ST7789_DrawRectangle(x + 4, y + 2, 3, 3, ST7789_WHITE);

    // Pupil
    ST7789_DrawRectangle(x + 6, y + 3, 1, 2, ST7789_BLACK);

    // Beak
    ST7789_DrawRectangle(x + 6, y + 5, 3, 2, FLAPPY_ORANGE);

    // Wing
    ST7789_DrawRectangle(x + 1, y + 4, 3, 2, FLAPPY_YELLOW);
}

void Flappy_DrawPipe(int x, int y, int h){
    ST7789_DrawRectangle(x, y, 2, h, FLAPPY_PIPE_LIGHT);
    ST7789_DrawRectangle(x + 2, y, PIPE_WIDTH - 4, h, FLAPPY_PIPE_GREEN);
    ST7789_DrawRectangle(x + PIPE_WIDTH - 2, y, 2, h, FLAPPY_PIPE_DARK);
}

void NS_DrawThread(void){

    // Game Obj
    Flappy_Game flappyPrevious;
    Flappy_Game flappyCurrent;
    WHG_Game whgPrevious;
    WHG_Game whgCurrent;

    bool firstDraw = true;
    GameSelection previousGame = NONE;
    ConsoleSelection previousState = CONSOLE_LOCKED;
    bool previousUnlocked = false;
    GameSelection selected;
    ConsoleSelection state;
    bool unlocked;
    uint32_t drawDelay = 30;

    while(1){

        G8RTOS_WaitSemaphore(&sem_console);
        selected = console.selectedGame;
        state = console.consoleState;
        unlocked = console.unlockedFace;
        G8RTOS_SignalSemaphore(&sem_console);

        // Changes
        if(selected != previousGame || state != previousState || unlocked != previousUnlocked){
            previousGame = selected;
            previousState = state;
            previousUnlocked = unlocked;
            firstDraw = true;
        }

        // Screen Draw Logic
        switch(state){
            case CONSOLE_LOCKED:
                if(firstDraw){
                    G8RTOS_WaitSemaphore(&sem_SPI);
                    Console_DrawLockScreen(unlocked);
                    G8RTOS_SignalSemaphore(&sem_SPI);
                    firstDraw = false;
    
                }
                sleep(drawDelay);
                continue;
            
            case CONSOLE_HOME:
                if(firstDraw){
                    G8RTOS_WaitSemaphore(&sem_SPI);
                    Console_DrawHomeScreen(selected);
                    G8RTOS_SignalSemaphore(&sem_SPI);
                    firstDraw = false;
    
                }
                sleep(drawDelay);
                continue;
            
            default:
                break;
        }

        // Game Draw Logic
        switch(selected){

            case GAME_FLAPPY:

                drawDelay = 15;

                G8RTOS_WaitSemaphore(&sem_state);
                flappyCurrent = game;
                G8RTOS_SignalSemaphore(&sem_state);

                if(firstDraw){
                    G8RTOS_WaitSemaphore(&sem_SPI);

                    ST7789_Fill(FLAPPY_SKY);

                    G8RTOS_SignalSemaphore(&sem_SPI);

                    flappyPrevious = flappyCurrent;
                    firstDraw = false;
                }
                else{
                    if(flappyCurrent.state == FLAPPY_PLAYING){

                        G8RTOS_WaitSemaphore(&sem_SPI);

                        // Erase old bird
                        ST7789_DrawRectangle(
                            flappyPrevious.flappy_bird.x -
                            (flappyPrevious.flappy_bird.xsize / 2),

                            flappyPrevious.flappy_bird.y -
                            (flappyPrevious.flappy_bird.ysize / 2),

                            flappyPrevious.flappy_bird.xsize,
                            flappyPrevious.flappy_bird.ysize,
                            FLAPPY_SKY);

                        // Erase old pipes
                        for(int i = 0; i < PIPE_COUNT; i++){

                            // Check for clipping
                            if(flappyPrevious.pipes[i].x < 0 ||
                               flappyPrevious.pipes[i].x +
                               PIPE_WIDTH >= SCREEN_W){
                                continue;
                            }

                            // Top pipe
                            ST7789_DrawRectangle(
                                flappyPrevious.pipes[i].x,
                                0,
                                PIPE_WIDTH,
                                flappyPrevious.pipes[i].gap_pos -
                                PIPE_GAP,
                                FLAPPY_SKY);

                            // Bottom pipe
                            ST7789_DrawRectangle(
                                flappyPrevious.pipes[i].x,
                                flappyPrevious.pipes[i].gap_pos,
                                PIPE_WIDTH,
                                SCREEN_H -
                                flappyPrevious.pipes[i].gap_pos,
                                FLAPPY_SKY);
                        }

                        // Draw bird
                        Flappy_DrawBird(flappyCurrent.flappy_bird.x - (flappyCurrent.flappy_bird.xsize / 2), flappyCurrent.flappy_bird.y - (flappyCurrent.flappy_bird.ysize / 2));

                        // Draw pipes
                        for(int i = 0; i < PIPE_COUNT; i++){

                            // Check for clipping
                            if(flappyCurrent.pipes[i].x < 0 ||
                               flappyCurrent.pipes[i].x +
                               PIPE_WIDTH >= SCREEN_W){
                                continue;
                            }

                            // Top pipe
                            Flappy_DrawPipe(flappyCurrent.pipes[i].x, 0, flappyCurrent.pipes[i].gap_pos - PIPE_GAP);

                            // Bottom pipe
                            Flappy_DrawPipe(flappyCurrent.pipes[i].x, flappyCurrent.pipes[i].gap_pos, SCREEN_H - flappyCurrent.pipes[i].gap_pos);
                        }

                        G8RTOS_SignalSemaphore(&sem_SPI);

                        flappyPrevious = flappyCurrent;
                    }
                }

                // Display score

                if(flappyCurrent.state == FLAPPY_PLAYING){

                    char scoreText[] = "Score: 00";

                    scoreText[7] = '0' + (flappyCurrent.score / 10);
                    scoreText[8] = '0' + (flappyCurrent.score % 10);

                    G8RTOS_WaitSemaphore(&sem_SPI);

                    display_setTextSize(2);
                    display_setTextColorBg(ST7789_BLACK, FLAPPY_SKY);
                    display_setCursor(66, 25);
                    display_printString((uint8_t*)scoreText);

                    G8RTOS_SignalSemaphore(&sem_SPI);
                }
                break;

            case GAME_WHG:

                drawDelay = 30;

                G8RTOS_WaitSemaphore(&sem_whgstate);
                whgCurrent = whggame;
                G8RTOS_SignalSemaphore(&sem_whgstate);

                G8RTOS_WaitSemaphore(&sem_SPI);

                if(firstDraw){

                    WHG_DrawBackground();
                    firstDraw = false;
                }
                else{
                    // Background under prev player
                    WHG_RestoreBackground(
                        whgPrevious.player.x -
                        whgPrevious.player.xsize/2,
                        whgPrevious.player.y -
                        whgPrevious.player.ysize/2,
                        whgPrevious.player.xsize,
                        whgPrevious.player.ysize);

                    // Background under prev obstacles
                    for(int i = 0; i < OBSTACLE_COUNT; i++){
                        WHG_RestoreBackground(
                            whgPrevious.obstacles[i].x -
                            whgPrevious.obstacles[i].xsize/2,
                            whgPrevious.obstacles[i].y -
                            whgPrevious.obstacles[i].ysize/2,
                            whgPrevious.obstacles[i].xsize,
                            whgPrevious.obstacles[i].ysize);
                    }
                    
                }

                // Draw player
                ST7789_DrawRectangle(
                    whgCurrent.player.x -
                    whgCurrent.player.xsize/2,

                    whgCurrent.player.y -
                    whgCurrent.player.ysize/2,

                    whgCurrent.player.xsize,
                    whgCurrent.player.ysize,
                    ST7789_RED);

                // Draw obstacles
                for(int i = 0; i < OBSTACLE_COUNT; i++){

                    ST7789_DrawRectangle(
                        whgCurrent.obstacles[i].x -
                        whgCurrent.obstacles[i].xsize/2,

                        whgCurrent.obstacles[i].y -
                        whgCurrent.obstacles[i].ysize/2,

                        whgCurrent.obstacles[i].xsize,
                        whgCurrent.obstacles[i].ysize,
                        ST7789_BLUE);
                }

                G8RTOS_SignalSemaphore(&sem_SPI);

                whgPrevious = whgCurrent;

                break;

            case NONE:

                drawDelay = 30;
                break;
        }

        sleep(drawDelay);
    }
}
void NS_GameStatusThread(void){
    while(1){

        G8RTOS_WaitSemaphore(&sem_joystick);
        G8RTOS_WaitSemaphore(&sem_console);

        if(console.consoleState != CONSOLE_PLAYING){
            G8RTOS_SignalSemaphore(&sem_console);
            continue;
        }

        switch(console.selectedGame){

            case GAME_FLAPPY:

                G8RTOS_WaitSemaphore(&sem_state);

                if(game.state == FLAPPY_READY){
                    game.state = FLAPPY_PLAYING;
                }

                if(game.state == FLAPPY_LOST ||
                   game.state == FLAPPY_WIN){

                    Flappy_Init();

                    G8RTOS_WaitSemaphore(&sem_SPI);
                    ST7789_Fill(FLAPPY_SKY);
                    G8RTOS_SignalSemaphore(&sem_SPI);

                    game.state = FLAPPY_READY;
                }

                G8RTOS_SignalSemaphore(&sem_state);

                break;

            case GAME_WHG:

                G8RTOS_WaitSemaphore(&sem_whgstate);

                if(whggame.state == WHG_READY){
                    whggame.state = WHG_PLAYING;
                }

                if(whggame.state == WHG_WIN){

                    WHG_Init();

                    G8RTOS_WaitSemaphore(&sem_SPI);
                    WHG_DrawBackground();
                    G8RTOS_SignalSemaphore(&sem_SPI);

                    whggame.state = WHG_READY;
                }

                G8RTOS_SignalSemaphore(&sem_whgstate);

                break;

            case NONE:
                break;
        }

        G8RTOS_SignalSemaphore(&sem_console);
    }
}
void Flappy_JumpThread(void){
    while(1){

        G8RTOS_WaitSemaphore(&sem_PCA9555);
        sleep(20); // for debounce

        // Only detect if button 1 is pressed
        G8RTOS_WaitSemaphore(&sem_I2CA);
        uint16_t buttons = MultimodButtons_Get();
        G8RTOS_SignalSemaphore(&sem_I2CA);
        if((buttons & 0x0002) != 0){ // active low
            continue;
        }

        G8RTOS_WaitSemaphore(&sem_console);
        switch(console.consoleState){
            case CONSOLE_LOCKED:
                if(console.unlockedFace){
                    console.consoleState = CONSOLE_HOME;
                }
                break;
            
            case CONSOLE_HOME:
                if(console.selectedGame == GAME_FLAPPY){
                    G8RTOS_WaitSemaphore(&sem_state);
                    Flappy_Init();
                    game.state = FLAPPY_PLAYING;
                    G8RTOS_SignalSemaphore(&sem_state);
                    console.consoleState = CONSOLE_PLAYING;
                }
                else if(console.selectedGame == GAME_WHG){
                    G8RTOS_WaitSemaphore(&sem_whgstate);
                    WHG_Init();
                    whggame.state = WHG_PLAYING;
                    G8RTOS_SignalSemaphore(&sem_whgstate);
                    console.consoleState = CONSOLE_PLAYING;
                }
                break;
            
            case CONSOLE_PLAYING:
                if(console.selectedGame == GAME_FLAPPY){
                    G8RTOS_WaitSemaphore(&sem_state);
                    if(game.state == FLAPPY_PLAYING){
                        Flappy_DoBirdJump();
                    }
                    G8RTOS_SignalSemaphore(&sem_state);
                }
                break;

        }

        G8RTOS_SignalSemaphore(&sem_console);
    }
}
void NS_GameSelection(void){
    while(1){
        uint32_t selection = G8RTOS_ReadFIFO(2);
        if(selection > GAME_WHG){
            // Invalid game
        }
        else{
            G8RTOS_WaitSemaphore(&sem_console);
            if(console.selectedGame != (GameSelection)selection){
                console.selectedGame = (GameSelection)selection;
                if(console.consoleState != CONSOLE_LOCKED){
                    console.consoleState = CONSOLE_HOME;
                }
            }
            
            G8RTOS_SignalSemaphore(&sem_console);
        }
    }
}
void NS_UARTThread(void){
    while(1){
        while(UARTCharsAvail(UART4_BASE)){
            int32_t data = UARTCharGetNonBlocking(UART4_BASE);

            if(data >= 0 && data <= GAME_WHG){
                G8RTOS_WriteFIFO(2, (uint32_t)data);
            }
            else if(data == UART_UNLOCK_FACE){
                G8RTOS_WaitSemaphore(&sem_console);
                console.unlockedFace = true;
                G8RTOS_SignalSemaphore(&sem_console);
            }
        }

        sleep(10);
    }
}



// delete below later
/*
void NS_TestThread(void){
    while(1){
        G8RTOS_WriteFIFO(2, GAME_FLAPPY);
        sleep(15000);

        G8RTOS_WriteFIFO(2, GAME_WHG);
        sleep(15000);
    }
}
*/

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
