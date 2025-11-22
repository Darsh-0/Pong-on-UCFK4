/*
Darsh Gandhi - dga86, Elvis Zhang - zzh182
9/10/25 Made
Handles IR communication for sending and receiving the ball's position and velocity.
Encodes and decodes the ball's position and velocity for transmission between FunKits.
*/

#include <stdint.h>
#include "ir_uart.h"
#include <avr/io.h>


/* Encode the ball's position (0–6) and vertical velocity (-1 or +1)
   into a single character for IR transmission. */
void send_state(int16_t position, int8_t velocity)
{


    // Convert velocity (-1 → 0, +1 → 1)
    int8_t encoded_velocity = (velocity == -1) ? 0 : 1;

    // Encode 3 bits for position and 1 bit for velocity
    int8_t code = (encoded_velocity << 3) | (position & 0x07);

    // Map to printable ASCII (A–O, skipping H)
    ir_uart_putc('A' + code);
}


/*  Decode incoming character from the opposite FunKit.
    Because the devices face each other, the position and velocity
    must be flipped (mirrored) relative to the sender. 
    Additionally handles receiving paring signal and losing signal*/
void receive_state(int16_t *position, int8_t *velocity, int8_t *player_score, int8_t *lose)
{

    if (ir_uart_read_ready_p()) {
        char packet = ir_uart_getc();
        if (packet == '+') {
            (*player_score)++;
        } else if (packet == '-') {
            (*lose) = 1;
        } else {
            int8_t code = packet - 'A';

            // Decode normally first
            int16_t pos = code & 0x07;
            int8_t vel = ((code >> 3) & 0x01) ? +1 : -1;

            *position = pos;
            *velocity = vel;
        }
    }
}

//Menu sending initial paring
void paring_send(void)
{
    ir_uart_putc('{');
}

//Menu receive paring
void paring_receive(uint8_t *player_id)
{
    if (ir_uart_read_ready_p()) {

        char packet = ir_uart_getc();

        if (packet == '{') {
            //Send responding call
            ir_uart_putc('}');
            *player_id = 2;
        } else if (packet == '}') {
            *player_id = 1;
        }

    }
}

//Score sending
void score_send(void)
{
    ir_uart_putc('+');
}

//Menu sending initial paring
void lose_send(void)
{
    ir_uart_putc('-');
}