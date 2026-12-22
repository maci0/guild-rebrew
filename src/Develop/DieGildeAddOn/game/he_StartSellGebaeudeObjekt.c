#include "Develop/DieGildeAddOn/game/building_record.h"
#include "Develop/DieGildeAddOn/game/he_action_record.h"
#include "Develop/client_types.h"
extern pos14_7f4c00 gm_GameTime;
#include "Develop/DieGildeAddOn/game/game_data.h"
extern int gm_AllEntitiesControllable;

void gm_AddTime(pos14_7f4c00* when, int h, int m, int s);
BUILDING_RECORD* gm_StartFilteredEntitySearch(int arg_count, int filter_kind, int filter_argument);
void cm_RequestChangeBits(int id, int offset, int size, int setMask, int clearMask);
void he_FreeAction(void* p);

/* ADDRESS: GOLDTL 0x00563e90 */
/* ADDRESS: GOLDDETL 0x0054a040 */
/* ADDRESS: GOLDDE 0x0055ba00 */
/* ADDRESS: GOLD 0x0055bc50 */
void he_StartSellGebaeudeObjekt(char* action)
{
	BUILDING_RECORD* rec;

	*(pos14_7f4c00*) (action + 0x52) = gm_GameTime;
	*(pos14_7f4c00*) (action + 0x44) = gm_GameTime;
	if (gm_AllEntitiesControllable != 0) {
		gm_AddTime((pos14_7f4c00*) (action + 0x52), 0, 0, 1);
	}
	else {
		gm_AddTime((pos14_7f4c00*) (action + 0x52), 5, 0, 0);
	}
	rec = (void*) gm_StartFilteredEntitySearch(1, 1, ((HE_ACTION_RECORD*) action)->f_ac.s32);
	if (rec == 0) {
		he_FreeAction(action);
		return;
	}
	((HE_ACTION_RECORD*) action)->f_10 = rec->entity_id.s32;
	if (rec->state_flags.u8[0] & 0x80) {
		return;
	}
	cm_RequestChangeBits(rec->entity_id.s32, 0x5a, 2, 0x80, 0);
}
