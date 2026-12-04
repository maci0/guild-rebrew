


// SIZE 0x21c
#include "Develop/DieGildeAddOn/game/entity_record.h"




#include "Develop/client_types.h"
#include "Develop/DieGildeAddOn/game/he_action.h"
#include "Develop/DieGildeAddOn/game/he_action_record.h"
extern pos14_7f4c00 gm_GameTime;


int __cdecl cm_GetCommandStatus(int);
char* __cdecl gm_LookupEntityRecordById(int);
int __cdecl cm_SendSetHE(int, char*);
void __cdecl he_FreeAction(char*);
void __cdecl he_DispatchZigeunerEvent(ENTITY_RECORD*, char*, int);
void __cdecl gm_AddTime(pos14_7f4c00*, int, int, int);
unsigned short __cdecl gm_RandomMod(int);

/* ADDRESS: GOLDDE 0x00561bb0 */
void __cdecl he_RunAction0x9d(char* u)
{
	char* h2;
	ENTITY_RECORD* h;

	if (((HE_ACTION_RECORD*) u)->f_70 != -1 && ((HE_ACTION_RECORD*) u)->f_70 != -2) {
		if (u[0x78] & 4) {
			return;
		}
		if (((HE_ACTION_RECORD*) u)->f_84 != -1 && cm_GetCommandStatus(((HE_ACTION_RECORD*) u)->f_84) == 0) {
			return;
		}
		((HE_ACTION_RECORD*) u)->f_84 = -1;
		*(pos14_7f4c00*) (u + 0x52) = gm_GameTime;
		h2 = gm_LookupEntityRecordById(((HE_ACTION_RECORD*) u)->f_b0);
		if (h2 == 0 || (&((ENTITY_RECORD_VIEW *)gm_EntitySlotTable)[((HE_ACTION_RECORD*) u)->house])->entity_index == 0xffff) {
			((HE_ACTION_RECORD*) u)->f_84 = cm_SendSetHE(-1, u);
			return;
		}
		h = ((ENTITY_RECORD *)&((ENTITY_RECORD_VIEW *)gm_EntitySlotTable)[((HE_ACTION_RECORD*) u)->house]);
		switch (((HE_ACTION_RECORD*) u)->f_70) {
		case 0:
			he_DispatchZigeunerEvent(h, h2, ((HE_ACTION_RECORD*) u)->f_ac.s32);
			gm_AddTime((pos14_7f4c00*) (u + 0x52), 0x18, 0, 0);
			((HE_ACTION_RECORD*) u)->f_56.s16 = 6;
			((HE_ACTION_RECORD*) u)->f_58 = gm_RandomMod(4) * 15 + 5;
			((HE_ACTION_RECORD*) u)->f_84 = cm_SendSetHE(1, u);
			break;
		case 1:
			he_ChargeOrCurseZigeuner(h, ((HE_ACTION_RECORD*) u)->f_ac.s32);
			((HE_ACTION_RECORD*) u)->f_84 = cm_SendSetHE(-1, u);
			break;
		}
	} else {
		he_FreeAction(u);
	}
}
