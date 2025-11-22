/*
Darsh Gandhi - dga86, Elvis Zhang - zzh182
9/10/25 Made
Header file for powerup functionality. It defines the Powerup structure and declares functions to initialize, update, deactivate, and check powerups.
*/

#ifndef POWERUP_H
#define POWERUP_H

#include <stdint.h>
#include <stdbool.h>

#include "paddle.h"
#include "ball.h"

typedef struct {
    uint8_t x;
    uint8_t y;
    uint8_t dx;
    bool visible;
    bool active;
} Powerup;

void powerup_init(Powerup *powerup, uint8_t x, uint8_t y, uint8_t dx, bool visible);
void powerup_update(Powerup *powerup, Paddle *paddle, Ball balls[], int *num_balls, int8_t *ball_update_rate);
bool powerup_visible(Powerup *powerup);
bool powerup_active(Powerup *powerup);
void powerup_deactivate(Powerup *powerup, Paddle *paddle);

#endif

