/*
Darsh Gandhi - dga86, Elvis Zhang - zzh182
9/10/25 Made
Header file for display functionality. Declares functions to initialise the display and update it with the current game state (balls, paddle, powerups).
*/

#ifndef GAME_DISPLAY_H
#define GAME_DISPLAY_H

#include <stdint.h>
#include "ball.h"
#include "paddle.h"
#include "powerup.h"
#include "constants.h"

void game_display_init(void);
void game_display_update(Ball* ball, Paddle* paddle, int num_balls, Powerup* powerup);

#endif
