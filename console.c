#include "./console.h"
#include "threads.h"
#include "./MultimodDrivers/GFX_Library.h"
#include <stdlib.h>

Console console = {
    .selectedGame = NONE,
    .consoleState = CONSOLE_LOCKED,
    .unlockedFace = false
};

void Console_DrawLockScreen(bool unlocked){
    // clear
    ST7789_Fill(ST7789_WHITE);

    // align text
    display_setTextColor(ST7789_BLACK);
    display_setTextSize(1);
    display_setCursor(33, 30);
    display_printString((uint8_t*)"Align face to camera to unlock");

    // face id
    display_setTextSize(3);
    display_setCursor(57, 105);
    display_printString((uint8_t*)"Face ID");

    // unlocked/locked
    if(unlocked == true){
        display_setCursor(48, 135);
        display_setTextColor(ST7789_GREEN);
        display_printString((uint8_t*)"Unlocked");
    }
    else{
        display_setCursor(65, 135);
        display_setTextColor(ST7789_RED);
        display_printString((uint8_t*)"Locked");
    }

    // continue
    display_setTextColor(ST7789_BLACK);
    display_setTextSize(2);
    display_setCursor(48, 280);
    display_printString((uint8_t*)"[A] Continue");
}

void Console_DrawImage(uint16_t x, uint16_t y, uint16_t *img, uint16_t w, uint16_t h){
    for(int i = 0; i < h; i++){
        for(int k = 0; k < w; k++){
            ST7789_DrawPixel(x + k, y + h - i - 1, img[i * w + k]);
        }
    }
}

void Console_DrawHomeScreen(GameSelection selected){
    // clear
    ST7789_Fill(ST7789_BLACK);
    display_setTextColor(ST7789_WHITE);

    switch(selected){
        case GAME_FLAPPY:
            // logo
            ST7789_DrawRectangle(25, 25, 190, 175, ST7789_BLUE);

            // text
            display_setTextSize(2);
            display_setCursor(0, 215);
            display_printString((uint8_t*)"Flappy Bird Detected");

            break;

        case GAME_WHG:
            // logo
            ST7789_DrawRectangle(25, 25, 190, 175, ST7789_BLUE);

            // text
            display_setTextSize(1);
            display_setCursor(12, 215);
            display_printString((uint8_t*)"World's Hardest Game Detected");

            break;

        default:
            display_setTextSize(2);
            display_setCursor(24, 140);
            display_printString((uint8_t*)"No Game Detected");
            break;
    }

    if(selected != NONE){
        display_setTextSize(3);
        display_setCursor(48, 280);
        display_printString((uint8_t*)"[A] Play");
    }
}






