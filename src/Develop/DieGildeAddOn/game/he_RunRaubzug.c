#include "Develop/DieGildeAddOn/game/building_record.h"
#include "Develop/DieGildeAddOn/game/entity_record.h"
#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/DieGildeAddOn/game/entity_table_entry.h"
#include "Develop/DieGildeAddOn/game/he_action_record.h"
#include "Develop/DieGildeAddOn/game/object_instance.h"

#include <string.h>
#pragma intrinsic(memcpy, memset, strcpy, strlen, strcat)

#include "Develop/client_types.h"
extern pos14_7f4c00 gm_GameTime;
extern char str_gestik_mit_faust_droh[];
extern char str_gestikg_herranwinken[];
extern char str_spezial_meckern[];
extern char str_Leider_besitzt_Ihr_keinen_Lagerraum_und_mues[];
extern char str_empty[];
extern char s_6a6dc4[];
extern char s_6a6a60[];
extern char s_6a6a40[];

extern char s_68be9c[];
#include "Develop/DieGildeAddOn/command/command.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
extern char str_NACHRICHTEN_HS_77[19];
extern char str_Z_T_A[7];
extern int d2_ObjektNameTable[];

BUILDING_RECORD* gm_StartFilteredEntitySearch(int, int, int);
ENTITY_SLOT* gm_LookupEntityRecordById(int);
#include "Develop/DieGildeAddOn/game/he_action.h"
void ch_StartMovement(int, int, int, int, int, char*);
int gm_IsEntityAtBuilding(int, int);
void gm_AddTime(void*, int, int, int);
int he_DetectNearbyPatrolAction(int*);
int gm_TryRecordCrime(int, int, int, int, int);
unsigned short gm_RandomMod(unsigned short);
HE_ACTION_RECORD* he_StartHandlungSearch(int, int, int);
int* cm_GetCommandResult(int);
void cm_BeginPacketFieldDelta(int, int);
void cm_AppendPacketFieldValue(int, int, int, int*);
void cm_RequestChangeAttribute(void);
int gm_ConvertUnitsToAmount(int, unsigned char);
void io_FormatTextBuffer(char*, int, ...);
void he_PostEntityMessage(int, int, char*, int, int, char*);
void he_MessageBoxQuickjump(unsigned int, int, char*, int, int, int, int, int, char*);
void cm_RequestTransferCurrencyNoKill(int, int, unsigned char, int);
BUILDING_RECORD* gm_SetupEntityQuery(char*);
void cm_SendSellObjekt(int, int, int, int, unsigned char, int);
void gm_GetScaledEntitySkill(char*, int);
void gm_EvalEntityInventoryValue(char*, int*);
float gm_GetSeasonPrice(int, unsigned char);
int he_HasNoActiveAction0x62(char*);
int __ftol(void);
OBJECT_INSTANCE* gm_QueryEntities(int, ...);
OBJECT_INSTANCE* gm_NextEntityQueryMatch(void);
ENTITY_TABLE_ENTRY* gm_GetEntityTableEntry(char*);
void he_FreeAction(char*);
void cm_RequestMoveCredits(int, int, unsigned char, int);
int gm_GetMsgField(int, int*);

/* ADDRESS: GOLDTL 0x0056ee80 */
/* ADDRESS: GOLDDETL 0x00554e40 */
void he_RunRaubzug(char* actionRecord)
{
	char msg[0x400];
	char str[0x100];
	char buf[0x200];
	char gestik[3][0x40];
	int req[4];
	int count;
	BUILDING_RECORD* rec1;
	int q;
	int h;
	int row;
	int val;
	int ent;
	int i;
	int cnt;

	;
	memcpy(gestik[0], str_gestik_mit_faust_droh, 0x16);
	memset(gestik[0] + 0x16, 0, 0x2a);
	memcpy(gestik[1], str_gestikg_herranwinken, 0x15);
	memset(gestik[1] + 0x15, 0, 0x2b);
	i = 0;
	cnt = 0;
	memcpy(gestik[2], str_spezial_meckern, 0x10);
	memset(gestik[2] + 0x10, 0, 0x30);

	switch (((HE_ACTION_RECORD*) actionRecord)->action_state) {
	case 0: {
		ENTITY_SLOT* e;

		rec1 = gm_StartFilteredEntitySearch(1, 1, ((HE_ACTION_RECORD*) actionRecord)->f_ac.s32);
		if (!rec1) {
			goto tail;
		}
		for (cnt = 0; cnt < 8; cnt++) {
			if (*(int*) (actionRecord + 0x8c + cnt * 4) != -1) {
				e = gm_LookupEntityRecordById(*(int*) (actionRecord + 0x8c + cnt * 4));
				if (e) {
					((void (*)(int, int, int, int))
						 he_AssignActionSlot)((int) rec1, 0, e->entity_index.u16, (int) actionRecord);
					cm_SendCancelCharacterActions(*(int*) (actionRecord + 0x8c + cnt * 4));
					ch_StartMovement(*(int*) (actionRecord + 0x8c + cnt * 4), rec1->entity_id.s32, -1, 0, 1, s_6a6dc4);
				}
			}
		}
		*(pos14_7f4c00*) (actionRecord + 0x52) = gm_GameTime;
		gm_AddTime(actionRecord + 0x52, 0, 4, 0);
		((HE_ACTION_RECORD*) actionRecord)->action_state = 1;
		return;
	}
	case 1: {
		ENTITY_SLOT* e;

		rec1 = gm_StartFilteredEntitySearch(1, 1, ((HE_ACTION_RECORD*) actionRecord)->f_ac.s32);
		for (i = 0; i < 8; i++) {
			if (*(int*) (actionRecord + 0x8c + i * 4) != -1) {
				e = gm_LookupEntityRecordById(*(int*) (actionRecord + 0x8c + i * 4));
				if (e != 0 && e->character_instance.s32 != 0 && gm_IsEntityAtBuilding((int) e, (int) rec1) == 0) {
					*(pos14_7f4c00*) (actionRecord + 0x52) = gm_GameTime;
					gm_AddTime(actionRecord + 0x52, 0, 4, 0);
					return;
				}
			}
		}
		*(pos14_7f4c00*) (actionRecord + 0x52) = gm_GameTime;
		gm_AddTime(actionRecord + 0x52, 0, 0, 1);
		((HE_ACTION_RECORD*) actionRecord)->action_state = 2;
		return;
	}
	case 2: {
		ENTITY_SLOT* e;

		rec1 = gm_StartFilteredEntitySearch(1, 1, ((HE_ACTION_RECORD*) actionRecord)->f_ac.s32);
		if (rec1) {
			row = rec1->slot_index.u16;
			row = ((int) &((ENTITY_RECORD*) gm_EntitySlotTable)[row]);
			req[0] = (int) rec1;
			req[1] = 0x451c4000;
			req[2] = (int) actionRecord;
			req[3] = 0;
			if (he_DetectNearbyPatrolAction(req) != 0) {
				h = req[3];
				((HE_ACTION_RECORD*) actionRecord)->f_b4.s32 = gm_TryRecordCrime(
					0x17,
					1,
					*(int*) ((char*) &((ENTITY_RECORD*) gm_EntitySlotTable)[((HE_ACTION_RECORD*) actionRecord)->house] +
							 4),
					*(int*) (row + 4),
					rec1->entity_id.s32
				);
				((HE_ACTION_RECORD*) actionRecord)->f_b8 = *(int*) (h + 4);
				((HE_ACTION_RECORD*) actionRecord)->f_bc = *(int*) (h + 0xb0);
				((HE_ACTION_RECORD*) actionRecord)->action_state = 3;
				*(pos14_7f4c00*) (actionRecord + 0x52) = gm_GameTime;
				return;
			}
		}
		for (cnt = 0; cnt < 8; cnt++) {
			if (*(int*) (actionRecord + 0x8c + cnt * 4) != -1) {
				e = gm_LookupEntityRecordById(*(int*) (actionRecord + 0x8c + cnt * 4));
				if (e != 0) {
					((void (*)(int, int, int, int))
						 he_AssignActionSlot)((int) rec1, 0, e->entity_index.u16, (int) actionRecord);
					cm_SendCancelCharacterActions(*(int*) (actionRecord + 0x8c + cnt * 4));
					ch_StartMovement(*(int*) (actionRecord + 0x8c + cnt * 4), rec1->entity_id.s32, -1, 0, 0, s_6a6dc4);
					cm_RequestPlayAnimation(*(int*) (actionRecord + 0x8c + cnt * 4), gestik[gm_RandomMod(3)], 1);
				}
			}
		}
		((HE_ACTION_RECORD*) actionRecord)->action_state = 5;
		*(pos14_7f4c00*) (actionRecord + 0x52) = gm_GameTime;
		gm_AddTime(actionRecord + 0x52, 0, 0xf, 0);
		return;
	}
	case 3: {
		ENTITY_SLOT* e;

		if (((HE_ACTION_RECORD*) actionRecord)->f_b4.s32 != -1 &&
			cm_GetCommandStatus(((HE_ACTION_RECORD*) actionRecord)->f_b4.s32) == 0) {
			return;
		}
		rec1 = gm_StartFilteredEntitySearch(1, 1, ((HE_ACTION_RECORD*) actionRecord)->f_ac.s32);
		q = (int) he_StartHandlungSearch(1, 1, ((HE_ACTION_RECORD*) actionRecord)->f_b8);
		if (rec1 && q && *(int*) (q + 0xd4) == ((HE_ACTION_RECORD*) actionRecord)->serial &&
			((HE_ACTION_RECORD*) actionRecord)->f_b4.s32 != -1) {
			e = gm_LookupEntityRecordById(((HE_ACTION_RECORD*) actionRecord)->f_b8);
			h = (int) cm_GetCommandResult(((HE_ACTION_RECORD*) actionRecord)->f_b4.s32);
			if (e != 0 && h != 0) {
				cm_RequestLinkEvidence(*(int*) h, e->entity_id.s32);
			}
			((HE_ACTION_RECORD*) actionRecord)->action_state = 4;
			gm_AddTime(actionRecord + 0x52, 0, 10, 0);
			return;
		}
		((HE_ACTION_RECORD*) actionRecord)->action_state = -1;
		return;
	}
	case 4: {
		ENTITY_SLOT* e;

		q = (int) he_StartHandlungSearch(1, 1, ((HE_ACTION_RECORD*) actionRecord)->f_b8);
		if (!q) {
			((HE_ACTION_RECORD*) actionRecord)->action_state = -1;
			return;
		}
		if (*(int*) (q + 0xd4) == ((HE_ACTION_RECORD*) actionRecord)->serial) {
			gm_AddTime(actionRecord + 0x52, 0, 6, 0);
			return;
		}
		rec1 = gm_StartFilteredEntitySearch(1, 1, ((HE_ACTION_RECORD*) actionRecord)->f_ac.s32);
		if (rec1) {
			ent = (int) gm_LookupEntityRecordById(
				*(int*) ((char*) &((ENTITY_RECORD*) gm_EntitySlotTable)[((HE_ACTION_RECORD*) actionRecord)->house] + 4)
			);
			row = *(unsigned short*) (q + 8);
			row = ((int) &((ENTITY_RECORD*) gm_EntitySlotTable)[row]);
			if (row != 0 && ent != 0) {
				val = gm_ConvertUnitsToAmount(gm_RandomMod(200) + 0x226, gm_ActiveTownIndex);
				io_FormatTextBuffer(buf, 0x19ea, rec1, val, *(unsigned short*) row);
				he_PostEntityMessage(*(int*) (ent + 4), *(int*) (ent + 4), buf, 1, 0x5f0, s_6a6a60);
				io_FormatTextBuffer(buf, 0x19eb, rec1, val);
				he_PostEntityMessage(*(int*) (row + 4), *(int*) (row + 4), buf, 1, 0x5f0, str_NACHRICHTEN_HS_77);
				cm_RequestTransferCurrencyNoKill(*(int*) (row + 4), *(int*) (ent + 4), gm_ActiveTownIndex, val);
			}
			q = (int) gm_StartFilteredEntitySearch(1, 1, ((HE_ACTION_RECORD*) actionRecord)->f_bc);
			if (q != 0) {
				cm_BeginPacketFieldDelta(q, *(int*) (q + 1));
				cm_AppendPacketFieldValue(4, 1, 0x65, &val);
				cm_RequestChangeAttribute();
			}
		}
		for (cnt = 0; cnt < 8; cnt++) {
			if (*(int*) (actionRecord + 0x8c + cnt * 4) != -1) {
				e = gm_LookupEntityRecordById(*(int*) (actionRecord + 0x8c + cnt * 4));
				if (e != 0) {
					((float (*)(unsigned short, int))
						 gm_ApplyEntityHealthDelta)(*(unsigned short*) e, 0xffffff9c - gm_RandomMod(100));
				}
			}
		}
		rec1 = gm_StartFilteredEntitySearch(1, 1, ((HE_ACTION_RECORD*) actionRecord)->f_b0);
		if (!rec1) {
			goto tail;
		}
		q = (int) gm_SetupEntityQuery((char*) rec1);
		for (i = 0; i < 8; i++) {
			if (*(int*) (actionRecord + 0x8c + i * 4) != -1) {
				cm_SendCancelCharacterActions(*(int*) (actionRecord + 0x8c + i * 4));
				ch_StartMovement(
					*(int*) (actionRecord + 0x8c + i * 4),
					rec1->entity_id.s32,
					*(int*) (q + 2),
					0,
					0,
					s_6a6a40
				);
			}
		}
		he_FreeAction(actionRecord);
		return;
	}
	case 5: {
		ENTITY_SLOT* e;

		rec1 = gm_StartFilteredEntitySearch(1, 1, ((HE_ACTION_RECORD*) actionRecord)->f_ac.s32);
		ent = (int) gm_LookupEntityRecordById(
			*(int*) ((char*) &((ENTITY_RECORD*) gm_EntitySlotTable)[((HE_ACTION_RECORD*) actionRecord)->house] + 4)
		);
		if (!rec1 || !ent) {
			((HE_ACTION_RECORD*) actionRecord)->action_state = 0xfffffffe;
			return;
		}
		row = rec1->slot_index.u16;
		row = ((int) &((ENTITY_RECORD*) gm_EntitySlotTable)[row]);
		h = (int) gm_StartFilteredEntitySearch(1, 1, ((HE_ACTION_RECORD*) actionRecord)->f_b0);
		if (h != 0) {
			q = (int) gm_SetupEntityQuery((char*) h);
			val = *(int*) (h + 0x5d);
			i = (int) gm_QueryEntities(val, 2, 6, 0, 0x116);
			count = 0;
			for (cnt = 0; cnt < 8; cnt++) {
				if (*(int*) (actionRecord + 0x8c + cnt * 4) != -1) {
					e = gm_LookupEntityRecordById(*(int*) (actionRecord + 0x8c + cnt * 4));
					if (e != 0) {
						cm_SendCancelCharacterActions(*(int*) (actionRecord + 0x8c + cnt * 4));
						ch_StartMovement(
							*(int*) (actionRecord + 0x8c + cnt * 4),
							*(int*) (h + 1),
							*(int*) (q + 2),
							0,
							0,
							s_6a6dc4
						);
						count++;
						gm_GetScaledEntitySkill((char*) e, 2);
						((void (*)(int, int, int, int)) he_AssignActionSlot)(h, 0, *(unsigned short*) e, 0);
					}
				}
			}
			cnt = 1;
			gm_TryRecordCrime(
				0x17,
				1,
				*(int*) ((char*) &((ENTITY_RECORD*) gm_EntitySlotTable)[((HE_ACTION_RECORD*) actionRecord)->house] + 4),
				*(int*) (row + 4),
				*(int*) (h + 1)
			);
		}
		else {
			cnt = 0;
		}
		if (he_HasNoActiveAction0x62((char*) row) == 0 || cnt == 0) {
			goto search_action_target;
		}
		msg[0] = str_empty[0];
		memset(msg + 1, 0, 0x3ff);
		rec1 = gm_StartFilteredEntitySearch(1, 1, ((HE_ACTION_RECORD*) actionRecord)->f_ac.s32);
		h = (int) gm_QueryEntities(rec1->object_list_head.s32, 2, 6, 0, 0x2a);
		gm_EvalEntityInventoryValue((char*) rec1, req);
		val = (*req * 0.35);
		io_FormatTextBuffer(str, (int) str_Z_T_A, val);
		strcat(msg, str);
		cm_RequestMoveCredits(*(int*) (ent + 4), *(int*) (row + 4), gm_ActiveTownIndex, val);
		cm_BeginPacketFieldDelta((int) rec1, rec1->entity_id.s32);
		cm_AppendPacketFieldValue(4, 1, 0x69, &val);
		cm_RequestChangeAttribute();
		if (h != 0) {
			if (i != 0) {
				q = (int) gm_QueryEntities(*(int*) (h + 0x14), 1, 5);
				while (q != 0) {
					if (gm_RandomMod(100) > 0x32) {
						cnt = gm_GetMsgField(h, (int*) q);
						cnt = ((double) cnt * ((double) count * 0.1));
						if (cnt < 1) {
							cnt = 1;
						}
						sprintf(str, s_68be9c, cnt, *(int*) (*(unsigned short*) q * 8 + (int) d2_ObjektNameTable));
						strcat(msg, str);
						cm_SendSellObjekt(
							*(int*) (i + 2),
							*(int*) (h + 2),
							*(unsigned short*) q,
							cnt,
							gm_ActiveTownIndex,
							0
						);
						val = ((double) gm_GetSeasonPrice(*(unsigned short*) q, gm_ActiveTownIndex) * cnt + val);
					}
					q = (int) gm_NextEntityQueryMatch();
				}
			}
			else {
				memcpy(msg, str_Leider_besitzt_Ihr_keinen_Lagerraum_und_mues, 0x4c);
			}
		}
		q = (int) gm_GetEntityTableEntry((char*) ent);
		if (q != 0) {
			*(int*) (q + 0x14) = *(int*) (q + 0x14) + val;
		}
		if (*(char*) (ent + 2) == 6 || *(char*) (ent + 2) == 7) {
			io_FormatTextBuffer(buf, 0x1a85, *(unsigned short*) row, rec1);
			strcat(msg, buf);
			he_MessageBoxQuickjump(
				*(int*) (ent + 4),
				*(int*) (ent + 4),
				msg,
				1,
				0x5f0,
				rec1->entity_id.s32,
				-1,
				0,
				str_empty
			);
		}
		if (*(char*) (row + 2) == 6 || *(char*) (row + 2) == 7) {
			io_FormatTextBuffer(buf, 0x1a86, rec1, val);
			he_MessageBoxQuickjump(
				*(int*) (row + 4),
				*(int*) (row + 4),
				buf,
				0,
				0x5f0,
				rec1->entity_id.s32,
				-1,
				0,
				str_empty
			);
			he_FreeAction(actionRecord);
			return;
		}
		goto tail;
	search_action_target:
		rec1 = gm_StartFilteredEntitySearch(1, 1, ((HE_ACTION_RECORD*) actionRecord)->f_ac.s32);
		if (!rec1) {
			goto tail;
		}
		if (*(char*) (ent + 2) == 6 || *(char*) (ent + 2) == 7) {
			io_FormatTextBuffer(buf, 0x19e7, *(unsigned short*) row, rec1, 0x19c1);
			he_MessageBoxQuickjump(
				*(int*) (ent + 4),
				*(int*) (ent + 4),
				buf,
				1,
				0x5f0,
				rec1->entity_id.s32,
				-1,
				0,
				str_empty
			);
		}
		if (*(char*) (row + 2) == 6 || *(char*) (row + 2) == 7) {
			io_FormatTextBuffer(buf, 0x19e9, rec1);
			he_MessageBoxQuickjump(*(int*) (row + 4), *(int*) (row + 4), buf, 1, 0x5f0, rec1->entity_id.s32, -1, 0, 0);
			he_FreeAction(actionRecord);
			return;
		}
		goto tail;
	}
	case -2:
	case -1: {
		ENTITY_SLOT* e;

		h = (int) gm_StartFilteredEntitySearch(1, 1, ((HE_ACTION_RECORD*) actionRecord)->f_b0);
		if (h != 0) {
			q = (int) gm_SetupEntityQuery((char*) h);
		}
		for (i = 0; i < 8; i++) {
			if (*(int*) (actionRecord + 0x8c + i * 4) != -1) {
				e = gm_LookupEntityRecordById(*(int*) (actionRecord + 0x8c + i * 4));
				if (e != 0) {
					cm_SendCancelCharacterActions(*(int*) (actionRecord + 0x8c + i * 4));
					if (h != 0 && q != 0) {
						ch_StartMovement(
							*(int*) (actionRecord + 0x8c + i * 4),
							*(int*) (h + 1),
							*(int*) (q + 2),
							0,
							0,
							s_6a6dc4
						);
					}
					else {
						ch_StartMovement(*(int*) (actionRecord + 0x8c + i * 4), -1, -1, 0, 0, s_6a6dc4);
					};
					((void (*)(int, int, int, int)) he_AssignActionSlot)(0, 0, *(unsigned short*) e, 0);
				}
			}
		}
		break;
	}
	default:
		return;
	}
tail:
	he_FreeAction(actionRecord);
}
