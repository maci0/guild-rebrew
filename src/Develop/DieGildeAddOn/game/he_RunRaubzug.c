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
int cm_SendSellObjekt(int, int, int, int, unsigned char, int);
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
/* ADDRESS: GOLDDE 0x00566830 */
void he_RunRaubzug(char* actionRecord)
{
	char nachricht_buf[0x400];
	char namen_buf[0x100];
	char text_buf[0x200];
	char gestik_buf[3][0x40];
	int anforderung[4];
	int anzahl;
	BUILDING_RECORD* rec1;
	int anfrage;
	int skript_hnd;
	int zeile;
	int wert;
	int entity_id;
	int i;
	int treffer_zahl;

	;
	memcpy(gestik_buf[0], str_gestik_mit_faust_droh, 0x16);
	memset(gestik_buf[0] + 0x16, 0, 0x2a);
	memcpy(gestik_buf[1], str_gestikg_herranwinken, 0x15);
	memset(gestik_buf[1] + 0x15, 0, 0x2b);
	i = 0;
	treffer_zahl = 0;
	memcpy(gestik_buf[2], str_spezial_meckern, 0x10);
	memset(gestik_buf[2] + 0x10, 0, 0x30);

	switch (((HE_ACTION_RECORD*) actionRecord)->action_state) {
	case 0: {
		ENTITY_SLOT* raueber;

		rec1 = gm_StartFilteredEntitySearch(1, 1, ((HE_ACTION_RECORD*) actionRecord)->f_ac.s32);
		if (!rec1) {
			goto tail;
		}
		for (treffer_zahl = 0; treffer_zahl < 8; treffer_zahl++) {
			if (*(int*) (actionRecord + 0x8c + treffer_zahl * 4) != -1) {
				raueber = gm_LookupEntityRecordById(*(int*) (actionRecord + 0x8c + treffer_zahl * 4));
				if (raueber) {
					((void (*)(int, int, int, int))
						 he_AssignActionSlot)((int) rec1, 0, raueber->entity_index.u16, (int) actionRecord);
					cm_SendCancelCharacterActions(*(int*) (actionRecord + 0x8c + treffer_zahl * 4));
					ch_StartMovement(
						*(int*) (actionRecord + 0x8c + treffer_zahl * 4),
						rec1->entity_id.s32,
						-1,
						0,
						1,
						s_6a6dc4
					);
				}
			}
		}
		*(pos14_7f4c00*) (actionRecord + 0x52) = gm_GameTime;
		gm_AddTime(actionRecord + 0x52, 0, 4, 0);
		((HE_ACTION_RECORD*) actionRecord)->action_state = 1;
		return;
	}
	case 1: {
		ENTITY_SLOT* raueber;

		rec1 = gm_StartFilteredEntitySearch(1, 1, ((HE_ACTION_RECORD*) actionRecord)->f_ac.s32);
		for (i = 0; i < 8; i++) {
			if (*(int*) (actionRecord + 0x8c + i * 4) != -1) {
				raueber = gm_LookupEntityRecordById(*(int*) (actionRecord + 0x8c + i * 4));
				if (raueber != 0 && raueber->character_instance.s32 != 0 &&
					gm_IsEntityAtBuilding((int) raueber, (int) rec1) == 0) {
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
		ENTITY_SLOT* raueber;

		rec1 = gm_StartFilteredEntitySearch(1, 1, ((HE_ACTION_RECORD*) actionRecord)->f_ac.s32);
		if (rec1) {
			zeile = rec1->slot_index.u16;
			zeile = ((int) &((ENTITY_RECORD*) gm_EntitySlotTable)[zeile]);
			anforderung[0] = (int) rec1;
			anforderung[1] = 0x451c4000;
			anforderung[2] = (int) actionRecord;
			anforderung[3] = 0;
			if (he_DetectNearbyPatrolAction(anforderung) != 0) {
				skript_hnd = anforderung[3];
				((HE_ACTION_RECORD*) actionRecord)->f_b4.s32 = gm_TryRecordCrime(
					0x17,
					1,
					*(int*) ((char*) &((ENTITY_RECORD*) gm_EntitySlotTable)[((HE_ACTION_RECORD*) actionRecord)->house] +
							 4),
					*(int*) (zeile + 4),
					rec1->entity_id.s32
				);
				((HE_ACTION_RECORD*) actionRecord)->f_b8 = *(int*) (skript_hnd + 4);
				((HE_ACTION_RECORD*) actionRecord)->f_bc = *(int*) (skript_hnd + 0xb0);
				((HE_ACTION_RECORD*) actionRecord)->action_state = 3;
				*(pos14_7f4c00*) (actionRecord + 0x52) = gm_GameTime;
				return;
			}
		}
		for (treffer_zahl = 0; treffer_zahl < 8; treffer_zahl++) {
			if (*(int*) (actionRecord + 0x8c + treffer_zahl * 4) != -1) {
				raueber = gm_LookupEntityRecordById(*(int*) (actionRecord + 0x8c + treffer_zahl * 4));
				if (raueber != 0) {
					((void (*)(int, int, int, int))
						 he_AssignActionSlot)((int) rec1, 0, raueber->entity_index.u16, (int) actionRecord);
					cm_SendCancelCharacterActions(*(int*) (actionRecord + 0x8c + treffer_zahl * 4));
					ch_StartMovement(
						*(int*) (actionRecord + 0x8c + treffer_zahl * 4),
						rec1->entity_id.s32,
						-1,
						0,
						0,
						s_6a6dc4
					);
					cm_RequestPlayAnimation(
						*(int*) (actionRecord + 0x8c + treffer_zahl * 4),
						(int) gestik_buf[gm_RandomMod(3)],
						1
					);
				}
			}
		}
		((HE_ACTION_RECORD*) actionRecord)->action_state = 5;
		*(pos14_7f4c00*) (actionRecord + 0x52) = gm_GameTime;
		gm_AddTime(actionRecord + 0x52, 0, 0xf, 0);
		return;
	}
	case 3: {
		ENTITY_SLOT* raueber;

		if (((HE_ACTION_RECORD*) actionRecord)->f_b4.s32 != -1 &&
			cm_GetCommandStatus(((HE_ACTION_RECORD*) actionRecord)->f_b4.s32) == 0) {
			return;
		}
		rec1 = gm_StartFilteredEntitySearch(1, 1, ((HE_ACTION_RECORD*) actionRecord)->f_ac.s32);
		anfrage = (int) he_StartHandlungSearch(1, 1, ((HE_ACTION_RECORD*) actionRecord)->f_b8);
		if (rec1 && anfrage && *(int*) (anfrage + 0xd4) == ((HE_ACTION_RECORD*) actionRecord)->serial &&
			((HE_ACTION_RECORD*) actionRecord)->f_b4.s32 != -1) {
			raueber = gm_LookupEntityRecordById(((HE_ACTION_RECORD*) actionRecord)->f_b8);
			skript_hnd = (int) cm_GetCommandResult(((HE_ACTION_RECORD*) actionRecord)->f_b4.s32);
			if (raueber != 0 && skript_hnd != 0) {
				cm_RequestLinkEvidence(*(int*) skript_hnd, raueber->entity_id.s32);
			}
			((HE_ACTION_RECORD*) actionRecord)->action_state = 4;
			gm_AddTime(actionRecord + 0x52, 0, 10, 0);
			return;
		}
		((HE_ACTION_RECORD*) actionRecord)->action_state = -1;
		return;
	}
	case 4: {
		ENTITY_SLOT* raueber;

		anfrage = (int) he_StartHandlungSearch(1, 1, ((HE_ACTION_RECORD*) actionRecord)->f_b8);
		if (!anfrage) {
			((HE_ACTION_RECORD*) actionRecord)->action_state = -1;
			return;
		}
		if (*(int*) (anfrage + 0xd4) == ((HE_ACTION_RECORD*) actionRecord)->serial) {
			gm_AddTime(actionRecord + 0x52, 0, 6, 0);
			return;
		}
		rec1 = gm_StartFilteredEntitySearch(1, 1, ((HE_ACTION_RECORD*) actionRecord)->f_ac.s32);
		if (rec1) {
			entity_id = (int) gm_LookupEntityRecordById(
				*(int*) ((char*) &((ENTITY_RECORD*) gm_EntitySlotTable)[((HE_ACTION_RECORD*) actionRecord)->house] + 4)
			);
			zeile = *(unsigned short*) (anfrage + 8);
			zeile = ((int) &((ENTITY_RECORD*) gm_EntitySlotTable)[zeile]);
			if (zeile != 0 && entity_id != 0) {
				wert = gm_ConvertUnitsToAmount(gm_RandomMod(200) + 0x226, gm_ActiveTownIndex);
				io_FormatTextBuffer(text_buf, 0x19ea, rec1, wert, *(unsigned short*) zeile);
				he_PostEntityMessage(*(int*) (entity_id + 4), *(int*) (entity_id + 4), text_buf, 1, 0x5f0, s_6a6a60);
				io_FormatTextBuffer(text_buf, 0x19eb, rec1, wert);
				he_PostEntityMessage(
					*(int*) (zeile + 4),
					*(int*) (zeile + 4),
					text_buf,
					1,
					0x5f0,
					str_NACHRICHTEN_HS_77
				);
				cm_RequestTransferCurrencyNoKill(
					*(int*) (zeile + 4),
					*(int*) (entity_id + 4),
					gm_ActiveTownIndex,
					wert
				);
			}
			anfrage = (int) gm_StartFilteredEntitySearch(1, 1, ((HE_ACTION_RECORD*) actionRecord)->f_bc);
			if (anfrage != 0) {
				cm_BeginPacketFieldDelta(anfrage, *(int*) (anfrage + 1));
				cm_AppendPacketFieldValue(4, 1, 0x65, &wert);
				cm_RequestChangeAttribute();
			}
		}
		for (treffer_zahl = 0; treffer_zahl < 8; treffer_zahl++) {
			if (*(int*) (actionRecord + 0x8c + treffer_zahl * 4) != -1) {
				raueber = gm_LookupEntityRecordById(*(int*) (actionRecord + 0x8c + treffer_zahl * 4));
				if (raueber != 0) {
					((float (*)(unsigned short, int))
						 gm_ApplyEntityHealthDelta)(*(unsigned short*) raueber, 0xffffff9c - gm_RandomMod(100));
				}
			}
		}
		rec1 = gm_StartFilteredEntitySearch(1, 1, ((HE_ACTION_RECORD*) actionRecord)->f_b0);
		if (!rec1) {
			goto tail;
		}
		anfrage = (int) gm_SetupEntityQuery((char*) rec1);
		for (i = 0; i < 8; i++) {
			if (*(int*) (actionRecord + 0x8c + i * 4) != -1) {
				cm_SendCancelCharacterActions(*(int*) (actionRecord + 0x8c + i * 4));
				ch_StartMovement(
					*(int*) (actionRecord + 0x8c + i * 4),
					rec1->entity_id.s32,
					*(int*) (anfrage + 2),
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
		ENTITY_SLOT* raueber;

		rec1 = gm_StartFilteredEntitySearch(1, 1, ((HE_ACTION_RECORD*) actionRecord)->f_ac.s32);
		entity_id = (int) gm_LookupEntityRecordById(
			*(int*) ((char*) &((ENTITY_RECORD*) gm_EntitySlotTable)[((HE_ACTION_RECORD*) actionRecord)->house] + 4)
		);
		if (!rec1 || !entity_id) {
			((HE_ACTION_RECORD*) actionRecord)->action_state = 0xfffffffe;
			return;
		}
		zeile = rec1->slot_index.u16;
		zeile = ((int) &((ENTITY_RECORD*) gm_EntitySlotTable)[zeile]);
		skript_hnd = (int) gm_StartFilteredEntitySearch(1, 1, ((HE_ACTION_RECORD*) actionRecord)->f_b0);
		if (skript_hnd != 0) {
			anfrage = (int) gm_SetupEntityQuery((char*) skript_hnd);
			wert = *(int*) (skript_hnd + 0x5d);
			i = (int) gm_QueryEntities(wert, 2, 6, 0, 0x116);
			anzahl = 0;
			for (treffer_zahl = 0; treffer_zahl < 8; treffer_zahl++) {
				if (*(int*) (actionRecord + 0x8c + treffer_zahl * 4) != -1) {
					raueber = gm_LookupEntityRecordById(*(int*) (actionRecord + 0x8c + treffer_zahl * 4));
					if (raueber != 0) {
						cm_SendCancelCharacterActions(*(int*) (actionRecord + 0x8c + treffer_zahl * 4));
						ch_StartMovement(
							*(int*) (actionRecord + 0x8c + treffer_zahl * 4),
							*(int*) (skript_hnd + 1),
							*(int*) (anfrage + 2),
							0,
							0,
							s_6a6dc4
						);
						anzahl++;
						gm_GetScaledEntitySkill((char*) raueber, 2);
						((void (*)(int, int, int, int))
							 he_AssignActionSlot)(skript_hnd, 0, *(unsigned short*) raueber, 0);
					}
				}
			}
			treffer_zahl = 1;
			gm_TryRecordCrime(
				0x17,
				1,
				*(int*) ((char*) &((ENTITY_RECORD*) gm_EntitySlotTable)[((HE_ACTION_RECORD*) actionRecord)->house] + 4),
				*(int*) (zeile + 4),
				rec1->entity_id.s32
			);
		}
		else {
			treffer_zahl = 0;
		}
		if (he_HasNoActiveAction0x62((char*) rec1) == 0 || treffer_zahl == 0) {
			goto search_action_target;
		}
		nachricht_buf[0] = str_empty[0];
		memset(nachricht_buf + 1, 0, 0x3ff);
		rec1 = gm_StartFilteredEntitySearch(1, 1, ((HE_ACTION_RECORD*) actionRecord)->f_ac.s32);
		anfrage = (int) gm_QueryEntities(rec1->object_list_head.s32, 2, 6, 0, 0x2a);
		gm_EvalEntityInventoryValue((char*) rec1, anforderung);
		wert = (*anforderung * 0.35);
		io_FormatTextBuffer(namen_buf, (int) str_Z_T_A, wert);
		strcat(nachricht_buf, namen_buf);
		cm_RequestMoveCredits(*(int*) (entity_id + 4), *(int*) (zeile + 4), gm_ActiveTownIndex, wert);
		cm_BeginPacketFieldDelta(skript_hnd, *(int*) (skript_hnd + 1));
		cm_AppendPacketFieldValue(4, 1, 0x69, &wert);
		cm_RequestChangeAttribute();
		if (anfrage != 0) {
			if (i != 0) {
				skript_hnd = (int) gm_QueryEntities(*(int*) (anfrage + 0x14), 1, 5);
				while (skript_hnd != 0) {
					if (gm_RandomMod(100) > 0x32) {
						treffer_zahl = gm_GetMsgField(anfrage, (int*) skript_hnd);
						treffer_zahl = ((double) treffer_zahl * ((double) anzahl * 0.1));
						if (treffer_zahl < 1) {
							treffer_zahl = 1;
						}
						sprintf(
							namen_buf,
							s_68be9c,
							treffer_zahl,
							*(int*) (*(unsigned short*) skript_hnd * 8 + (int) d2_ObjektNameTable)
						);
						strcat(nachricht_buf, namen_buf);
						cm_SendSellObjekt(
							*(int*) (i + 2),
							*(int*) (anfrage + 2),
							*(unsigned short*) skript_hnd,
							treffer_zahl,
							gm_ActiveTownIndex,
							0
						);
						wert =
							((double) gm_GetSeasonPrice(*(unsigned short*) skript_hnd, gm_ActiveTownIndex) *
								 treffer_zahl +
							 wert);
					}
					skript_hnd = (int) gm_NextEntityQueryMatch();
				}
			}
			else {
				memcpy(nachricht_buf, str_Leider_besitzt_Ihr_keinen_Lagerraum_und_mues, 0x4c);
			}
		}
		anfrage = (int) gm_GetEntityTableEntry((char*) entity_id);
		if (anfrage != 0) {
			*(int*) (anfrage + 0x14) = *(int*) (anfrage + 0x14) + wert;
		}
		if (*(char*) (entity_id + 2) == 6 || *(char*) (entity_id + 2) == 7) {
			io_FormatTextBuffer(text_buf, 0x1a85, *(unsigned short*) zeile, rec1);
			strcat(text_buf, nachricht_buf);
			he_MessageBoxQuickjump(
				*(int*) (entity_id + 4),
				*(int*) (entity_id + 4),
				text_buf,
				1,
				0x5f0,
				rec1->entity_id.s32,
				-1,
				0,
				str_empty
			);
		}
		if (*(char*) (zeile + 2) == 6 || *(char*) (zeile + 2) == 7) {
			io_FormatTextBuffer(text_buf, 0x1a86, rec1, wert);
			he_MessageBoxQuickjump(
				*(int*) (zeile + 4),
				*(int*) (zeile + 4),
				text_buf,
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
		if (*(char*) (entity_id + 2) == 6 || *(char*) (entity_id + 2) == 7) {
			io_FormatTextBuffer(text_buf, 0x19e7, *(unsigned short*) zeile, rec1, 0x19c1);
			he_MessageBoxQuickjump(
				*(int*) (entity_id + 4),
				*(int*) (entity_id + 4),
				text_buf,
				1,
				0x5f0,
				rec1->entity_id.s32,
				-1,
				0,
				str_empty
			);
		}
		if (*(char*) (zeile + 2) == 6 || *(char*) (zeile + 2) == 7) {
			io_FormatTextBuffer(text_buf, 0x19e9, rec1);
			he_MessageBoxQuickjump(
				*(int*) (zeile + 4),
				*(int*) (zeile + 4),
				text_buf,
				1,
				0x5f0,
				rec1->entity_id.s32,
				-1,
				0,
				0
			);
			he_FreeAction(actionRecord);
			return;
		}
		goto tail;
	}
	case -2:
	case -1: {
		ENTITY_SLOT* raueber;

		skript_hnd = (int) gm_StartFilteredEntitySearch(1, 1, ((HE_ACTION_RECORD*) actionRecord)->f_b0);
		if (skript_hnd != 0) {
			anfrage = (int) gm_SetupEntityQuery((char*) skript_hnd);
		}
		for (i = 0; i < 8; i++) {
			if (*(int*) (actionRecord + 0x8c + i * 4) != -1) {
				raueber = gm_LookupEntityRecordById(*(int*) (actionRecord + 0x8c + i * 4));
				if (raueber != 0) {
					cm_SendCancelCharacterActions(*(int*) (actionRecord + 0x8c + i * 4));
					if (skript_hnd != 0 && anfrage != 0) {
						ch_StartMovement(
							*(int*) (actionRecord + 0x8c + i * 4),
							*(int*) (skript_hnd + 1),
							*(int*) (anfrage + 2),
							0,
							0,
							s_6a6dc4
						);
					}
					else {
						ch_StartMovement(*(int*) (actionRecord + 0x8c + i * 4), -1, -1, 0, 0, s_6a6dc4);
					};
					((void (*)(int, int, int, int)) he_AssignActionSlot)(0, 0, *(unsigned short*) raueber, 0);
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
