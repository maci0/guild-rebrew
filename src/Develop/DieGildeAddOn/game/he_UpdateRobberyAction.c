#include "Develop/DieGildeAddOn/game/building_record.h"
#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/game/he_action_record.h"
#include "Develop/DieGildeAddOn/game/object_instance.h"
#include "Develop/client_types.h"

#include <string.h>
extern char str_Streife[8];
extern char str_GOTO_START_i[15];
extern char str_GOTO_TARGET_i[16];
extern char str_GOTO_NEXT_i[14];
extern pos14_7f4c00 gm_GameTime;

ENTITY_SLOT* gm_LookupEntityRecordById(int);
BUILDING_RECORD* gm_StartFilteredEntitySearch(int, int, int);
OBJECT_INSTANCE* gm_QueryEntities(int, int, int, int);
int gm_ConvertUnitsToAmount(int, unsigned char);
int gm_RandomMod(int);
int cm_SendSetHE(int, char*);
void gm_AddTime(char*, int, int, int);
void cm_SendCancelCharacterActions(int);
void ch_StartMovement(int, int, int, int, int, char*);
void cm_RequestPlayAnimation(int, char*, int);
#include "Develop/DieGildeAddOn/game/he_action.h"
void he_FreeAction(char*);
void io_FormatTextBuffer(char*, int, ...);
void he_MessageBoxQuickjump(int, int, char*, int, int, int, int, int, int);
void cm_RequestMoveCredits(int, int, unsigned char, int);
int gm_GetElapsedMinutes(char*, char*);
int sprintf(char*, const char*, ...);

/* ADDRESS: GOLDTL 0x0054da10 */
/* ADDRESS: GOLDDETL 0x00533eb0 */
/* ADDRESS: GOLDDE 0x00545840 */
/* ADDRESS: GOLD 0x00545a90 */
void he_UpdateRobberyAction(char* action)
{
	char text[0x40];
	char buf[0x200];
	int i;
	int n = 0;
	BUILDING_RECORD* ent;
	OBJECT_INSTANCE* targetSlot;
	ENTITY_SLOT* actor;
	char* memberPtr;
	int flags = 0;
	int idx;
	int hits;
	int damage;
	int base;
	int kind;
	int dmg;

	if (((HE_ACTION_RECORD*) action)->action_state == -1) {
		he_FreeAction(action);
		return;
	}
	if (((HE_ACTION_RECORD*) action)->flags.u8 & 4) {
		if (((HE_ACTION_RECORD*) action)->action_state != -2) {
			return;
		}
		he_FreeAction(action);
		return;
	}
	i = 0;
	memberPtr = action + 0xc4;
	do {
		if (gm_LookupEntityRecordById(*(int*) memberPtr) != 0) {
			break;
		}
		n++;
		i++;
		memberPtr += 4;
	} while (i < 4);
	if (n == 4) {
		gm_AddTime(action + 0x52, 0, 1, 0);
		((HE_ACTION_RECORD*) action)->pending_command_id = cm_SendSetHE(-1, action);
		return;
	}
	if (((HE_ACTION_RECORD*) action)->action_state == -2) {
		flags = 1;
		((HE_ACTION_RECORD*) action)->action_state = 1;
	}
	if (((HE_ACTION_RECORD*) action)->f_d4 != -1) {
		((HE_ACTION_RECORD*) action)->action_state = 0x400;
	}
	idx = ((HE_ACTION_RECORD*) action)->action_state;
	switch (idx) {
	case 1:
		ent = gm_StartFilteredEntitySearch(1, 1, ((HE_ACTION_RECORD*) action)->f_b0);
		if (ent == 0) {
			goto ent0;
		}
		targetSlot = gm_QueryEntities(ent->object_list_head.s32, 1, 0, 0x146);
		hits = 0;
		damage = 0;
		memberPtr = action + 0xc4;
		for (i = 4; i != 0; i--) {
			if (*(int*) memberPtr != -1) {
				actor = gm_LookupEntityRecordById(*(int*) memberPtr);
				if (actor != 0 && actor->character_instance.s32 != 0) {
					base = ((float) actor->slot_name.u8[2] * 0.023809524f + 1.0f);
					kind = (gm_RandomMod(4) & 0xffff) + 3;
					while (kind > 0) {
						damage += (gm_RandomMod((base + 1) * base) & 0xffff) + base * 2;
						kind--;
					}
					hits++;
					cm_SendCancelCharacterActions(*(int*) memberPtr);
					ch_StartMovement(
						*(int*) memberPtr,
						ent->entity_id.s32,
						targetSlot->entity_id.s32,
						0,
						0,
						str_Streife
					);
					((void (*)(int, int, int, char*)) he_AssignActionSlot)(0, 0, actor->entity_index.u16, action);
				}
				else {
					*(int*) memberPtr = -1;
				}
			}
			memberPtr += 4;
		}
		if (flags) {
			he_FreeAction(action);
			return;
		}
		if (hits != 0) {
			dmg = gm_ConvertUnitsToAmount(damage, gm_ActiveTownIndex);
			io_FormatTextBuffer(buf, 0x1a6a, dmg);
			he_MessageBoxQuickjump(
				*(int*) (gm_EntityIdField + ((HE_ACTION_RECORD*) action)->house * 0x21c),
				-1,
				buf,
				0,
				0x5ec,
				ent->entity_id.s32,
				-1,
				0,
				0
			);
			cm_RequestMoveCredits(
				*(int*) (gm_EntityIdField + ((HE_ACTION_RECORD*) action)->house * 0x21c),
				-1,
				gm_ActiveTownIndex,
				dmg
			);
		}
		*(pos14_7f4c00*) (action + 0x52) = gm_GameTime;
		gm_AddTime(action + 0x52, 0, 2, 0);
		((HE_ACTION_RECORD*) action)->pending_command_id = cm_SendSetHE(-1, action);
		sprintf(text, str_GOTO_START_i, ent->entity_id.s32);
		return;
	case 0:
		ent = gm_StartFilteredEntitySearch(1, 1, ((HE_ACTION_RECORD*) action)->f_ac.s32);
		if (ent == 0) {
		ent0:
			*(pos14_7f4c00*) (action + 0x52) = gm_GameTime;
			gm_AddTime(action + 0x52, 0, 1, 0);
			((HE_ACTION_RECORD*) action)->pending_command_id = cm_SendSetHE(-1, action);
			return;
		}
		memberPtr = action + 0xc4;
		for (i = 4; i != 0; i--) {
			if (*(int*) memberPtr != -1) {
				actor = gm_LookupEntityRecordById(*(int*) memberPtr);
				if (actor != 0 && actor->character_instance.s32 != 0) {
					((void (*)(int, int, int, char*)) he_AssignActionSlot)(0, 0, actor->entity_index.u16, action);
					cm_SendCancelCharacterActions(*(int*) memberPtr);
					ch_StartMovement(*(int*) memberPtr, ent->entity_id.s32, -1, 0, 1, str_Streife);
				}
				else {
					*(int*) memberPtr = -1;
				}
			}
			memberPtr += 4;
		}
		sprintf(text, str_GOTO_TARGET_i, ent->entity_id.s32);
		*(pos14_7f4c00*) (action + 0x52) = gm_GameTime;
		gm_AddTime(action + 0x52, 0, 2, 0);
		((HE_ACTION_RECORD*) action)->pending_command_id = cm_SendSetHE(2, action);
		return;
	case 2:
		i = 0;
		memberPtr = action + 0xc4;
		do {
			if (*(int*) memberPtr != -1) {
				actor = gm_LookupEntityRecordById(*(int*) memberPtr);
				if (actor != 0 && actor->character_instance.s32 != 0 &&
					*(int*) (actor->character_instance.s32 + 0x128) != 0) {
					return;
				}
			}
			i++;
			memberPtr += 4;
		} while (i < 4);
		*(pos14_7f4c00*) (action + 0x52) = gm_GameTime;
		gm_AddTime(action + 0x52, 0, 2, 0);
		((HE_ACTION_RECORD*) action)->pending_command_id = cm_SendSetHE(3, action);
		return;
	case 0x400:
		memberPtr = action + 0xc4;
		i = 0;
		do {
			if (*(int*) memberPtr != -1) {
				actor = gm_LookupEntityRecordById(*(int*) memberPtr);
				if (actor != 0 && actor->character_instance.s32 != 0 &&
					*(int*) (actor->character_instance.s32 + 0x128) != 0) {
					gm_AddTime(action + 0x52, 0, 4, 0);
					((HE_ACTION_RECORD*) action)->pending_command_id = cm_SendSetHE(0x400, action);
					return;
				}
			}
			i++;
			memberPtr += 4;
		} while (i < 4);
		*(pos14_7f4c00*) (action + 0x52) = gm_GameTime;
		((HE_ACTION_RECORD*) action)->f_d4 = -1;
		gm_AddTime(action + 0x52, 0, 2, 0);
		((HE_ACTION_RECORD*) action)->pending_command_id = cm_SendSetHE(3, action);
		return;
	case 3:
		i = ((HE_ACTION_RECORD*) action)->f_d8;
		if (i <= 3 && *(int*) (action + 0xb4 + i * 4) != -1) {
			if (gm_GetElapsedMinutes(action + 0x44, (char*) &gm_GameTime) > 0x1e0) {
				*(pos14_7f4c00*) (action + 0x52) = gm_GameTime;
				gm_AddTime(action + 0x52, 0, 2, 0);
				((HE_ACTION_RECORD*) action)->pending_command_id = cm_SendSetHE(1, action);
				return;
			}
			ent = gm_StartFilteredEntitySearch(1, 1, *(int*) (action + 0xb4 + ((HE_ACTION_RECORD*) action)->f_d8 * 4));
			((HE_ACTION_RECORD*) action)->f_d8 = ((HE_ACTION_RECORD*) action)->f_d8 + 1;
			if (ent == 0) {
				*(pos14_7f4c00*) (action + 0x52) = gm_GameTime;
				gm_AddTime(action + 0x52, 0, 2, 0);
				((HE_ACTION_RECORD*) action)->pending_command_id = cm_SendSetHE(1, action);
				return;
			}
			memberPtr = action + 0xc4;
			for (i = 4; i != 0; i--) {
				if (*(int*) memberPtr != -1) {
					actor = gm_LookupEntityRecordById(*(int*) memberPtr);
					if (actor != 0 && actor->character_instance.s32 != 0) {
						char gest[3][0x20] = {"gestik/kopf_kratzen", "gestik/durch_haar_fahr", "gestik/kinn_kratzen"};

						((void (*)(int, int, int, char*)) he_AssignActionSlot)(0, 0, actor->entity_index.u16, action);
						cm_SendCancelCharacterActions(*(int*) memberPtr);
						ch_StartMovement(*(int*) memberPtr, ent->entity_id.s32, -1, 0, 1, str_Streife);
						cm_RequestPlayAnimation(
							*(int*) memberPtr,
							gest[gm_RandomMod(3) & 0xffff],
							(gm_RandomMod(2) & 0xffff) + 1
						);
					}
					else {
						*(int*) memberPtr = -1;
					}
				}
				memberPtr += 4;
			}
			*(pos14_7f4c00*) (action + 0x52) = gm_GameTime;
			gm_AddTime(action + 0x52, 0, 2, 0);
			((HE_ACTION_RECORD*) action)->pending_command_id = cm_SendSetHE(2, action);
			sprintf(text, str_GOTO_NEXT_i, ent->entity_id.s32);
			return;
		}
		if (gm_GetElapsedMinutes(action + 0x44, (char*) &gm_GameTime) > 0x1e0) {
			*(pos14_7f4c00*) (action + 0x52) = gm_GameTime;
			gm_AddTime(action + 0x52, 0, 2, 0);
			((HE_ACTION_RECORD*) action)->pending_command_id = cm_SendSetHE(1, action);
			return;
		}
		((HE_ACTION_RECORD*) action)->f_d8 = 0;
		action[0xdc] = (action[0xdc] + 1);
		*(pos14_7f4c00*) (action + 0x52) = gm_GameTime;
		gm_AddTime(action + 0x52, 0, 2, 0);
		((HE_ACTION_RECORD*) action)->pending_command_id = cm_SendSetHE(0, action);
		return;
	default:
		return;
	}
}
