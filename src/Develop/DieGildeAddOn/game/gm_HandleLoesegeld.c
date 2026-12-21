#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/DieGildeAddOn/game/he_action_record.h"
extern char gm_GameTime[];
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/game/he_action.h"
extern char* cm_PacketDeltaBase;

ENTITY_SLOT* gm_LookupEntityRecordById(int);
int gm_CompareGameTime(void* first_time, void* second_time);
int d2_CreateActionPopupSlot(char*, int, int, char*, int);
void d2_SetForm(int, int);
int io_AppendText(char*, ...);
int gm_StartFilteredEntitySearch(int, int, int);
void io_FormatTextBuffer(char*, int, ...);
void he_PostEntityMessage(int, int, int, char*, int, int);
void he_MessageBoxQuickjump(int, int, char*, int, int, int, int, int, int);
void cm_BeginPacketFieldDelta(char*, int);
void cm_AppendPacketFieldDelta(int, int, int, void*);
void cm_AppendPacketFieldValue(int, int, int, void*);
void cm_RequestChangeAttribute(void);
int cm_RequestTransferCurrencyNoKill(int, int, char, int);
int ch_StartMovement(int, int, int, int, int, char*);
int cm_SendBlockCharacter(int, int, int);
int gm_GetEntityTableEntry(char*);
int cm_SendSetHE(int, void*);
void he_FreeAction(char*);
int he_fn_Handlung(void);
int he_StartHandlungSearch(int, int, int);
int gm_RandomMod(int);

#ifdef REBREW_GOLD
#define LOESEGELD_PAY_ACTION 0
#else
#define LOESEGELD_PAY_ACTION 2
#endif

/* ADDRESS: GOLD 0x00561760 */
/* ADDRESS: GOLDTL 0x00569a90 */
/* ADDRESS: GOLDDETL 0x0054fad0 */
/* ADDRESS: GOLDDE 0x005614c0 */
void gm_HandleLoesegeld(char* action)
{
	ENTITY_SLOT* hostage;
	ENTITY_SLOT* ransom_payer;
	int home_target_and_clear_value[3];
	char notice_text[0x200];
	int building_or_hostage_action;
	int payer_entry_or_id;

	hostage = gm_LookupEntityRecordById(((HE_ACTION_RECORD*) action)->f_ac.s32);
	ransom_payer = gm_LookupEntityRecordById(((HE_ACTION_RECORD*) action)->f_b0);
	if (hostage != 0 && ransom_payer != 0) {
		if (hostage->entity_state.c != 6 && hostage->entity_state.c != 7) {
			if (((HE_ACTION_RECORD*) action)->action_state == 0 || ((HE_ACTION_RECORD*) action)->action_state == 2) {
				if (gm_CompareGameTime(action + 0x52, (char*) &gm_GameTime) > 0) {
					return;
				}
				((HE_ACTION_RECORD*) action)->action_state = 2;
			}
		}
		switch (((HE_ACTION_RECORD*) action)->action_state) {
		case 0:
			d2_CreateActionPopupSlot(action, 0, 0, "locations\\diebesgilde\\Diebesgilde_Loesegeld_Msg", 0x5ec);
			d2_SetForm(*(int*) (*(int*) (action + 0x74) + 8), 0);
			io_AppendText((char*) (0x19cb), ((HE_ACTION_RECORD*) action)->f_b4.s32);
			(((HE_ACTION_RECORD*) action)->action_state)++;
			return;
		case 1:
			if (he_ActivePromptActorId != *(int*) (*(int*) (action + 0x74) + 8)) {
				return;
			}
			if (d2_DialogButtonAction == -1) {
				return;
			}
			if (d2_DialogButtonAction == LOESEGELD_PAY_ACTION) {
				home_target_and_clear_value[2] = -1;
				building_or_hostage_action = gm_StartFilteredEntitySearch(1, 1, ((HE_ACTION_RECORD*) action)->f_10);
				io_FormatTextBuffer(
					notice_text,
					0x19d4,
					hostage->entity_index.u16,
					((HE_ACTION_RECORD*) action)->f_b4.s32,
					hostage->entity_index.u16
				);
				he_PostEntityMessage(
					ransom_payer->entity_id.s32,
					ransom_payer->entity_id.s32,
					(int) notice_text,
					0,
					0x5fa,
					0
				);
				if (building_or_hostage_action != 0) {
					cm_BeginPacketFieldDelta(
						(char*) building_or_hostage_action,
						*(int*) (building_or_hostage_action + 1)
					);
					cm_AppendPacketFieldDelta(
						4,
						1,
						(building_or_hostage_action - (int) cm_PacketDeltaBase) + 0x65,
						&home_target_and_clear_value[2]
					);
					cm_RequestChangeAttribute();
				}
				cm_SendBlockCharacter(hostage->entity_id.s32, -(int) hostage->f_1b1.u8, 0);
				cm_RequestTransferCurrencyNoKill(
					ransom_payer->entity_id.s32,
					hostage->entity_id.s32,
					gm_ActiveTownIndex,
					((HE_ACTION_RECORD*) action)->f_b4.s32
				);
				if (hostage->character_instance.s32 != 0 && he_GetEntityHomeTarget(
																(char*) hostage,
																&home_target_and_clear_value[1],
																&home_target_and_clear_value[0],
																0
															) != 0) {
					ch_StartMovement(
						hostage->entity_id.s32,
						home_target_and_clear_value[1],
						home_target_and_clear_value[0],
						0,
						0,
						"L\xf6segeld"
					);
				}
				if (building_or_hostage_action != 0) {
					payer_entry_or_id = gm_GetEntityTableEntry((char*) ransom_payer);
					cm_BeginPacketFieldDelta(
						(char*) building_or_hostage_action,
						*(int*) (building_or_hostage_action + 1)
					);
					cm_AppendPacketFieldValue(4, 1, 0x69, (action + 0xb4));
					cm_RequestChangeAttribute();
					if (payer_entry_or_id != 0) {
						*(int*) (payer_entry_or_id + 0x20) += ((HE_ACTION_RECORD*) action)->f_b4.s32;
					}
					*(int*) (building_or_hostage_action + 0x4d) += ((HE_ACTION_RECORD*) action)->f_b4.s32;
				}
				((HE_ACTION_RECORD*) action)->action_state = 3;
				goto done_case1;
			}
			if (d2_DialogButtonAction == 1) {
				building_or_hostage_action = gm_StartFilteredEntitySearch(1, 1, ((HE_ACTION_RECORD*) action)->f_10);
				if (building_or_hostage_action == 0) {
					break;
				}
				io_FormatTextBuffer(notice_text, 0x19d5, hostage->entity_index.u16);
				payer_entry_or_id = ransom_payer->entity_id.s32;
				he_MessageBoxQuickjump(
					payer_entry_or_id,
					payer_entry_or_id,
					notice_text,
					0,
					0x5f0,
					*(int*) (building_or_hostage_action + 1),
					-1,
					0,
					0
				);
			}
		done_case1:
			((HE_ACTION_RECORD*) action)->action_state = -1;
			return;
		case 2:
			if ((unsigned short) gm_RandomMod(100) > 0x14) {
				home_target_and_clear_value[1] = -1;
				building_or_hostage_action = gm_StartFilteredEntitySearch(1, 1, ((HE_ACTION_RECORD*) action)->f_10);
				if (building_or_hostage_action == 0) {
					break;
				}
				io_FormatTextBuffer(
					notice_text,
					0x19d4,
					hostage->entity_index.u16,
					((HE_ACTION_RECORD*) action)->f_b4.s32,
					hostage->entity_index.u16
				);
				he_PostEntityMessage(
					ransom_payer->entity_id.s32,
					((HE_ACTION_RECORD*) action)->f_10,
					(int) notice_text,
					0,
					0x5fa,
					0
				);
				cm_BeginPacketFieldDelta((char*) building_or_hostage_action, *(int*) (building_or_hostage_action + 1));
				cm_AppendPacketFieldDelta(
					4,
					1,
					(building_or_hostage_action - (int) cm_PacketDeltaBase) + 0x65,
					&home_target_and_clear_value[1]
				);
				cm_RequestChangeAttribute();
				cm_SendBlockCharacter(hostage->entity_id.s32, -(int) hostage->f_1b1.u8, 0);
				cm_RequestTransferCurrencyNoKill(
					ransom_payer->entity_id.s32,
					hostage->entity_id.s32,
					gm_ActiveTownIndex,
					((HE_ACTION_RECORD*) action)->f_b4.s32
				);
				if (hostage->character_instance.s32 != 0 && he_GetEntityHomeTarget(
																(char*) hostage,
																&home_target_and_clear_value[2],
																&home_target_and_clear_value[0],
																0
															) != 0) {
					ch_StartMovement(
						hostage->entity_id.s32,
						home_target_and_clear_value[2],
						home_target_and_clear_value[0],
						0,
						0,
						"L\xf6segeld"
					);
				}
				cm_BeginPacketFieldDelta((char*) building_or_hostage_action, *(int*) (building_or_hostage_action + 1));
				cm_AppendPacketFieldValue(4, 1, 0x69, (action + 0xb4));
				cm_RequestChangeAttribute();
				payer_entry_or_id = gm_GetEntityTableEntry((char*) ransom_payer);
				if (payer_entry_or_id != 0) {
					*(int*) (payer_entry_or_id + 0x20) += ((HE_ACTION_RECORD*) action)->f_b4.s32;
				}
				*(int*) (building_or_hostage_action + 0x4d) += ((HE_ACTION_RECORD*) action)->f_b4.s32;
				((HE_ACTION_RECORD*) action)->action_state = 3;
				return;
			}
			io_FormatTextBuffer(notice_text, 0x19d5, hostage->entity_index.u16);
			payer_entry_or_id = ransom_payer->entity_id.s32;
			he_PostEntityMessage(payer_entry_or_id, payer_entry_or_id, (int) notice_text, 0, 0x5fb, 0);
			he_FreeAction(action);
			return;
		case 3:
			building_or_hostage_action = he_StartHandlungSearch(1, 0, 0x3d);
			if (building_or_hostage_action != 0) {
				while (*(int*) (building_or_hostage_action + 0xac) != ((HE_ACTION_RECORD*) action)->f_ac.s32) {
					building_or_hostage_action = he_fn_Handlung();
					if (building_or_hostage_action != 0) {
						continue;
					}
					he_FreeAction(action);
					return;
				}
				((HE_ACTION_RECORD*) action)->pending_command_id = cm_SendSetHE(-1, action);
			}
			break;
		case -2:
		case -1:
			break;
		default:
			return;
		}
	}
	he_FreeAction(action);
}
