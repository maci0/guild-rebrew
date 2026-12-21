/* clang-format off */
#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */
unsigned short gm_RandomMod(int n);
ENTITY_SLOT* gm_LookupEntityRecordById(int id);

/* ADDRESS: GOLD 0x004a9080 */
/* ADDRESS: GOLDTL 0x004a91a0 */
/* ADDRESS: GOLDDETL 0x004974e0 */
/* ADDRESS: GOLDDE 0x004a9080 */
int ai_CheckAction02cPredicate(int unused1, char* e, int unused3, int unused4, char* out)
{
	int d[32];
	int ids[32];
	int remaining;
	int i;
	int count;
	int threshold;
	ENTITY_SLOT* p;

	threshold = gm_RandomMod(4) + 2;
	if (e[0x166] == 0xd) {
		return 0;
	}
	count = gm_CollectFrequentCrimeTargets(ids, d, *(unsigned short*) e);
	if (!count) {
		return 0;
	}
	i = 0;
	remaining = count;
	do {
		if (d[i] >= threshold) {
			p = gm_LookupEntityRecordById(ids[i]);
			if (p && p->entity_state.c != 0xf && p->health.c && p->f_166.c != 0xd && p->f_166.c != 0x1b &&
				p->f_166.c != 0xf && p->f_166.c != 0x15) {
				out[0] = 7;
				*(int*) (out + 4) = p->entity_id.s32;
				return 1;
			}
		}
		remaining--;
		i = (i + 1) % count;
	} while (remaining);
	return 0;
}
