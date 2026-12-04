#include "Develop/client_types.h"

#include "Develop/DieGildeAddOn/game/building_record.h"
#include "Develop/DieGildeAddOn/game/he_action_record.h"
extern pos14_7f4c00 gm_GameTime;
#include "Develop/DieGildeAddOn/game/game_data.h"

void __cdecl gm_AddTime(pos14_7f4c00* when, int h, int m, int s);
BUILDING_RECORD* __cdecl gm_StartFilteredEntitySearch(int a, int b, int c);
void __cdecl cm_RequestChangeBits(int id, int a, int b, int c, int d);
void __cdecl he_FreeAction(void* p);

/* ADDRESS: GOLDTL 0x00563e90 */
/* ADDRESS: GOLDDE 0x0054a040 */
void __cdecl he_StartSellGebaeudeObjekt(char* action)
{
	BUILDING_RECORD* rec;

	*(pos14_7f4c00*) (action + 0x52) = gm_GameTime;
	*(pos14_7f4c00*) (action + 0x44) = gm_GameTime;
	if (gm_AllEntitiesControllable != 0) {
		gm_AddTime((pos14_7f4c00*) (action + 0x52), 0, 0, 1);
	} else {
		gm_AddTime((pos14_7f4c00*) (action + 0x52), 5, 0, 0);
	}
	rec = (void*) gm_StartFilteredEntitySearch(1, 1, ((HE_ACTION_RECORD*) action)->f_ac.s32);
	if (rec == 0) {
		he_FreeAction(action);
		return;
	}
	((HE_ACTION_RECORD*) action)->f_10 = rec->entity_id.s32;
	if (rec->f_5a.u8[0] & 0x80) {
		return;
	}
	cm_RequestChangeBits(rec->entity_id.s32, 0x5a, 2, 0x80, 0);
}
