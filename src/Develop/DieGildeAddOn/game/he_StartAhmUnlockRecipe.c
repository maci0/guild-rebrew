#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/DieGildeAddOn/game/he_action_record.h"
#include "Develop/DieGildeAddOn/game/spiel.h"
#include "Develop/Units/d3/d3_object.h"
#include "Develop/client_types.h"
extern pos14_7f4c00 gm_GameTime;

ENTITY_SLOT* gm_LookupEntityRecordById(int);
int ahm_CalcUnlockDuration(char*, int*);
void gm_AddTime(pos14_7f4c00*, int, int, int);
int gm_QueryEntities(int, int, int, int, int);
#include "Develop/DieGildeAddOn/game/he_action.h"
void he_FreeAction(char*);

/* ADDRESS: GOLDDETL 0x0055b8e0 */
/* ADDRESS: GOLDDE 0x0056d2d0 */
void he_StartAhmUnlockRecipe(char* u)
{
	ENTITY_SLOT* h;
	int* p;
	int r;

	h = gm_LookupEntityRecordById(((HE_ACTION_RECORD*) u)->f_ac.s32);
	if (h != 0) {
		p = ahm_PickRandomUnknownRecipe((int) h);
		if (p != 0) {
			((HE_ACTION_RECORD*) u)->f_b0 = *p;
			r = ahm_CalcUnlockDuration((char*) h, p);
			((HE_ACTION_RECORD*) u)->f_b4.s32 = r;
			((HE_ACTION_RECORD*) u)->f_b8 = r;
			*(pos14_7f4c00*) (u + 0xbc) = gm_GameTime;
			*(pos14_7f4c00*) (u + 0x52) = gm_GameTime;
			gm_AddTime((pos14_7f4c00*) (u + 0x52), 0, 5, 0);
			((HE_ACTION_RECORD*) u)->action_state = 0;
			((void (*)(char*, int, int, char*)) he_AssignActionSlot)(
				h->home_building.p,
				gm_QueryEntities(*(int*) (h->home_building.p + 0x5d), 2, 6, 0, 0x24b),
				h->entity_index.u16,
				u
			);
			d3snd_PlayWorkerOrderVoice();
			return;
		}
	}
	he_FreeAction(u);
}
