


#include "Develop/client_types.h"
#include "Develop/DieGildeAddOn/game/he_action.h"
#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/DieGildeAddOn/game/he_action_record.h"
extern pos14_7f4c00 gm_GameTime;
extern float gm_BuildingCloseHours[];
extern float gm_BuildingOpenHours[];

int __cdecl gm_GetSeason(pos14_7f4c00*);
char* __cdecl gm_LookupEntityRecordById(int);
int __cdecl ahm_CheckFlag(char*);
unsigned short __cdecl gm_RandomMod(int);
float __cdecl gm_RandomFloat01(void);
void __cdecl ahm_SendSetFloatValue(char*, float);
int __cdecl cm_SendSetHE(int, char*);
int __cdecl he_GetActionProgress(char*, int*, float*, int);
void __cdecl he_FreeAction(char*);

/* ADDRESS: GOLDDE 0x0055c420 */
void __cdecl he_RunAhmAction0x98(char* e)
{
	int a;
	int b;
	int k;
	char* o;
	char* sp;
	int s;
	float v;

	k = (gm_GetSeason(&gm_GameTime) + 1) % 4;
	o = gm_LookupEntityRecordById(((HE_ACTION_RECORD*) e)->owner);
	if (((HE_ACTION_RECORD*) e)->f_70 == -1 || ((HE_ACTION_RECORD*) e)->f_70 == -2) {
		he_FreeAction(e);
		return;
	}
	if ((e[0x78] & 4) != 0) {
		return;
	}
	if (o == 0 || ahm_CheckFlag(o) == 0 || ((HE_ACTION_RECORD*) e)->f_70 == -2 || ((HE_ACTION_RECORD*) e)->f_70 == -1) {
		cm_SendSetHE(-1, e);
		return;
	}
	sp = *(char**) (((ENTITY_SLOT*) o)->home_building.p + 0x65);
	*(pos14_7f4c00*) (e + 0x52) = gm_GameTime;
	((pos14_7f4c00*) (e + 0x52))->a++;
	((HE_ACTION_RECORD*) e)->f_56.s16 = gm_RandomMod((gm_BuildingCloseHours[k] - gm_BuildingOpenHours[k])) + (int) gm_BuildingOpenHours[k];
	((HE_ACTION_RECORD*) e)->f_58 = gm_RandomMod(4) * 15;
	if (((HE_ACTION_RECORD*) e)->f_ac.s32 != 0) {
		ahm_SendSetFloatValue(o, (gm_RandomFloat01() + 1.0f) * 0.25f);
		((HE_ACTION_RECORD*) e)->f_ac.s32 = 0;
		cm_SendSetHE(0, e);
		return;
	}
	s = he_GetActionProgress(((ENTITY_SLOT*) o)->home_building.p, &b, (float*) &a, 1);
	if ((gm_RandomFloat01() + 1.0f) * 0.25f > *(float*) (sp + 4)) {
		he_TriggerAhmLabEvent(o, e, ((ENTITY_SLOT*) o)->home_building.p, s);
		cm_SendSetHE(0, e);
		return;
	}
	switch (s) {
	case 1:
		v = -((gm_RandomFloat01() + 1.0f) * 0.1f);
		break;
	case 2:
		v = -(gm_RandomFloat01() * 0.15f + 0.1f);
		break;
	case 3:
	case 4:
		v = -(gm_RandomFloat01() * 0.2f + 0.1f);
		break;
	default:
		v = gm_RandomFloat01() * 0.15f + 0.05f;
		break;
	}
	ahm_SendSetFloatValue(o, v);
	cm_SendSetHE(0, e);
}
