/*
Darsh Gandhi - dga86, Elvis Zhang - zzh182
9/10/25 Made
Holds the constants for the game including screen dimensions, update rates, ball speed, powerup settings, etc.
*/

#ifndef CONSTANTS_H
#define CONSTANTS_H

#define SCREEN_WIDTH 5
#define SCREEN_HEIGHT 7

#define GAME_UPDATE_RATE 5 // Ball moves 10 times per second
#define PACER_RATE 1000
#define MENU_PACER_RATE 999
#define INVALID_BALL_SPAWN 67 // magic number that can't be created with encoding so we know is false

#define MAX_BALLS 10
#define INITIAL_BALL_UPDATE_RATE 1
#define MAX_BALL_SPEED 4 // 10 is good
#define DIFFICULTY 4 // seconds between increasing ball speed so higher number means more difficult

#define POWERUP_DURATION_SECONDS 15
#define POWERUP_TIMER_TICKS (PACER_RATE * POWERUP_DURATION_SECONDS)

#define POWERUP_SPAWN_RATE 75

#define DEBOUNCE_INTERVAL 100

#define MAX_BITMAP_VALUE ((1 << SCREEN_HEIGHT) - 1)

#define MESSAGE_RATE 25

#define WIN_SCORE 5

#define PADDLE_WIDTH 2

#define SCORE_DELAY_TICKS (PACER_RATE * 3)

#endif