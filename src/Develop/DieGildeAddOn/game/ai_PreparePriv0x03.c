/* clang-format off */
#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */
unsigned short gm_RandomMod(int n);
ENTITY_SLOT* gm_LookupEntityRecordById(int id);

/* ADDRESS: GOLD 0x004a9280 */
/* ADDRESS: GOLDTL 0x004a93a0 */
/* ADDRESS: GOLDDETL 0x004976e0 */
/* ADDRESS: GOLDDE 0x004a9280 */
int ai_PreparePriv0x03(int unused1, char* actor, int unused2, int unused3, char* out)
{
	int d[32];
	int ids[32];
	int remaining;
	int i;
	int count;
	int thr;
	ENTITY_SLOT* candidate;

	thr = gm_RandomMod(8) + 5;
	if (actor[0x166] == 0xd) {
		return 0;
	}
	count = gm_CollectFrequentCrimeTargets(ids, d, *(unsigned short*) actor);
	if (count <= 0) {
		return 0;
	}
	i = 0;
	remaining = count;
	do {
		if (d[i] >= thr) {
			candidate = gm_LookupEntityRecordById(ids[i]);
			if (candidate && candidate->entity_state.c != 0xf && candidate->health.c && candidate->f_166.c != 0xd &&
				candidate->f_166.c != 0x1b && candidate->f_166.c != 0xf && candidate->f_166.c != 0x15) {
				out[0] = 7;
				*(int*) (out + 4) = candidate->entity_id.s32;
				return 1;
			}
		}
		remaining--;
		i = (i + 1) % count;
	} while (remaining);
	return 0;
}
