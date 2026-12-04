


#include "Develop/client_types.h"
#include "Develop/DieGildeAddOn/game/he_action.h"
#include "Develop/DieGildeAddOn/game/he_action_record.h"
#include "Develop/DieGildeAddOn/game/entity_slot.h"
extern pos14_7f4c00 gm_GameTime;
extern float g_696550[];
extern float g_696540[];

int __cdecl gm_GetSeason(pos14_7f4c00*);
ENTITY_SLOT* __cdecl gm_LookupEntityRecordById(int);
int __cdecl ahm_CheckFlag(char*);
unsigned short __cdecl gm_RandomMod(int);
float __cdecl gm_RandomFloat01(void);
void __cdecl ahm_SendSetFloatValue(char*, float);
int __cdecl cm_SendSetHE(int, char*);
int __cdecl he_GetActionProgress(char*, int*, float*, int);
void __cdecl he_FreeAction(char*);

/* ADDRESS: GOLDDE 0x0055c420 */
void __cdecl he_RunAhmAction0x98(HE_ACTION_RECORD* e)
{
	int a;
	int b;
	int k;
	char* o;
	char* sp;
	int s;
	float v;

	k = (gm_GetSeason(&gm_GameTime) + 1) % 4;
	o = gm_LookupEntityRecordById(e->owner);
	if (e->f_70 == -1 || e->f_70 == -2) {
		he_FreeAction((char *) e);
		return;
	}
	if ((e->flags.c & 4) != 0) {
		return;
	}
	if (o == 0 || ahm_CheckFlag(o) == 0 || e->f_70 == -2 || e->f_70 == -1) {
		cm_SendSetHE(-1, (char *) e);
		return;
	}
	sp = *(char**) (((ENTITY_SLOT*) o)->home_building.p + 0x65);
	*(pos14_7f4c00*) (((char *) e) + 0x52) = gm_GameTime;
	((pos14_7f4c00*) (((char *) e) + 0x52))->a++;
	e->f_56.s16 = gm_RandomMod((g_696550[k] - g_696540[k])) + (int) g_696540[k];
	e->f_58 = gm_RandomMod(4) * 15;
	if (e->f_ac.s32 != 0) {
		ahm_SendSetFloatValue(o, (gm_RandomFloat01() + 1.0f) * 0.25f);
		e->f_ac.s32 = 0;
		cm_SendSetHE(0, (char *) e);
		return;
	}
	s = he_GetActionProgress(((ENTITY_SLOT*) o)->home_building.p, &b, (float*) &a, 1);
	if ((gm_RandomFloat01() + 1.0f) * 0.25f > *(float*) (sp + 4)) {
		he_TriggerAhmLabEvent(o, (char *) e, ((ENTITY_SLOT*) o)->home_building.p, s);
		cm_SendSetHE(0, (char *) e);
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
	cm_SendSetHE(0, (char *) e);
}
