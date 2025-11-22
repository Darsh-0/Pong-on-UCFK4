/*
Darsh Gandhi - dga86, Elvis Zhang - zzh182
9/10/25 Made
Header file to handle paddle initialization and movement. Updates the paddle position based on direction.
*/

#ifndef PADDLE_H
#define PADDLE_H

#include <stdint.h>

typedef enum {
    LEFT,
    RIGHT
} direction;

typedef struct {
    int position;
    int width;
} Paddle;

void paddle_init(Paddle *paddle);
void paddle_update(Paddle *paddle, direction dir);
void paddle_display(Paddle *paddle);

#endif
