#include "flappy.h"
#include "threads.h"
#include <stdlib.h>

Flappy_Game game;

void Flappy_Init(void){
    // Initialize bird
    game.flappy_bird.x = BIRD_X_POS;
    game.flappy_bird.y = 20;
    game.flappy_bird.xsize = 9;
    game.flappy_bird.ysize = 9;
    game.flappy_bird.vy = 0;

    // Initialize pipes
    game.pipes[0].x = 240;
    game.pipes[1].x = 360;
    game.pipes[2].x = 480;
    game.pipes[0].gap_pos = 250;
    game.pipes[1].gap_pos = 200;
    game.pipes[2].gap_pos = 210;
    game.pipes[0].passed = false;
    game.pipes[1].passed = false;
    game.pipes[2].passed = false;

    // Initialize score and state
    game.state = FLAPPY_READY;
    game.score = 0;

}

void Flappy_CheckCollision(void){
    // Hit pipes
    for(int i = 0; i < PIPE_COUNT; i++){
        if((game.pipes[i].x <= BIRD_X_POS + game.flappy_bird.xsize/2) && 
            ((game.pipes[i].x + PIPE_WIDTH) >= BIRD_X_POS - game.flappy_bird.xsize/2) &&
            ((game.flappy_bird.y - (game.flappy_bird.ysize/2) <= game.pipes[i].gap_pos - PIPE_GAP) ||
            (game.flappy_bird.y + (game.flappy_bird.ysize/2) >= game.pipes[i].gap_pos)))
        {
            game.state = FLAPPY_LOST;
        }
    }

    // Hit floor / ceiling
    if((game.flappy_bird.y - game.flappy_bird.ysize/2 <= 0) || (game.flappy_bird.y + game.flappy_bird.ysize/2 >= SCREEN_H)){
        game.state = FLAPPY_LOST;
    }
    
}

void Flappy_CheckWin(void){
    if(game.score >= 15){
        game.state = FLAPPY_WIN;
    }
}

void Flappy_MovePipes(void){
    for(int i = 0; i < PIPE_COUNT; i++){
        game.pipes[i].x += PIPE_VELOCITY;
        if(game.pipes[i].x + PIPE_WIDTH < 0){
            game.pipes[i].passed = false;
            
            // Put pipe at rightmost pipe + spacing
            int rightmost = 0;
            for(int k = 0; k < PIPE_COUNT; k++){
                if(game.pipes[k].x > game.pipes[rightmost].x){
                    rightmost = k;
                }
            }
            game.pipes[i].x = game.pipes[rightmost].x + PIPE_SPACING;
            game.pipes[i].gap_pos = PIPE_GAP + 20 + rand() % (SCREEN_H - PIPE_GAP - 40);
        }
    }
}

void Flappy_DoBirdJump(void){
    game.flappy_bird.vy = BIRD_JUMP_VELOCITY;
}

void Flappy_HandleBirdGravity(void){
    game.flappy_bird.vy += BIRD_ACCELERATION; // EDITED
    game.flappy_bird.y += game.flappy_bird.vy;
}

void Flappy_CheckPipes(void){
    for(int i = 0; i < PIPE_COUNT; i++){
        if(game.pipes[i].x + PIPE_WIDTH < BIRD_X_POS - (game.flappy_bird.xsize / 2)){
            if(game.pipes[i].passed == false){
                game.score++;
            }
            game.pipes[i].passed = true;
        }
    }
}