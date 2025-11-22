/*
Darsh Gandhi - dga86, Elvis Zhang - zzh182
9/10/25 Made
Header file for the ball functionality. It declares the Ball structure and functions for ball initialisation, update, addition, and display.
*/

#ifndef BALL_H
#define BALL_H

#include <stdint.h>
#include <stdbool.h>
#include <stdlib.h>
#include "paddle.h"
#include "packet.h"

typedef struct {
    int16_t x;
    int16_t y;
    int16_t vx;
    int16_t vy;
    bool visible;
} Ball;

void ball_init(Ball *ball, int16_t x, int16_t y, int16_t vx, int16_t vy, bool visible);
void add_ball(Ball* balls, int* count, int x, int y, int vx, int vy, bool visible);
void ball_update_all(Ball *balls, Paddle *paddle, int num_balls);
void reset_balls(Ball* balls, int count);

#endif
