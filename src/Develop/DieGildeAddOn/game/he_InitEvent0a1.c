#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/DieGildeAddOn/game/he_action_record.h"
#include "Develop/client_types.h"
extern pos14_7f4c00 gm_GameTime;

ENTITY_SLOT* gm_LookupEntityRecordById(int);
void he_FreeAction(char*);
void gm_GenerateShuffledIndices(int, int*);

/* ADDRESS: GOLDDETL 0x00562b80 */
/* ADDRESS: GOLDDE 0x00574550 */
void he_InitEvent0a1(char* u)
{
	short kinds[4];
	int pick[4];
	ENTITY_SLOT* h;
	int i;

	kinds[0] = 7;
	kinds[1] = 0x16;
	kinds[2] = 0xf;
	kinds[3] = 0xa;
	for (i = 0; i < 4; i++) {
		h = gm_LookupEntityRecordById(*(int*) (u + 0x8c + i * 4));
		if (h != 0 && h->home_building.p != 0 && *(int*) (h->home_building.p + 1) == ((HE_ACTION_RECORD*) u)->f_10) {
			*(pos14_7f4c00*) (u + 0x44) = gm_GameTime;
			*(pos14_7f4c00*) (u + 0x52) = gm_GameTime;
			gm_GenerateShuffledIndices(4, pick);
			*(short*) (u + 0xce) = 0;
			*(short*) (u + 0xc0) = kinds[pick[0]];
			*(short*) (u + 0xc2) = kinds[pick[1]];
			((HE_ACTION_RECORD*) u)->f_c4.s16 = kinds[pick[2]];
			*(short*) (u + 0xc6) = kinds[pick[3]];
			((HE_ACTION_RECORD*) u)->f_cc.s16 = 0;
			*(short*) (u + 0xca) = 0;
			((HE_ACTION_RECORD*) u)->f_c8.s16 = 0;
			((HE_ACTION_RECORD*) u)->f_ac.s32 = 0;
			((HE_ACTION_RECORD*) u)->f_b0 = 0xf0;
			((HE_ACTION_RECORD*) u)->f_b4.s32 = 0xf0;
			((HE_ACTION_RECORD*) u)->f_bc = 0;
			((HE_ACTION_RECORD*) u)->f_d0.s32 = -1;
			((HE_ACTION_RECORD*) u)->action_state = 0;
			return;
		}
	}
	he_FreeAction(u);
}
