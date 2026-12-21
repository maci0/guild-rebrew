/* clang-format off */
#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */
typedef struct Info {
	int pad0[2];
	unsigned char level;
	char pad9[0x18 - 9];
} Info;
/* SIZE 0x18 */

ENTITY_SLOT* gm_LookupEntityRecordById(int id);
int amt_GetRoleTemplate(int job, Info* info);

/* ADDRESS: GOLD 0x004a9350 */
/* ADDRESS: GOLDTL 0x004a9470 */
/* ADDRESS: GOLDDETL 0x004977b0 */
/* ADDRESS: GOLDDE 0x004a9350 */
int ai_PreparePrivErpressung(int unused1, char* actor, int unused3, int unused4, char* out)
{
	Info info;
	int d[32];
	int ids[32];
	int n;
	int i;
	int k;
	ENTITY_SLOT* target;

	if (*(int*) (actor + 0x194) < 2 || (*(int*) (actor + 0x1c8) & 0x100)) {
		return 0;
	}
	n = gm_CollectFrequentCrimeTargets(ids, d, *(unsigned short*) actor);
	if (n <= 0) {
		return 0;
	}
	i = 0;
	k = n;
	do {
		if (d[i] >= 4) {
			target = gm_LookupEntityRecordById(ids[i]);
			if (target && !(target->f_1c8.s32 & 0x200) && amt_GetRoleTemplate(target->f_166.u8, &info) &&
				info.level >= 4) {
				out[0] = 7;
				*(int*) (out + 4) = target->entity_id.s32;
				return 1;
			}
		}
		k--;
		i = (i + 1) % n;
	} while (k);
	return 0;
}
