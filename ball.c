/*
Darsh Gandhi - dga86, Elvis Zhang - zzh182
9/10/25 Made
Handles ball initialisation, updating, and collision logic (with walls and paddle). 
*/

#include "ball.h"
#include <avr/io.h>
#include "constants.h"

//Initiates ball position
void ball_init(Ball *ball, int16_t x, int16_t y, int16_t vx, int16_t vy, bool visible)
{
    ball -> x = x;
    ball -> y = y;
    ball -> vx = vx;
    ball -> vy = vy;
    ball -> visible = visible;
}

//Add a ball to the screen depending on count of current balls and new ball parameters
void add_ball(Ball* balls, int* count, int x, int y, int vx, int vy, bool visible)
{
    // First, try to reuse an inactive (invisible) ball
    for (int i = 0; i < *count; i++) {
        if (!balls[i].visible) {
            ball_init(&balls[i], x, y, vx, vy, visible);
            return;
        }
    }

    // No inactive ball found — add a new one if there's space
    if (*count < MAX_BALLS) {
        ball_init(&balls[*count], x, y, vx, vy, visible);
        (*count)++;
    }
}

//Make all balls invisible
void reset_balls(Ball* balls, int count)
{
    for (int i = 0; i < count; i++) {
        if (balls[i].visible) {
            balls[i].visible = false;
        }
    }
}

//Updates active balls
void ball_update_all(Ball *balls, Paddle *paddle, int num_balls)
{
    
    for (int i = 0; i < num_balls; i++) {
        Ball* ball = &balls[i];
        DDRC |= (1 << 2);
        if (!ball -> visible) {
            continue;
        }

        // Predict new position
        int16_t new_x = ball -> x +  ball -> vx;
        int16_t new_y = ball -> y +  ball -> vy;

        int16_t paddle_col = SCREEN_WIDTH - 1;

        // Wall collisions (Right - losing wall)
        if (new_x >= SCREEN_WIDTH) {
            ball -> visible = false;
            score_send(); //Send that the other player won the round
            reset_balls(balls, num_balls);
            return;
        }

        // Wall collisions (top/bottom - side walls)
        if (new_y < 0 || new_y >= SCREEN_HEIGHT) {
            ball -> vy = -ball -> vy;
            new_y = ball -> y + ball -> vy;
        }

        bool near_paddle_column = (ball -> x == paddle_col - 1); // approaching from the left
        bool corner_y_top = (ball -> y == paddle -> position - 1); // above paddle
        bool corner_y_bottom = (ball -> y == paddle -> position + paddle -> width); // below paddle

        bool hitting_top_corner = near_paddle_column && corner_y_top && ball -> vx == 1 && ball -> vy == 1;
        bool hitting_bottom_corner = near_paddle_column && corner_y_bottom && ball -> vx == 1 && ball -> vy == -1;

        if (hitting_top_corner || hitting_bottom_corner) {
            // Diagonal into paddle corner flip both vx and vy
            ball -> vx = -ball -> vx;
            ball -> vy = -ball -> vy;
            new_x = ball -> x + ball -> vx;
            new_y = ball -> y + ball -> vy;
        }
        else if (new_x == paddle_col && new_y >= paddle -> position && new_y < paddle -> position + paddle -> width) {
            // Straight-on hit (horizontal) flip vx only
            ball -> vx = -ball -> vx;
            new_x = ball -> x + ball -> vx;
            new_y = ball -> y + ball -> vy;
        }

        if (new_x < 0) {
            send_state(new_y, -ball -> vy);
            ball -> visible = false;
            return;
        }

        // Apply movement
        ball -> x = new_x;
        ball -> y = new_y;
        }
    
}





