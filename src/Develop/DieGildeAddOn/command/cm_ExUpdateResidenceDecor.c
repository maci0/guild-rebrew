#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/DieGildeAddOn/command/cm_update_residence_decor_cmd.h"
ENTITY_SLOT* gm_LookupEntityRecordById(int);
void gm_UpdateResidenceOwnerDecor(int);

/* ADDRESS: GOLD 0x004cb850 */
/* ADDRESS: GOLDTL 0x004cc3d0 */
/* ADDRESS: GOLDDE 0x004b9bb0 */
int cm_ExUpdateResidenceDecor(CM_UPDATE_RESIDENCE_DECOR_CMD* x, char* out)
{
	ENTITY_SLOT* e;

	e = gm_LookupEntityRecordById(x->f_10);
	if (e != 0 && e->current_building.s32 != 0)
		gm_UpdateResidenceOwnerDecor(e->current_building.s32);
	if (out != 0) {
		out[0] = 1;
		out[1] = 0;
		*(int*) (out + 6) = 0;
	}
	return 0;
}
