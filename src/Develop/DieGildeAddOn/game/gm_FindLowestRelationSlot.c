/* clang-format off */
#include "Develop/Units/d2.v1/client_dialog_helpers.h"
#include "Develop/DieGildeAddOn/game/entity_record.h"
/* clang-format on */
extern char gm_EntityRelationMatrix[0x300][0x300];
/* ADDRESS: GOLDTL 0x0050fe80 */
int gm_FindLowestRelationSlot(char* base)
{
	float best;
	int best_index;
	int i;
	int value;

	best = 1.0e10f;
	best_index = -1;
	for (i = 0; i < 768; i++) {
		if (*(unsigned short*) (((char*) &((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[i])) != 0xffff) {
			value = (signed char) base[(int) gm_EntityRelationMatrix + i * 0x300];
			if (value < best) {
				best = value;
				best_index = i;
			}
		}
	}
	return best_index;
}
