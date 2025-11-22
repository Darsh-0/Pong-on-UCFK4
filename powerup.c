/*
Darsh Gandhi - dga86, Elvis Zhang - zzh182
9/10/25 Made
Handles the initialization, activation, update, and deactivation of powerups. 
Powerups can affect paddle size, ball count, and ball speed.
*/

#include <stdlib.h>
#include "powerup.h"
#include "ball.h"
#include "constants.h"

//Initiates power-up position
void powerup_init(Powerup *powerup, uint8_t x, uint8_t y, uint8_t dx, bool visible) {
    powerup -> x = x;
    powerup -> y = y;
    powerup -> dx = dx;
    powerup -> visible = visible;
    powerup -> active = false;
}

//Make power-up visible
bool powerup_visible(Powerup *powerup)
{
    return (powerup -> visible);
}

//Make power-up active
bool powerup_active(Powerup *powerup)
{
    return (powerup -> active);
}

//Deacticates power-up
void powerup_deactivate(Powerup *powerup, Paddle *paddle) {
    paddle -> width--;
    powerup -> active = false;
}

//Updates power-up
void powerup_update(Powerup *powerup, Paddle *paddle, Ball balls[], int *num_balls, int8_t *ball_update_rate)
{
    if (!powerup -> visible) {
        return;
    }

    int16_t new_x = powerup -> x + powerup -> dx;
    int16_t paddle_col = SCREEN_WIDTH - 1;

    if (new_x == paddle_col && powerup -> y >= paddle -> position && powerup -> y < paddle -> position + paddle -> width) {
        powerup->visible = false;
        

        int random_effect = rand() % 3;

        switch (random_effect) {
            case 0:
                if (paddle -> width < 5) {
                    paddle -> width++;
                    powerup -> active = true;
                }
                break;

            case 1:
                if (*num_balls < MAX_BALLS) {
                    add_ball(balls, num_balls, 0, rand() % 7, 1, (rand() % 2 == 0) ? 1 : -1, true);
                }
                break;

            case 2:
                if (*ball_update_rate > 1) {
                    *ball_update_rate -= 1;
                }
                break;
        }
    }

    if (new_x >= SCREEN_WIDTH) {
        powerup -> visible = false;
    }

    powerup -> x = new_x;
}