#include "Develop/DieGildeAddOn/game/building_record.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
extern unsigned char* g_entity_ptr;

unsigned short gm_RandomMod(int modulus);
#include "Develop/DieGildeAddOn/game/spiel.h"
float gm_CalcEntityFavor(unsigned int entityId, unsigned int targetId, int flags);

/* one bit per building category */
typedef struct {
	int low;
	int high;
} CATEGORY_MASK;

/* ADDRESS: GOLD 0x004a6570 */
/* ADDRESS: GOLDTL 0x004a5fe0 */
/* ADDRESS: GOLDDETL 0x004949e0 */
/* ADDRESS: GOLDDE 0x004a6570 */
int ai_CollectMatchingBuildings(
	unsigned short* actor,
	int arg1,
	CATEGORY_MASK categories,
	float minFavor,
	float maxFavor,
	int maxCount,
	int* entityIds
)
{
	int flag;
	int step;
	int buf[20];
	int limit;
	int count;
	BUILDING_RECORD* bldEntry;
	int i;
	int idx;
	float favor;

	step = ai_SmallCellSearchSteps[gm_RandomMod(0x10)];
	flag = 0;
	buf[5] = 0;
	buf[2] = categories.low;
	buf[3] = categories.high | 0x80000000;
	buf[4] = arg1;
	if ((minFavor > 0.0 || maxFavor < 100.0) && minFavor < maxFavor) {
		flag = 1;
	}
	i = 0x100;
	idx = gm_RandomMod(0x100);
	limit = maxCount & 0xff;
	count = 0;
	if (limit > 0) {
		do {
			if (i == 0) {
				break;
			}
			bldEntry = (BUILDING_RECORD*) &g_entity_ptr[idx * 169];
			if (bldEntry->type.c == 0) {
				goto next;
			}
			if (ai_MatchesBuildingFilter(actor, buf, (int) bldEntry) == 0) {
				goto next;
			}
			if (flag != 0) {
				favor = gm_CalcEntityFavor(bldEntry->slot_index.u16, *actor, 1);
				if (favor < *(float*) (buf + 0x11) || favor > *(float*) (buf + 0x11)) {
					goto next;
				}
			}
			entityIds[count] = bldEntry->entity_id.s32;
			count++;
		next:
			i--;
			idx = (idx + step) % 0x100;
		} while (count < limit);
	}
	return count;
}
