/* clang-format off */
#include "entity_record.h"


#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */

unsigned short gm_RandomMod(int n);
int ai_SelectRankedCandidates(char* e, int a, int* b, int c, float r, int* out);
int gm_SumQueryEntryValues(int a, char b);
/* clang-format off */
#include "Develop/DieGildeAddOn/game/spiel.h"
/* clang-format on */

/* ADDRESS: GOLDDETL 0x0047ca90 */
/* ADDRESS: GOLDDE 0x0048e620 */
int ai_PrepareSecretRoomAction0(char* actor, char* action_out, char* target_out)
{
	int mask;
	int idx;
	ENTITY_RECORD* t;
	int have;
	int need;

	if (*(int*) (actor + 0x194) < 16) {
		return 0;
	}
	mask = 0xf00500;
	if (ai_SelectRankedCandidates(actor, 1, &mask, 0, gm_RandomMod(0x20) + 25.0f, &idx) == 0) {
		return 0;
	}
	t = ((ENTITY_RECORD*) &((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[(unsigned short) idx]);
	have = (gm_SumQueryEntryValues(*(int*) (actor + 0x178), (*(char*) &gm_ActiveTownIndex)) * 0.25f);
	need = gm_CalcPersonWealth(*(unsigned short*) actor);
	need = ((gm_CalcPersonWealth(t->entity_index) + need) * 0.02f);
	if (have < need) {
		return 0;
	}
	*(int*) (target_out + 8) = need;
	*(int*) (action_out + 8) = 0;
	*(int*) (target_out + 0xc) = t->entity_id;
	*(int*) (target_out + 0x10) = 0;
	*(int*) (action_out + 0x10) = 0;
	return 1;
}
