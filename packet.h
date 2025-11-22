/*
Darsh Gandhi - dga86, Elvis Zhang - zzh182
9/10/25 Made
Handles the encoding and decoding of ball position and velocity for IR communication.
Encodes position and velocity into a single character and decodes it back from the character.
*/

#ifndef PACKET_H
#define PACKET_H

#include <stdint.h>

void send_state(int16_t position, int8_t velocity);
void receive_state(int16_t *position, int8_t *velocity, int8_t *player_score, int8_t *lose);
void paring_send(void);
void score_send(void);
void paring_receive(uint8_t *player_id);
void lose_send(void);

#endif /* STATE_ENCODER_H */
