#ifndef AI_H
#define AI_H

#include "Develop/DieGildeAddOn/game/game_timestamp.h"

/* Where the turn loop stands. Save games hold the whole struct. SIZE 0x18 */
typedef struct {
	int next_entity;          /* +0x00: slot of the next turn */
	GAME_TIMESTAMP last_turn; /* +0x04 */
	float carry;              /* +0x14: part of a turn left over from the last step */
} AI_TURN_STATE;

extern AI_TURN_STATE ai_TurnState;

#endif
