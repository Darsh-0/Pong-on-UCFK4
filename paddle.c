/*
Darsh Gandhi - dga86, Elvis Zhang - zzh182
9/10/25 Made
Handles paddle initialization and movement. Updates the paddle position based on direction.
*/

#include "paddle.h"
#include "ledmat.h"
#include "constants.h"

//Initiate paddle position
void paddle_init(Paddle *paddle)
{
    paddle -> position = 0;
    paddle -> width = PADDLE_WIDTH;
}

//Updates paddle position
void paddle_update(Paddle *paddle, direction dir)
{
    // direction
    if (dir == LEFT && paddle -> position + paddle -> width < SCREEN_HEIGHT) {
        paddle -> position++;   // move left
    } else if (dir == RIGHT && paddle -> position > 0) {
        paddle -> position--;   // move right
    }
}

