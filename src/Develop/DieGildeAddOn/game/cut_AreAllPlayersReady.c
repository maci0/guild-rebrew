typedef struct {
	int used;
	int x4;
	int x8;
	int xc;
	int x10;
	char tail[0x348];
} Player35c;
/* SIZE 0x35c */

/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */

void* gm_LookupEntityRecordById(int);

int cut_AreAllPlayersReady(unsigned char* a1)
{
	int i;
	int r;

	r = 1;
	for (i = 0; i < a1[0x30]; i++) {
		if (((Player35c*) cut_ParticipantSlots)[i].used != 0 && ((Player35c*) cut_ParticipantSlots)[i].x10 != -1 &&
			gm_LookupEntityRecordById(((Player35c*) cut_ParticipantSlots)[i].x10) != 0 &&
			((Player35c*) cut_ParticipantSlots)[i].x4 == 0) {
			r = 0;
			break;
		}
	}
	return r;
}
