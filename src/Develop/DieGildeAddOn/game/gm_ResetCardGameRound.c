/* SIZE 0x34 */
typedef struct {
	int ids[5];
	int f14;
	int f18;
	int f1c;
	int f20;
	int f24;
	int pad[3];
} CARD_SEAT_STATE;

/* SIZE 0xc0 */
typedef struct {
	int f0;
	int f4;
	int f8;
	CARD_SEAT_STATE recs[3];
	char tail[0x18];
} State;

/* SIZE 0x10 */
typedef struct {
	int a;
	int b;
	int c;
	int d;
} Slot10;

/* clang-format off */
#include "Develop/client_types.h"
/* clang-format on */
extern Card_1007ce0 gm_CardGameSlots[24];

int gm_RandomMod(int id);

/* ADDRESS: GOLDDETL 0x004958a0 */
/* ADDRESS: GOLDDE 0x004a7430 */
int gm_ResetCardGameRound(State* game_state)
{
	int i;
	int j;

	if (game_state == 0) {
		return 0;
	}
	*((unsigned char*) game_state + 0xb4) = 0x18;
	*((unsigned char*) game_state + 0xb5) = 0;
	*(int*) ((char*) game_state + 0xa0) = 0;
	game_state->f0 = 0;
	*(int*) ((char*) game_state + 0xb0) = (unsigned short) gm_RandomMod(3);
	*(int*) ((char*) game_state + 0xbc) = 0;
	for (i = 0; i < 24; i++) {
		((Slot10*) gm_CardGameSlots)[i].c = 3;
		((Slot10*) gm_CardGameSlots)[i].d = 0;
	}
	for (i = 0; i < 3; i++) {
		for (j = 0; j < 5; j++) {
			game_state->recs[i].ids[j] = -1;
		}
		game_state->recs[i].f14 = 0;
		game_state->recs[i].f24 = 0;
		game_state->recs[i].f1c = -1;
		game_state->recs[i].f18 = (unsigned short) gm_RandomMod(5) == 1;
		game_state->recs[i].f24 = 0;
		game_state->recs[i].f20 = -1;
	}
	return 1;
}
