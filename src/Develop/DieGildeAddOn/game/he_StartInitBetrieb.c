/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/game/building_prototype.h"
#include "Develop/client_types.h"
#include "Develop/DieGildeAddOn/game/he_action_record.h"
/* clang-format on */
extern pos14_7f4c00 gm_GameTime;

void he_FreeAction(char*);
unsigned char* gm_SearchTable67(int);
int cm_RequestAssignWorker(int player, char assignment_flag, int role_id, int worker_kind);
unsigned short gm_RandomMod(int);
int gm_GetRangeStatId(int, int);
int cm_RequestAllocSpieler(int, int, int, short, int, int, int, int);

/* ADDRESS: GOLDDETL 0x00553e60 */
/* ADDRESS: GOLDDE 0x00565850 */
void he_StartInitBetrieb(char* o)
{
	int x;
	unsigned char* t;
	unsigned char* r;
	int i;
	int k;

	k = 0;
	r = gm_SearchTable67(((HE_ACTION_RECORD*) o)->f_b4.s32);
	if (r == 0) {
		he_FreeAction(o);
		return;
	}
	t = (unsigned char*) &((BUILDING_PROTOTYPE*) lpGebaeudePROT)[*r];
	if (*t != 2) {
		for (i = 5; i >= 0; i--) {
			if (t[0x223 + i] != 0) {
				k = t[0x223 + i];
				break;
			}
		}
		((HE_ACTION_RECORD*) o)->f_ac.s32 = cm_RequestAssignWorker(r, 1, t[0x230], k);
	}
	else {
		x = gm_GetRangeStatId(gm_RandomMod(12) + 1, 1);
		((HE_ACTION_RECORD*) o)->f_ac.s32 = cm_RequestAllocSpieler(2, -1, -1, gm_RandomMod(5) + 0x16, -1, x, 0, 2);
	}
	*(pos14_7f4c00*) (o + 0x52) = gm_GameTime;
}
