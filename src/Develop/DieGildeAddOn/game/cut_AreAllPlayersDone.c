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

/* ADDRESS: GOLDDETL 0x004d1940 */
/* ADDRESS: GOLDDE 0x004e3750 */
int cut_AreAllPlayersDone(unsigned char* cutscene)
{
	int i;
	int r;

	r = 1;
	for (i = 0; i < cutscene[0x30]; i++) {
		if (((Player35c*) cut_ParticipantSlots)[i].used != 0 && ((Player35c*) cut_ParticipantSlots)[i].x8 == 0 &&
			((Player35c*) cut_ParticipantSlots)[i].x10 != -1) {
			r = 0;
			break;
		}
	}
	return r;
}
