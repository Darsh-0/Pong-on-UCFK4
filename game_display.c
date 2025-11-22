/*
Darsh Gandhi - dga86, Elvis Zhang - zzh182
9/10/25 Made
Handles the initialisation and updating of the display. It controls the LED matrix display by updating the column with the current state of balls, powerup, and paddle.
*/

#include "game_display.h"
#include "ledmat.h"

static uint8_t current_column = 0;

//Initiate display module
void game_display_init(void)
{
    ledmat_init();
    current_column = 0;
}

//Update display of balls, powerups, and paddle
void game_display_update(Ball* balls, Paddle* paddle, int num_balls, Powerup* powerup)
{
    uint8_t bitmap = 0;


    //Ball
    for (int i = 0; i < num_balls; i++) {
        if (balls[i].visible && balls[i].x == current_column) {
            bitmap |= (1 << balls[i].y);
        }
    }


    // powerup
    if (powerup -> visible && powerup -> x == current_column) {
        bitmap |= (1 << powerup -> y);
    }


    // paddle
    if (current_column == 4) {
        for (uint8_t i = 0; i < paddle -> width; i++) {
            bitmap |= (1 << (paddle -> position + i));
            if (bitmap > MAX_BITMAP_VALUE) {
                bitmap >>= 1;
                paddle -> position--;
            }
    }

    }

    ledmat_display_column(bitmap, current_column);

    current_column = (current_column + 1) % SCREEN_WIDTH;
}
