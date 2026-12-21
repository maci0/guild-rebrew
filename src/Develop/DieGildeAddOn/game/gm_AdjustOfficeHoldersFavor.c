#include "Develop/DieGildeAddOn/game/entity_record.h"

void cm_RequestCopyEntityData(int targetId, int sourceId, int value, int mode);

/* ADDRESS: GOLDDETL 0x004fab80 */
/* ADDRESS: GOLDDE 0x0050ca10 */
void gm_AdjustOfficeHoldersFavor(unsigned short entityId, int delta)
{
	int i;

	for (i = 0; i < 768; i++) {
		if (((unsigned char*) &((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[i])[0x166] != 0) {
			cm_RequestCopyEntityData(entityId, i, delta, 1);
		}
	}
}
