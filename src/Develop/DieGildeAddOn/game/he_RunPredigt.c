/* Drive the merchant trade page: validate the sell request, place the item
 * and report the trade result. */

#include "Develop/DieGildeAddOn/game/building_record.h"
#include "Develop/DieGildeAddOn/game/he_action_record.h"
#include "Develop/DieGildeAddOn/game/object_instance.h"
typedef struct {
	unsigned short id;
	char kind;
	char pad3;
	int h;
	char pad8[0x21c - 8];
} PredigtEntityRecord;

typedef struct {
	int a;
	int b;
	char* who;
} PredigtCollectionResult;

extern PredigtEntityRecord gm_EntitySlotTable[];
extern unsigned char gm_ActiveTownIndex;

void __cdecl he_FreeAction(int);
int __cdecl cm_GetCommandStatus(int);
void __cdecl gm_ResolveEntityById(int*, int, int, int);
int __cdecl cm_SendSetHE(int, int);
void __cdecl gm_AddTime(int, int, int, int);
int __cdecl gm_QueryEntities(int, int, ...);
int __cdecl gm_RandomMod(int);
int __cdecl gm_LookupEntityRecordById(int);
#include "Develop/DieGildeAddOn/game/he_action.h"
extern char str_empty[];
void __cdecl cm_BeginPacketFieldDelta(int, int);
void __cdecl cm_AppendPacketFieldDelta(int, int, int, int*);
void __cdecl cm_RequestChangeAttribute(void);
int __cdecl gm_ApplyPredigtCollection(int, PredigtCollectionResult*);
int __cdecl io_FormatTextBuffer(char*, int, int, int);
void __cdecl he_PostEntityMessage(int, int, char*, int, int, char*);
void __cdecl cm_RequestMoveCredits(int, int, unsigned char, int);
int __cdecl ai_SelectThemaPredigt(PredigtEntityRecord*, int);

/* ADDRESS: GOLDTL 0x0054a6a0 */
/* ADDRESS: GOLDDE 0x00530b80 */
void __cdecl he_RunPredigt(int action)
{
	int v2;
	int v3;
	int v4;
	int entity;
	PredigtCollectionResult pair;
	char message[256];
	char v1;

	v2 = action;
	entity = 0;
	if (((HE_ACTION_RECORD*) action)->f_70 == -1 || ((HE_ACTION_RECORD*) action)->f_70 == -2) {
		he_FreeAction(action);
		return;
	}
	if (((HE_ACTION_RECORD*) action)->flags.u8 & 4) {
		return;
	}
	v4 = ((HE_ACTION_RECORD*) action)->f_84;
	if (v4 != -1 && !cm_GetCommandStatus(v4)) {
		return;
	}
	((HE_ACTION_RECORD*) v2)->f_84 = 0xffffffff;
	gm_ResolveEntityById(&entity, 0, 0, ((HE_ACTION_RECORD*) v2)->f_10);
	if (!entity) {
		cm_SendSetHE(0xffffffff, v2);
		return;
	}
	if (((BUILDING_RECORD*) entity)->slot_index.u16 == 0xffff) {
		gm_AddTime(v2 + 0x52, 0x18, 0, 0);
		((HE_ACTION_RECORD*) v2)->f_56.u16 = 7;
		cm_SendSetHE(0, v2);
		return;
	}
	v3 = gm_QueryEntities(((BUILDING_RECORD*) entity)->f_5d.s32, 1, 0, 0x1b5);
	switch (((HE_ACTION_RECORD*) v2)->f_70) {
	case 2: {
		char v8;
		char v9;
		unsigned int v10;
		if (v3 && ((OBJECT_INSTANCE*) v3)->f_21.c[1]) {
			v8 = 0;
			v9 = 0xff;
			v10 = 0xffffffff;
			pair.who = 0;
			v4 = gm_LookupEntityRecordById(*(int*) (v3 + 0x1e));
			if (v4) {
				pair.who = (char*) v4;
				he_NotifyThemaPredigt(&gm_EntitySlotTable[((BUILDING_RECORD*) entity)->slot_index.u16], v4, entity);
			}
			cm_BeginPacketFieldDelta(v3, ((OBJECT_INSTANCE*) v3)->entity_id.s32);
			cm_AppendPacketFieldDelta(1, 1, 0x22, (int*) &v8);
			cm_AppendPacketFieldDelta(1, 1, 0x1c, (int*) &v9);
			cm_AppendPacketFieldDelta(1, 1, 0x1d, (int*) &v9);
			cm_AppendPacketFieldDelta(4, 1, 0x1e, (int*) &v10);
			cm_RequestChangeAttribute();
			v4 = gm_ApplyPredigtCollection(entity, &pair);
			if (v4) {
				v1 = gm_EntitySlotTable[((BUILDING_RECORD*) entity)->slot_index.u16].kind;
				if (v1 == 6 || v1 == 7) {
					io_FormatTextBuffer(message, 0x19a7, pair.a, pair.b);
					he_PostEntityMessage(gm_EntitySlotTable[((BUILDING_RECORD*) entity)->slot_index.u16].h,
					             0xffffffff, message, 0, 0x5ff, str_empty);
				}
				cm_RequestMoveCredits(gm_EntitySlotTable[((BUILDING_RECORD*) entity)->slot_index.u16].h,
				             0xffffffff, gm_ActiveTownIndex, pair.b);
				cm_BeginPacketFieldDelta(entity, ((BUILDING_RECORD*) entity)->entity_id.s32);
				cm_AppendPacketFieldDelta(4, 1, 0x69, &pair.b);
				cm_RequestChangeAttribute();
			}
		}
		gm_AddTime(v2 + 0x52, 0x18, 0, 0);
		((HE_ACTION_RECORD*) v2)->f_56.u16 = 7;
		((HE_ACTION_RECORD*) v2)->f_84 = cm_SendSetHE(0, v2);
		break;
	}
	case 1:
		gm_AddTime(v2 + 0x52,
		              ((gm_RandomMod(2) & 0xffff) + 1), 0, 0);
		((HE_ACTION_RECORD*) v2)->f_84 = cm_SendSetHE(2, v2);
		break;
	case 0:
		v1 = gm_EntitySlotTable[((BUILDING_RECORD*) entity)->slot_index.u16].kind;
		if (v1 != 6 && v1 != 7) {
			if (!v3) {
				gm_AddTime(v2 + 0x52, 0x18, 0, 0);
				((HE_ACTION_RECORD*) v2)->f_56.u16 = 7;
				((HE_ACTION_RECORD*) v2)->f_84 = cm_SendSetHE(0, v2);
				return;
			}
			if (!ai_SelectThemaPredigt(&gm_EntitySlotTable[((BUILDING_RECORD*) entity)->slot_index.u16], v3)) {
				gm_AddTime(v2 + 0x52, 0x18, 0, 0);
				((HE_ACTION_RECORD*) v2)->f_56.u16 = 7;
				((HE_ACTION_RECORD*) v2)->f_84 = cm_SendSetHE(0, v2);
				return;
			}
			gm_AddTime(v2 + 0x52, 1, 0, 0);
			((HE_ACTION_RECORD*) v2)->f_84 = cm_SendSetHE(1, v2);
		} else if (v3 && ((OBJECT_INSTANCE*) v3)->f_21.c[1]) {
			gm_AddTime(v2 + 0x52, 1, 0, 0);
			((HE_ACTION_RECORD*) v2)->f_84 = cm_SendSetHE(1, v2);
		} else {
			gm_AddTime(v2 + 0x52, 0x18, 0, 0);
			((HE_ACTION_RECORD*) v2)->f_56.u16 = 7;
			((HE_ACTION_RECORD*) v2)->f_84 = cm_SendSetHE(0, v2);
		}
		break;
	}
}
