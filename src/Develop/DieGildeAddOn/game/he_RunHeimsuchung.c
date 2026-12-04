#include "Develop/DieGildeAddOn/game/entity_record.h"
#include "Develop/client_types.h"
#include "Develop/DieGildeAddOn/game/he_action.h"
#include "Develop/DieGildeAddOn/game/building_record.h"
#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/DieGildeAddOn/game/he_action_record.h"
extern pos14_7f4c00 gm_GameTime;

int __cdecl cm_GetCommandStatus(int);
int __cdecl cm_SendSetHE(int, char*);
int __cdecl ch_StartMovement(unsigned int, unsigned int, int, int, int, char*);
void __cdecl gm_AddTime(char*, int, int, int);
BUILDING_RECORD* __cdecl gm_StartFilteredEntitySearch(int, int, int);
ENTITY_SLOT* __cdecl gm_LookupEntityRecordById(int);
void __cdecl he_AssignActionSlot(int, int, int, int);
void __cdecl he_FreeAction(char*);


/* Runs the plague-heimsuchung action message through its states and updates
 * the action duration it reports back to the caller. */
/* ADDRESS: GOLDTL 0x005784d0 */
/* ADDRESS: GOLDDE 0x0055e3a0 */
void __cdecl he_RunHeimsuchung(HE_ACTION_RECORD* obj)
{
	ENTITY_SLOT* lager;
	int state;
	int h;
	BUILDING_RECORD* res;

	lager = gm_LookupEntityRecordById(obj->f_b4.s32);
	if (lager == 0) {
		he_FreeAction((char *) obj);
		return;
	}
	state = obj->f_70;
	if (state == -1 || state == -2) {
		he_AssignActionSlot(0, 0, lager->entity_index.u16, (int) obj);
		he_FreeAction((char *) obj);
		return;
	}
	if (obj->flags.u8 & 4) {
		return;
	}
	h = obj->f_84;
	if (h != -1 && cm_GetCommandStatus(h) == 0) {
		return;
	}
	state = obj->f_70;
	obj->f_84 = -1;
	switch (state) {
	case 0:
		if (cm_GetCommandStatus(-1) == 0) {
			return;
		}
		he_AssignActionSlot(0, 0, lager->entity_index.u16, (int) obj);
		res = gm_StartFilteredEntitySearch(1, 1, obj->f_ac.s32);
		if (res == 0) {
			*(pos14_7f4c00*) (((char *) obj) + 0x52) = gm_GameTime;
			obj->f_84 = cm_SendSetHE(-1, (char *) obj);
			return;
		}
		obj->f_bc = ch_StartMovement(lager->entity_id.u32,
			res->entity_id.u32, -1, 0, 1, "HEIMSUCHUNG");
		cm_SendSetHE(2, (char *) obj);
		return;
	case 2:
		obj->f_bc = -1;
		if (*(int*) (lager->f_184.s32 + 0x128) != 0) {
			*(pos14_7f4c00*) (((char *) obj) + 0x52) = gm_GameTime;
			gm_AddTime(((char *) obj) + 0x52, 0, 4, 0);
			obj->f_84 = cm_SendSetHE(2, (char *) obj);
			return;
		}
		if (gm_StartFilteredEntitySearch(1, 1, obj->f_ac.s32) != 0) {
			*(pos14_7f4c00*) (((char *) obj) + 0x52) = gm_GameTime;
			h = (int) gm_LookupEntityRecordById(obj->f_b0);
			if (h != 0) {
				gm_AddTime(((char *) obj) + 0x52, 0x18, 0, 0);
				he_NotifyHeimsuchung(((char*)&((ENTITY_RECORD_VIEW*)gm_EntitySlotTable)[obj->house]),
					(char*) h, ((char *) obj) + 0x52);
			}
			obj->f_84 = cm_SendSetHE(3, (char *) obj);
			return;
		}
		*(pos14_7f4c00*) (((char *) obj) + 0x52) = gm_GameTime;
		obj->f_84 = cm_SendSetHE(-1, (char *) obj);
		return;
	case 3:
		if (lager->home_building.s32 == 0) {
			*(pos14_7f4c00*) (((char *) obj) + 0x52) = gm_GameTime;
			obj->f_84 = cm_SendSetHE(-1, (char *) obj);
			return;
		}
		obj->f_bc = ch_StartMovement(lager->entity_id.u32,
			*(unsigned int*) (lager->home_building.s32 + 1), -1, 0, 0, "HEIMSUCHUNG");
		obj->f_84 = cm_SendSetHE(4, (char *) obj);
		return;
	case 4:
		if (lager->home_building.s32 == 0) {
			*(pos14_7f4c00*) (((char *) obj) + 0x52) = gm_GameTime;
			obj->f_84 = cm_SendSetHE(-1, (char *) obj);
			return;
		}
		if (*(int*) (lager->f_184.s32 + 0x128) != 0) {
			*(pos14_7f4c00*) (((char *) obj) + 0x52) = gm_GameTime;
			gm_AddTime(((char *) obj) + 0x52, 0, 4, 0);
			return;
		}
		*(pos14_7f4c00*) (((char *) obj) + 0x52) = gm_GameTime;
		he_AssignActionSlot(0, 0, lager->entity_index.u16, 0);
		obj->f_84 = cm_SendSetHE(5, (char *) obj);
		h = obj->f_b8 >> 1;
		if (h < 1) {
			h = 1;
		}
		obj->f_52 = obj->f_52 + h + 1;
		return;
	case 5:
		obj->f_84 = cm_SendSetHE(-1, (char *) obj);
		return;
	}
}
