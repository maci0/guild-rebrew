#include "Develop/DieGildeAddOn/game/building_record.h"
#include "Develop/DieGildeAddOn/game/entity_record.h"
#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/DieGildeAddOn/game/he_action.h"
#include "Develop/DieGildeAddOn/game/he_action_record.h"
#include "Develop/client_types.h"
extern pos14_7f4c00 gm_GameTime;

int cm_GetCommandStatus(int);
int cm_SendSetHE(int, char*);
int ch_StartMovement(unsigned int, unsigned int, int, int, int, char*);
void gm_AddTime(char*, int, int, int);
BUILDING_RECORD* gm_StartFilteredEntitySearch(int, int, int);
ENTITY_SLOT* gm_LookupEntityRecordById(int);
void he_FreeAction(char*);

int cm_GetCommandStatus(int);
int cm_SendSetHE(int, char*);
int ch_StartMovement(unsigned int, unsigned int, int, int, int, char*);
void gm_AddTime(char*, int, int, int);
BUILDING_RECORD* gm_StartFilteredEntitySearch(int, int, int);
ENTITY_SLOT* gm_LookupEntityRecordById(int);
void he_FreeAction(char*);

/* Runs the plague-heimsuchung action message through its states and updates
 * the action duration it reports back to the caller. */
/* ADDRESS: GOLD 0x00570030 */
/* ADDRESS: GOLDTL 0x005784d0 */
/* ADDRESS: GOLDDETL 0x0055e3a0 */
/* ADDRESS: GOLDDE 0x0056fda0 */
void he_RunHeimsuchung(char* obj)
{
	ENTITY_SLOT* lager;
	int state;
	int h;
	BUILDING_RECORD* res;

	lager = gm_LookupEntityRecordById(((HE_ACTION_RECORD*) obj)->f_b4.s32);
	if (lager == 0) {
		he_FreeAction(obj);
		return;
	}
	state = ((HE_ACTION_RECORD*) obj)->action_state;
	if (state == -1 || state == -2) {
		he_AssignActionSlot(0, 0, lager->entity_index.u16, (unsigned char*) obj);
		he_FreeAction(obj);
		return;
	}
	if (((HE_ACTION_RECORD*) obj)->flags.u8 & 4) {
		return;
	}
	h = ((HE_ACTION_RECORD*) obj)->pending_command_id;
	if (h != -1 && cm_GetCommandStatus(h) == 0) {
		return;
	}
	state = ((HE_ACTION_RECORD*) obj)->action_state;
	((HE_ACTION_RECORD*) obj)->pending_command_id = -1;
	switch (state) {
	case 0:
		if (cm_GetCommandStatus(-1) == 0) {
			return;
		}
		he_AssignActionSlot(0, 0, lager->entity_index.u16, (unsigned char*) obj);
		res = gm_StartFilteredEntitySearch(1, 1, ((HE_ACTION_RECORD*) obj)->f_ac.s32);
		if (res == 0) {
			*(pos14_7f4c00*) (obj + 0x52) = gm_GameTime;
			((HE_ACTION_RECORD*) obj)->pending_command_id = cm_SendSetHE(-1, obj);
			return;
		}
		((HE_ACTION_RECORD*) obj)->f_bc =
			ch_StartMovement(lager->entity_id.u32, res->entity_id.u32, -1, 0, 1, "HEIMSUCHUNG");
		cm_SendSetHE(2, obj);
		return;
	case 2:
		((HE_ACTION_RECORD*) obj)->f_bc = -1;
		if (*(int*) (lager->character_instance.s32 + 0x128) != 0) {
			*(pos14_7f4c00*) (obj + 0x52) = gm_GameTime;
			gm_AddTime(obj + 0x52, 0, 4, 0);
			((HE_ACTION_RECORD*) obj)->pending_command_id = cm_SendSetHE(2, obj);
			return;
		}
		if (gm_StartFilteredEntitySearch(1, 1, ((HE_ACTION_RECORD*) obj)->f_ac.s32) != 0) {
			*(pos14_7f4c00*) (obj + 0x52) = gm_GameTime;
			h = (int) gm_LookupEntityRecordById(((HE_ACTION_RECORD*) obj)->f_b0);
			if (h != 0) {
				gm_AddTime(obj + 0x52, 0x18, 0, 0);
				he_NotifyHeimsuchung(
					((char*) &((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[((HE_ACTION_RECORD*) obj)->house]),
					(char*) h,
					obj + 0x52
				);
			}
			((HE_ACTION_RECORD*) obj)->pending_command_id = cm_SendSetHE(3, obj);
			return;
		}
		*(pos14_7f4c00*) (obj + 0x52) = gm_GameTime;
		((HE_ACTION_RECORD*) obj)->pending_command_id = cm_SendSetHE(-1, obj);
		return;
	case 3:
		if (lager->home_building.s32 == 0) {
			*(pos14_7f4c00*) (obj + 0x52) = gm_GameTime;
			((HE_ACTION_RECORD*) obj)->pending_command_id = cm_SendSetHE(-1, obj);
			return;
		}
		((HE_ACTION_RECORD*) obj)->f_bc = ch_StartMovement(
			lager->entity_id.u32,
			*(unsigned int*) (lager->home_building.s32 + 1),
			-1,
			0,
			0,
			"HEIMSUCHUNG"
		);
		((HE_ACTION_RECORD*) obj)->pending_command_id = cm_SendSetHE(4, obj);
		return;
	case 4:
		if (lager->home_building.s32 == 0) {
			*(pos14_7f4c00*) (obj + 0x52) = gm_GameTime;
			((HE_ACTION_RECORD*) obj)->pending_command_id = cm_SendSetHE(-1, obj);
			return;
		}
		if (*(int*) (lager->character_instance.s32 + 0x128) != 0) {
			*(pos14_7f4c00*) (obj + 0x52) = gm_GameTime;
			gm_AddTime(obj + 0x52, 0, 4, 0);
			return;
		}
		*(pos14_7f4c00*) (obj + 0x52) = gm_GameTime;
		he_AssignActionSlot(0, 0, lager->entity_index.u16, 0);
		((HE_ACTION_RECORD*) obj)->pending_command_id = cm_SendSetHE(5, obj);
		h = ((HE_ACTION_RECORD*) obj)->f_b8 >> 1;
		if (h < 1) {
			h = 1;
		}
		((HE_ACTION_RECORD*) obj)->f_52 = ((HE_ACTION_RECORD*) obj)->f_52 + h + 1;
		return;
	case 5:
		((HE_ACTION_RECORD*) obj)->pending_command_id = cm_SendSetHE(-1, obj);
		return;
	}
}
