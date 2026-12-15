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

void he_FreeAction(int);
int cm_GetCommandStatus(int);
void gm_ResolveEntityById(int*, int, int, int);
int cm_SendSetHE(int, int);
void gm_AddTime(int, int, int, int);
int gm_QueryEntities(int, int, ...);
int gm_RandomMod(int);
int gm_LookupEntityRecordById(int);
#include "Develop/DieGildeAddOn/game/he_action.h"
extern char str_empty[];
void cm_BeginPacketFieldDelta(int, int);
void cm_AppendPacketFieldDelta(int, int, int, int*);
void cm_RequestChangeAttribute(void);
int gm_ApplyPredigtCollection(int, PredigtCollectionResult*);
int io_FormatTextBuffer(char*, int, int, int);
void he_PostEntityMessage(int, int, char*, int, int, char*);
void cm_RequestMoveCredits(int, int, unsigned char, int);
int ai_SelectThemaPredigt(PredigtEntityRecord*, int);

/* ADDRESS: GOLDTL 0x0054a6a0 */
/* ADDRESS: GOLDDE 0x00530b80 */
void he_RunPredigt(int action)
{
	int action_id;
	int preaching_object;
	int v4;
	int building_record;
	PredigtCollectionResult pair;
	char announcement_text[256];
	char building_kind;

	action_id = action;
	building_record = 0;
	if (((HE_ACTION_RECORD*) action)->action_state == -1 || ((HE_ACTION_RECORD*) action)->action_state == -2) {
		he_FreeAction(action);
		return;
	}
	if (((HE_ACTION_RECORD*) action)->flags.u8 & 4) {
		return;
	}
	v4 = ((HE_ACTION_RECORD*) action)->pending_command_id;
	if (v4 != -1 && !cm_GetCommandStatus(v4)) {
		return;
	}
	((HE_ACTION_RECORD*) action_id)->pending_command_id = 0xffffffff;
	gm_ResolveEntityById(&building_record, 0, 0, ((HE_ACTION_RECORD*) action_id)->f_10);
	if (!building_record) {
		cm_SendSetHE(0xffffffff, action_id);
		return;
	}
	if (((BUILDING_RECORD*) building_record)->slot_index.u16 == 0xffff) {
		gm_AddTime(action_id + 0x52, 0x18, 0, 0);
		((HE_ACTION_RECORD*) action_id)->f_56.u16 = 7;
		cm_SendSetHE(0, action_id);
		return;
	}
	preaching_object = gm_QueryEntities(((BUILDING_RECORD*) building_record)->object_list_head.s32, 1, 0, 0x1b5);
	switch (((HE_ACTION_RECORD*) action_id)->action_state) {
	case 2: {
		char v8;
		char v9;
		unsigned int v10;
		if (preaching_object && ((OBJECT_INSTANCE*) preaching_object)->f_21.c[1]) {
			v8 = 0;
			v9 = 0xff;
			v10 = 0xffffffff;
			v4 = gm_LookupEntityRecordById(*(int*) (preaching_object + 0x1e));
			pair.who = 0;
			if (v4) {
				pair.who = (char*) v4;
				he_NotifyThemaPredigt(
					(char*) &gm_EntitySlotTable[((BUILDING_RECORD*) building_record)->slot_index.u16],
					(char*) v4,
					building_record
				);
			}
			cm_BeginPacketFieldDelta(preaching_object, ((OBJECT_INSTANCE*) preaching_object)->entity_id.s32);
			cm_AppendPacketFieldDelta(1, 1, 0x22, (int*) &v8);
			cm_AppendPacketFieldDelta(1, 1, 0x1c, (int*) &v9);
			cm_AppendPacketFieldDelta(1, 1, 0x1d, (int*) &v9);
			cm_AppendPacketFieldDelta(4, 1, 0x1e, (int*) &v10);
			cm_RequestChangeAttribute();
			v4 = gm_ApplyPredigtCollection(building_record, &pair);
			if (v4) {
				building_kind = gm_EntitySlotTable[((BUILDING_RECORD*) building_record)->slot_index.u16].kind;
				if (building_kind == 6 || building_kind == 7) {
					io_FormatTextBuffer(announcement_text, 0x19a7, pair.a, pair.b);
					he_PostEntityMessage(
						gm_EntitySlotTable[((BUILDING_RECORD*) building_record)->slot_index.u16].h,
						0xffffffff,
						announcement_text,
						0,
						0x5ff,
						str_empty
					);
				}
				cm_RequestMoveCredits(
					gm_EntitySlotTable[((BUILDING_RECORD*) building_record)->slot_index.u16].h,
					0xffffffff,
					gm_ActiveTownIndex,
					pair.b
				);
				cm_BeginPacketFieldDelta(building_record, ((BUILDING_RECORD*) building_record)->entity_id.s32);
				cm_AppendPacketFieldDelta(4, 1, 0x69, &pair.b);
				cm_RequestChangeAttribute();
			}
		}
		gm_AddTime(action_id + 0x52, 0x18, 0, 0);
		((HE_ACTION_RECORD*) action_id)->f_56.u16 = 7;
		((HE_ACTION_RECORD*) action_id)->pending_command_id = cm_SendSetHE(0, action_id);
		break;
	}
	case 1:
		gm_AddTime(action_id + 0x52, ((gm_RandomMod(2) & 0xffff) + 1), 0, 0);
		((HE_ACTION_RECORD*) action_id)->pending_command_id = cm_SendSetHE(2, action_id);
		break;
	case 0:
		building_kind = gm_EntitySlotTable[((BUILDING_RECORD*) building_record)->slot_index.u16].kind;
		if (building_kind == 6 || building_kind == 7) {
			if (preaching_object && ((OBJECT_INSTANCE*) preaching_object)->f_21.c[1]) {
				gm_AddTime(action_id + 0x52, 1, 0, 0);
				((HE_ACTION_RECORD*) action_id)->pending_command_id = cm_SendSetHE(1, action_id);
			}
			else {
				gm_AddTime(action_id + 0x52, 0x18, 0, 0);
				((HE_ACTION_RECORD*) action_id)->f_56.u16 = 7;
				((HE_ACTION_RECORD*) action_id)->pending_command_id = cm_SendSetHE(0, action_id);
			}
		}
		else if (!preaching_object) {
			gm_AddTime(action_id + 0x52, 0x18, 0, 0);
			((HE_ACTION_RECORD*) action_id)->f_56.u16 = 7;
			((HE_ACTION_RECORD*) action_id)->pending_command_id = cm_SendSetHE(0, action_id);
			return;
		}
		else if (
			ai_SelectThemaPredigt(
				&gm_EntitySlotTable[((BUILDING_RECORD*) building_record)->slot_index.u16],
				preaching_object
			)
		) {
			gm_AddTime(action_id + 0x52, 1, 0, 0);
			((HE_ACTION_RECORD*) action_id)->pending_command_id = cm_SendSetHE(1, action_id);
		}
		else {
			gm_AddTime(action_id + 0x52, 0x18, 0, 0);
			((HE_ACTION_RECORD*) action_id)->f_56.u16 = 7;
			((HE_ACTION_RECORD*) action_id)->pending_command_id = cm_SendSetHE(0, action_id);
		}
		break;
	}
}
