#include "Develop/DieGildeAddOn/game/entity_record.h"
#include "Develop/client_types.h"
#include "Develop/DieGildeAddOn/game/he_action.h"
#include "Develop/DieGildeAddOn/game/building_record.h"
#include "Develop/DieGildeAddOn/game/entity_slot.h"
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
void __cdecl he_RunHeimsuchung(char* obj)
{
	ENTITY_SLOT* lager;
	int state;
	int h;
	BUILDING_RECORD* res;

	lager = gm_LookupEntityRecordById(*(int*) (obj + 0xb4));
	if (lager == 0) {
		he_FreeAction(obj);
		return;
	}
	state = *(int*) (obj + 0x70);
	if (state == -1 || state == -2) {
		he_AssignActionSlot(0, 0, lager->entity_index.u16, (int) obj);
		he_FreeAction(obj);
		return;
	}
	if (*(unsigned char*) (obj + 0x78) & 4) {
		return;
	}
	h = *(int*) (obj + 0x84);
	if (h != -1 && cm_GetCommandStatus(h) == 0) {
		return;
	}
	state = *(int*) (obj + 0x70);
	*(int*) (obj + 0x84) = -1;
	switch (state) {
	case 0:
		if (cm_GetCommandStatus(-1) == 0) {
			return;
		}
		he_AssignActionSlot(0, 0, lager->entity_index.u16, (int) obj);
		res = gm_StartFilteredEntitySearch(1, 1, *(int*) (obj + 0xac));
		if (res == 0) {
			*(pos14_7f4c00*) (obj + 0x52) = gm_GameTime;
			*(int*) (obj + 0x84) = cm_SendSetHE(-1, obj);
			return;
		}
		*(int*) (obj + 0xbc) = ch_StartMovement(lager->entity_id.u32,
			res->entity_id.u32, -1, 0, 1, "HEIMSUCHUNG");
		cm_SendSetHE(2, obj);
		return;
	case 2:
		*(int*) (obj + 0xbc) = -1;
		if (*(int*) (lager->f_184.s32 + 0x128) != 0) {
			*(pos14_7f4c00*) (obj + 0x52) = gm_GameTime;
			gm_AddTime(obj + 0x52, 0, 4, 0);
			*(int*) (obj + 0x84) = cm_SendSetHE(2, obj);
			return;
		}
		if (gm_StartFilteredEntitySearch(1, 1, *(int*) (obj + 0xac)) != 0) {
			*(pos14_7f4c00*) (obj + 0x52) = gm_GameTime;
			h = (int) gm_LookupEntityRecordById(*(int*) (obj + 0xb0));
			if (h != 0) {
				gm_AddTime(obj + 0x52, 0x18, 0, 0);
				he_NotifyHeimsuchung(((char*)&((ENTITY_RECORD_VIEW*)gm_EntitySlotTable)[*(unsigned short*) (obj + 8)]),
					(char*) h, obj + 0x52);
			}
			*(int*) (obj + 0x84) = cm_SendSetHE(3, obj);
			return;
		}
		*(pos14_7f4c00*) (obj + 0x52) = gm_GameTime;
		*(int*) (obj + 0x84) = cm_SendSetHE(-1, obj);
		return;
	case 3:
		if (lager->home_building.s32 == 0) {
			*(pos14_7f4c00*) (obj + 0x52) = gm_GameTime;
			*(int*) (obj + 0x84) = cm_SendSetHE(-1, obj);
			return;
		}
		*(int*) (obj + 0xbc) = ch_StartMovement(lager->entity_id.u32,
			*(unsigned int*) (lager->home_building.s32 + 1), -1, 0, 0, "HEIMSUCHUNG");
		*(int*) (obj + 0x84) = cm_SendSetHE(4, obj);
		return;
	case 4:
		if (lager->home_building.s32 == 0) {
			*(pos14_7f4c00*) (obj + 0x52) = gm_GameTime;
			*(int*) (obj + 0x84) = cm_SendSetHE(-1, obj);
			return;
		}
		if (*(int*) (lager->f_184.s32 + 0x128) != 0) {
			*(pos14_7f4c00*) (obj + 0x52) = gm_GameTime;
			gm_AddTime(obj + 0x52, 0, 4, 0);
			return;
		}
		*(pos14_7f4c00*) (obj + 0x52) = gm_GameTime;
		he_AssignActionSlot(0, 0, lager->entity_index.u16, 0);
		*(int*) (obj + 0x84) = cm_SendSetHE(5, obj);
		h = *(int*) (obj + 0xb8) >> 1;
		if (h < 1) {
			h = 1;
		}
		*(int*) (obj + 0x52) = *(int*) (obj + 0x52) + h + 1;
		return;
	case 5:
		*(int*) (obj + 0x84) = cm_SendSetHE(-1, obj);
		return;
	}
}
