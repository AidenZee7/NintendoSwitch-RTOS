#include "./console.h"
#include "threads.h"
#include "./MultimodDrivers/GFX_Library.h"
#include "./GameImages/flappy_image.h"
#include "./GameImages/whg_image.h"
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

void Console_DrawImage(uint16_t x, uint16_t y, const uint16_t *img, uint16_t w, uint16_t h){
    for(int i = 0; i < h; i++){
        for(int k = 0; k < w; k++){
            ST7789_DrawPixel(x + w - k - 1, y + i, img[i * w + k]);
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
            Console_DrawImage(32, 25, flappy_image, FLAPPY_IMG_W, FLAPPY_IMG_H);

            // text
            display_setTextSize(2);
            display_setCursor(0, 215);
            display_printString((uint8_t*)"Flappy Bird Detected");

            break;

        case GAME_WHG:
            // logo
            Console_DrawImage(32, 25, whg_image, WHG_IMG_W, WHG_IMG_H);

            // text
            display_setTextSize(1);
            display_setCursor (40, 215);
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
        display_setCursor(48, 260);
        display_printString((uint8_t*)"[A] Play");
    }
}






