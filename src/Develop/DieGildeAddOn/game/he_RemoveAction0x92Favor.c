#include "Develop/DieGildeAddOn/game/building_prototype.h"


#include "Develop/DieGildeAddOn/game/building_record.h"
#include "Develop/DieGildeAddOn/game/he_action_record.h"
#pragma pack(1)
// SIZE 0x24d
struct good {
	unsigned char kind;
	char pad[0x24c];
};
#pragma pack()

// SIZE 0x21c
#include "Develop/DieGildeAddOn/game/entity_record.h"
#include "Develop/DieGildeAddOn/game/he_action.h"
#include "Develop/DieGildeAddOn/game/game_data.h"


unsigned char* __cdecl gm_StartFilteredEntitySearch(int, int, int);
void __cdecl gv_SendSetGraveOwner(int, unsigned char*, int, int);
char* __cdecl gm_LookupEntityRecordById(int);

/* ADDRESS: GOLDDE 0x00560fc0 */
void __cdecl he_RemoveAction0x92Favor(char* u)
{
	unsigned char* e;
	char* h;

	e = gm_StartFilteredEntitySearch(1, 1, ((HE_ACTION_RECORD*) u)->f_ac.s32);
	if (e != 0 && ((BUILDING_PROTOTYPE *)lpGebaeudePROT)[*e].category == 0x1d) {
		gv_SendSetGraveOwner(0, e, ((HE_ACTION_RECORD*) u)->f_b0, ((HE_ACTION_RECORD*) u)->f_b4.u8);
		h = gm_LookupEntityRecordById(((HE_ACTION_RECORD*) u)->owner);
		if (h != 0) {
			he_NotifyStorageTransfer(((ENTITY_RECORD*)&((ENTITY_RECORD_VIEW*)gm_EntitySlotTable)[((BUILDING_RECORD*) e)->slot_index.u16]), h, e, ((HE_ACTION_RECORD*) u)->f_b0);
		}
	}
}
