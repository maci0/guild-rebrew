#include "Develop/DieGildeAddOn/game/client_data.h"

#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/DieGildeAddOn/game/he_action_record.h"
ENTITY_SLOT* __cdecl gm_LookupEntityRecordById(int);
int __cdecl gm_AddTime(char*, int, int, int);
int __cdecl cm_SendSetHE(int, char*);
void __cdecl cm_SendLogAction(char*);
void __cdecl cm_SendTraceEnd(char*);
int __cdecl cm_RequestChangeBits(int, int, int, int, int);
void __cdecl cm_RequestCopyEntityData(int, int, int, int);

/* ADDRESS: GOLDTL 0x00556a20 */
/* ADDRESS: GOLDDE 0x0053cdd0 */
void __cdecl he_StartAllocGeliebte(char* action)
{
	ENTITY_SLOT* target;
	ENTITY_SLOT* owner;
	int* clockPtr;

	target = gm_LookupEntityRecordById(((HE_ACTION_RECORD*) action)->f_b0);
	owner = gm_LookupEntityRecordById(((HE_ACTION_RECORD*) action)->f_ac.s32);
	if (((HE_ACTION_RECORD*) action)->flags.u8 & 4) {
		return;
	}
	clockPtr = (int*) (action + 0x52);
	*(pos14_7f4c00*) clockPtr = gm_GameTime;



	gm_AddTime((char*) clockPtr, 0, 1, 0);
	if (target == 0) {
		((HE_ACTION_RECORD*) action)->f_84 = cm_SendSetHE(-1, action);
		return;
	}
	if (target->f_1c8.s32 & 0x800000) {
		((HE_ACTION_RECORD*) action)->f_84 = cm_SendSetHE(-1, action);
		return;
	}
	cm_SendLogAction("Alloc_Geliebte");
	cm_RequestChangeBits(target->entity_id.s32, 0x1c8, 4, 0x800000, 0);
	cm_RequestCopyEntityData(owner->entity_id.s32,
	    target->entity_id.s32, 0x32, 1);
	cm_SendTraceEnd("Alloc_Geliebte AI");
	((HE_ACTION_RECORD*) action)->f_b4.s32 = 0;
	((HE_ACTION_RECORD*) action)->f_b8 = 2;
	((HE_ACTION_RECORD*) action)->f_bc = -1;
	((HE_ACTION_RECORD*) action)->f_84 = cm_SendSetHE(2, action);
}
