/* clang-format off */
#include "Develop/DieGildeAddOn/game/entity_record.h"
/* clang-format on */

extern int gm_LastDomizilActionTick;
/* clang-format off */
#include "Develop/client_types.h"
/* clang-format on */
extern pos14_7f4c00 gm_GameTime;
extern int gm_DomizilActionCounter;

int gm_StartFilteredEntitySearch(int a, int b, int c, int d, int id);

/* ADDRESS: GOLD 0x0048e060 */
/* ADDRESS: GOLDTL 0x0048d610 */
/* ADDRESS: GOLDDETL 0x0047c4e0 */
/* ADDRESS: GOLDDE 0x0048e070 */
int gm_CheckDomizilActionState(ENTITY_RECORD* entity, int* out)
{
	int i;
	int r;

	if (gm_LastDomizilActionTick < (*(int*) &gm_GameTime)) {
		gm_DomizilActionCounter = 0;
		for (i = 0; i < 768; i++) {
			if (((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[i].entity_type == 6 ||
				((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[i].entity_type == 7 ||
				((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[i].entity_type == 5) {
				gm_DomizilActionCounter++;
			}
		}
		gm_LastDomizilActionTick = (*(int*) &gm_GameTime);
	}
	if (entity->entity_state == 3) {
		return 0;
	}
	r = gm_StartFilteredEntitySearch(2, 5, 0x1e, 4, entity->entity_index);
	if (out) {
		*out = r;
	}
	if (r) {
		return 2;
	}
	if (entity->entity_state == 5) {
		return 1;
	}
	if ((entity->entity_state == 2 || entity->entity_state == 4) && entity->mode > 6) {
		return 1;
	}
	return 0;
}
