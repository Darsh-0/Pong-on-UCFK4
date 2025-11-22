/*
Darsh Gandhi - dga86, Elvis Zhang - zzh182
9/10/25 Made
Holds the game loop
*/
#include <avr/io.h>

#include <stdio.h>

#include "system.h"
#include "tinygl.h"
#include "../fonts/font3x5_1.h"
#include "display.h"

#include "navswitch.h"
#include "ledmat.h"
#include "paddle.h"
#include "powerup.h"

#include "pacer.h"
#include "game_display.h"
#include <time.h>
#include "ir_uart.h"
#include "ball.h"
#include "packet.h"


#include "constants.h"

//Define game states
typedef enum {
    GAME_STATE_MENU,
    GAME_STATE_PLAY,
    GAME_STATE_FIN
} game_state_t;

//Define functions
void game_menu(uint8_t *player_id);
void game_logic(uint8_t *player_id);
void game_fin(bool win);


//Main game loop, initialises variables and calls functions based on game states
int main(void)
{
    system_init();
    DDRC |= (1 << 2);
    DDRD &= ~(1 << 7);
    ledmat_init();
    navswitch_init();
    pacer_init(PACER_RATE);
    srand(TCNT1); // for true random stuff
    ir_uart_init();

    uint8_t player_id = 0;

    game_state_t state = GAME_STATE_MENU;

    while (1)
    {
        switch (state)
        {
            case GAME_STATE_MENU:
                game_menu(&player_id);
                state = GAME_STATE_PLAY; // move to game after menu
                break;

            case GAME_STATE_PLAY:
                game_display_init();
                game_logic(&player_id);
                state = GAME_STATE_FIN;
                break;
            
            case GAME_STATE_FIN:
                //Finished
                PORTC |= (1 << 2);
                break;

            default:
                // fallback (optional)
                state = GAME_STATE_MENU;
                break;
        }
    }
}


//Initial state of the game, displays the game name and handles paring
void game_menu(uint8_t *player_id)
{
    tinygl_init(MENU_PACER_RATE);
    tinygl_font_set(&font3x5_1);
    tinygl_text_speed_set(MESSAGE_RATE);
    tinygl_text_mode_set(TINYGL_TEXT_MODE_SCROLL);
    tinygl_text_dir_set(TINYGL_TEXT_DIR_ROTATE);

    // Initial message
    tinygl_text("PONG2P PRESS START ");

    
    bool paired = false;


    while (!paired)
    {
        pacer_wait();
        tinygl_update();
        navswitch_update();

        // Send pairing signal once on press
        if (navswitch_push_event_p(NAVSWITCH_PUSH)) {
            PORTC |= (1 << 2);
            paring_send();
        }

        // Listen for response
        paring_receive(player_id);
        if (*player_id != 0) {
            paired = true;
            PORTC &= ~(1 << 2);  // Turn off LED
        }
    }

    // Show role ("1" or "2") before starting game
    tinygl_clear();
    tinygl_text_mode_set(TINYGL_TEXT_MODE_STEP);  // Show static character
    tinygl_update();
    if (*player_id == 1) {
        tinygl_text("1");
    } else if (*player_id == 2) {
        tinygl_text("2");
    }

    // Display the number for a short duration
    for (int i = 0; i < PACER_RATE * 2; i++) {  // Show for ~2 seconds
        pacer_wait();
        tinygl_update();
    }

    tinygl_clear();
}


//Logic of the game, handles input, scoring, and check for winning conditions
void game_logic(uint8_t *player_id)
{
    Ball balls[MAX_BALLS];
    int num_balls = 0;

    if (*player_id == 1) {
        add_ball(balls, &num_balls, 0, 1, 1, 1, true);
    }

    Paddle paddle;
    paddle_init(&paddle);

    Powerup powerup;
    powerup_init(&powerup, 0, 0, 0, false);

    uint16_t tick_counter = 0;
    uint16_t ball_tick_counter = 0;
    uint16_t difficulty_timer = 0;

    int8_t ball_update_rate = INITIAL_BALL_UPDATE_RATE;

    int left_move_counter = 0;
    int right_move_counter = 0;

    int16_t newbally = 67;
    int8_t newballvy = 67;

    int8_t player_score = 0;
    int8_t lose = 0;

    int8_t previous_score = player_score;

    uint16_t powerup_timer_ticks = 0;
    bool powerup_timer_running = false;
    bool last_powerup_active = false;
    bool ball_spawn_delay_active = false;
    int ball_spawn_delay_counter;
    bool showing_score = false;

    while (1)
    {
        pacer_wait ();
        tick_counter++;
        ball_tick_counter++;
        difficulty_timer++;

        if (player_score >= WIN_SCORE) {
            //Winning
            lose_send();
            game_fin(true);
            
            return;
        } else if (lose == 1) {
            //Losing
            game_fin(false);
            return;
        }

        //If navswitch changed, call update paddle position
        navswitch_update();

        if (navswitch_down_p(NAVSWITCH_SOUTH)) {
            if (left_move_counter >= DEBOUNCE_INTERVAL) {
                paddle_update(&paddle, LEFT);
                left_move_counter = 0;
            } else {
                left_move_counter++;
            }
        } else if (navswitch_down_p(NAVSWITCH_NORTH)) {

            if (right_move_counter >= DEBOUNCE_INTERVAL) {
                paddle_update(&paddle, RIGHT);
                right_move_counter = 0;
            } else {
                right_move_counter++;
            }
        }

        if (difficulty_timer >= PACER_RATE * DIFFICULTY) {
            if (ball_update_rate < MAX_BALL_SPEED) {
                ball_update_rate += 1;
            }
            difficulty_timer = 0;
        }

        if (tick_counter >= (PACER_RATE / GAME_UPDATE_RATE)) {
            tick_counter = 0;
            if (rand() % POWERUP_SPAWN_RATE == 1 && !powerup_visible(&powerup) && !powerup_active(&powerup)) {
                powerup_init(&powerup, 0, rand() % 6, 1, true);
            }
        }

        if (ball_tick_counter >= (uint16_t)(PACER_RATE / ball_update_rate)) {


            ball_update_all(balls, &paddle, num_balls);
            powerup_update(&powerup, &paddle, balls, &num_balls, &ball_update_rate);
            ball_tick_counter = 0;
        }

        bool current_powerup_active = powerup_active(&powerup);

        if (current_powerup_active && !last_powerup_active) {
            // Powerup just became active, start timer
            powerup_timer_ticks = POWERUP_TIMER_TICKS;
            powerup_timer_running = true;
        }

        // Countdown powerup timer if running
        if (powerup_timer_running && powerup_timer_ticks > 0) {
            powerup_timer_ticks--;
            if (powerup_timer_ticks == 0) {
                powerup_timer_running = false;
                powerup_deactivate(&powerup, &paddle);
            }
        }

        last_powerup_active = current_powerup_active;

        //Receiving new balls
        previous_score = player_score;

        receive_state(&newbally, &newballvy, &player_score, &lose);

        // Check if score increased
        if (player_score != previous_score) {
            if (player_score >= WIN_SCORE) {
                lose_send();         // Tell opponent they lost
                game_fin(true);         // Show win screen
                return;
            }

        // Only reset balls if game isn't over
            reset_balls(balls, num_balls);
            ball_spawn_delay_active = true;  // Start delay before spawning next ball
            ball_spawn_delay_counter = 0;
        }

        if (ball_spawn_delay_active) {
            if (!showing_score) {
                showing_score = true;

                // Convert score to string and display with TinyGL
                tinygl_clear();
                tinygl_init(MENU_PACER_RATE);
                tinygl_font_set(&font3x5_1);
                tinygl_text_speed_set(10);
                tinygl_text_mode_set(TINYGL_TEXT_MODE_STEP);
                tinygl_text_dir_set(TINYGL_TEXT_DIR_ROTATE);

                char score_str[5];
                snprintf(score_str, sizeof(score_str), "%d", player_score);
                tinygl_text(score_str);
    }

        // Continue to show score during delay
        tinygl_update();
        ball_spawn_delay_counter++;

        if (ball_spawn_delay_counter >= SCORE_DELAY_TICKS) {
            ball_spawn_delay_active = false;
            showing_score = false;

            // Reinitialize display for game
            game_display_init();
            add_ball(balls, &num_balls, 3, rand() % 7, -1, (rand() % 2 == 0) ? 1 : -1, true);
        }

        continue; // Skip rest of loop while showing score

    }

        if (newbally != INVALID_BALL_SPAWN || newballvy != INVALID_BALL_SPAWN)
        {
            add_ball(balls, &num_balls, 0, 6 - newbally, 1, newballvy, true);
            newbally = INVALID_BALL_SPAWN;
            newballvy = INVALID_BALL_SPAWN;
        }

        game_display_update(balls, &paddle, num_balls, &powerup);

    }
}

//Handles displaying messages for winner / loser
void game_fin(bool win)
{
    tinygl_clear();

    tinygl_init(MENU_PACER_RATE);
    tinygl_font_set(&font3x5_1);
    tinygl_text_speed_set(MESSAGE_RATE);
    tinygl_text_mode_set(TINYGL_TEXT_MODE_SCROLL);
    tinygl_text_dir_set(TINYGL_TEXT_DIR_ROTATE);
    if (win == true) {
        PORTC |= (1 << 2);
        tinygl_text("WINNER! WINNER! WINNER!     ");
    } else if (win == false) {
        tinygl_text("YOU LOST! YOU LOST! YOU LOST!     ");
    }

    while (1) {
        pacer_wait();
        tinygl_update();
    }

}
