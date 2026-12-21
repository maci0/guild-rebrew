/* clang-format off */
#include "Develop/DieGildeAddOn/game/entity_record.h"
/* clang-format on */

extern int d2_BuildingUiRefreshNeeded;

/* clang-format off */
#include "Develop/DieGildeAddOn/game/spiel.h"
/* clang-format on */

/* ADDRESS: GOLDDETL 0x004f2960 */
/* ADDRESS: GOLDDE 0x00504790 */
void gm_SetEntityLevel(int id, int nk)
{
	unsigned char* o;
	int a;
	int b;

	if (nk != ((unsigned char*) &((ENTITY_RECORD*) gm_EntitySlotTable)[id])[0x164]) {
		*(int*) ((unsigned char*) &((ENTITY_RECORD*) gm_EntitySlotTable)[id] + 0x174) = 0;
	}
	o = (unsigned char*) gm_GetEntityTableEntry((char*) ((unsigned char*) &((ENTITY_RECORD*) gm_EntitySlotTable)[id]));
	if (o != 0 && (((unsigned char*) &((ENTITY_RECORD*) gm_EntitySlotTable)[id])[2] == 6 ||
				   ((unsigned char*) &((ENTITY_RECORD*) gm_EntitySlotTable)[id])[2] == 7 ||
				   ((unsigned char*) &((ENTITY_RECORD*) gm_EntitySlotTable)[id])[2] == 5)) {
		a = gm_MapEntityStatRange(((unsigned char*) &((ENTITY_RECORD*) gm_EntitySlotTable)[id])[0x164]);
		o[a + 0x74] = ((unsigned char*) &((ENTITY_RECORD*) gm_EntitySlotTable)[id])[0x164];
		b = gm_MapEntityStatRange(nk);
		if (nk < o[b + 0x74] || o[b + 0x74] == 0) {
			o[b + 0x74] = nk;
		}
		d2_BuildingUiRefreshNeeded = 1;
	}
	((unsigned char*) &((ENTITY_RECORD*) gm_EntitySlotTable)[id])[0x164] = nk;
}
