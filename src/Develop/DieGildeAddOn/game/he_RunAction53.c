


// SIZE 0x21c
#include "Develop/DieGildeAddOn/game/he_action_record.h"
struct house {
	unsigned short id;
	unsigned char type;
	char pad3;
	int handle;
	unsigned char level;
	char pad9[0x213];
};

#include "Develop/client_types.h"
extern pos14_7f4c00 gm_GameTime;
#include "Develop/DieGildeAddOn/game/entity_record.h"

char* __cdecl gm_LookupEntityRecordById(int);
int __cdecl cm_GetCommandStatus(int);
void __cdecl gm_AddTime(pos14_7f4c00*, int, int, int);
int __cdecl cm_SendSetHE(int, char*);
int __cdecl gm_HasActiveSpecialObject(char*, int);
#include "Develop/DieGildeAddOn/game/spiel.h"
float __cdecl gm_BlendWeights(float, float);
void __cdecl cm_RequestCopyEntityData(int, int, int, int);
int __cdecl gm_CompareGameTime(char*, pos14_7f4c00*);
void __cdecl he_FreeAction(char*);

/* ADDRESS: GOLDDE 0x005329a0 */
void __cdecl he_RunAction53(HE_ACTION_RECORD* e)
{
	char* a;
	char* b;
	int mult;
	int i;
	int idx;
	int v;
	float f;

	a = gm_LookupEntityRecordById(e->f_bc);
	b = gm_LookupEntityRecordById(e->owner);
	mult = 1;
	if (e->f_70 == -1 || e->f_70 == -2) {
		he_FreeAction((char *) e);
		return;
	}
	if ((e->flags.c & 4) != 0) {
		return;
	}
	if (e->f_84 != -1 && cm_GetCommandStatus(e->f_84) == 0) {
		return;
	}
	e->f_84 = -1;
	if (a == 0) {
		gm_AddTime((pos14_7f4c00*) (((char *) e) + 0x52), 0, 1, 0);
		cm_SendSetHE(-1, (char *) e);
		return;
	}
	if (b != 0) {
		mult = (gm_HasActiveSpecialObject(b, 0x2c5) != 0) + 1;
	}
	idx = e->f_c4.s32;
	i = 0;
	while (e->f_cc.s32 != 0 && i < 16) {
		if ((((ENTITY_RECORD_VIEW*)gm_EntitySlotTable)[idx].entity_index) != 0xffff && (((ENTITY_RECORD_VIEW*)gm_EntitySlotTable)[idx].entity_id) != e->f_bc &&
			(((ENTITY_RECORD_VIEW*)gm_EntitySlotTable)[idx].entity_type) < 10
		    && (((ENTITY_RECORD_VIEW*)gm_EntitySlotTable)[idx].health) > 0) {
			f = -gm_BlendWeights(e->f_d0.f32, gm_GetEntitySkill((char*) ((struct house*)&((ENTITY_RECORD_VIEW*)gm_EntitySlotTable)[idx]), 4));
			v = (int) (f * 10.0f + 1.0f) * mult;
			cm_RequestCopyEntityData(e->f_bc, (((ENTITY_RECORD_VIEW*)gm_EntitySlotTable)[idx].entity_id), v, 1);
		}
		i++;
		e->f_cc.s32 = e->f_cc.s32 - 1;
		idx = (e->f_c8.s32 + idx) % 768;
	}
	e->f_c4.s32 = idx;
	*(pos14_7f4c00*) (((char *) e) + 0x52) = gm_GameTime;
	if (gm_CompareGameTime(((char *) e) + 0xac, &gm_GameTime) == 1) {
		gm_AddTime((pos14_7f4c00*) (((char *) e) + 0x52), 1, 0, 0);
		return;
	}
	gm_AddTime((pos14_7f4c00*) (((char *) e) + 0x52), 0, 1, 0);
	e->f_84 = cm_SendSetHE(-1, (char *) e);
}
