#include "Develop/DieGildeAddOn/game/building_record.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/game/spiel.h"
extern unsigned char* g_entity_ptr;

unsigned short gm_RandomMod(int modulus);
float gm_CalcEntityFavor(int entityId, int targetId, int flags);

/* ADDRESS: GOLDTL 0x004a5e60 */
/* ADDRESS: GOLDDETL 0x00494860 */
/* ADDRESS: GOLD 0x004a63f0 */
/* ADDRESS: GOLDDE 0x004a63f0 */
int ai_FindEntityInFavorRange(
	unsigned short* entity,
	int kind,
	int filterLo,
	int filterHi,
	float minimum,
	float maximum,
	int* resultId
)
{
	int buf[20];
	int step;
	int flag;
	int found;
	BUILDING_RECORD* ent;
	int i;
	int idx;
	float f;

	step = ai_SmallCellSearchSteps[gm_RandomMod(0x10)];
	flag = 0;
	buf[2] = filterLo;
	buf[5] = 0;
	buf[3] = filterHi | 0x80000000;
	buf[4] = kind;
	*resultId = -1;
	found = 0;
	if ((minimum > 0.0 || maximum < 100.0) && minimum < maximum) {
		flag = 1;
	}
	i = 0x100;
	idx = gm_RandomMod(0x100);
	while (found == 0 && i != 0) {
		ent = (BUILDING_RECORD*) &g_entity_ptr[idx * 169];
		if (ent->type.c != 0 && ai_MatchesBuildingFilter(entity, buf, (int) ent) != 0) {
			if (flag != 0) {
				f = gm_CalcEntityFavor(ent->slot_index.u16, *entity, 1);
				if (f < *(float*) (buf + 17) || f > *(float*) (buf + 17)) {
					goto next;
				}
			}
			*resultId = ent->entity_id.s32;
			found = 1;
		}
	next:
		i--;
		idx = (idx + step) % 256;
	}
	if (found == 0) {
		return 0;
	}
	return 1;
}
