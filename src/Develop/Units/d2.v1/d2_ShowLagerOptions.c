extern char* txt_TextEntries[];
extern void d2_ShowLagerOptions(unsigned char* buildingRecord, int ownerEntityId);
#if defined(REBREW_GOLD)
extern unsigned short gm_GameTimeHour;
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/game/object_instance.h"
/* Reconstructed from native disassembly; stack slots bound to the native frame offsets. */

#include "Develop/DieGildeAddOn/game/building_record.h"
#include "Develop/Units/d2.v1/d2_gui.h"

#include <math.h>
extern char str_Handel_Handel_Lageroptionen[28];

int d2_SetControlText();
int d2_LoadForm();
int d2_CenterDialogWindows();
int d2_DestroyForm();
int d2_SetSlotVisibility();
int d2_SetElementEnabled();
int d2_SetForm();
int d2_SetOverlayAnimation();
int cm_GetCommandStatus();
int cm_RequestMoveCredits();
int cm_SendCopyEntityData();
int gm_QueryEntities();
int gm_GetEntityTableEntry();
int gm_SumQueryEntryValues();
int io_AppendText(char*, ...);
int io_FormatTextBuffer();
int d2_CheckOwnerBlocked();
int gm_CheckEntityStock();
int d2_ShowModalMessageBox();
void d3_EndCameraAndUiMode(void);
int d2_CreateButtonRow();
int d2_DrawPanelFrame();
int cm_StepCommandQueue();
int main_RunFrameLoop();
int he_fn_Handlung();
int he_StartHandlungSearch();
int d2_DispatchTutorialInput();
int d2_CanCloseWindowDuringTutorial();
int d2_ResetBuildingUiSlots();
int d2_SyncWareProduktionSlotGrid();
int d2_RefreshWorkshopInventoryGrids();
int d2_SyncProduktionSlotGrid();
int d2_RunRoomSlotDialog();

#define generated_slot_button (*(int*) (frame + 0x1c))
#define capacity_button (*(int*) (frame + 0x0))
#define slot_button (*(int*) (frame + 0x8))
#define generated_capacity_button (*(int*) (frame + 0x20))
#define X_SLOT_UPGRADE_ACTION_KIND (*(char*) (frame + 0x40))
#define X_SLOT_UPGRADE_OWNER_HANDLE (*(unsigned int*) (frame + 0x44))
#define X_SLOT_UPGRADE_BUILDING_ID (*(unsigned int*) (frame + 0x48))
#define X_SLOT_UPGRADE_GAME_TIME (*(unsigned int*) (frame + 0x64))
#define X_SLOT_UPGRADE_GAME_TIME_HOUR (*(unsigned int*) (frame + 0x68))
#define X_SLOT_UPGRADE_GAME_TIME_SLICE (*(unsigned int*) (frame + 0x6c))
#define X_SLOT_UPGRADE_GAME_TIME_TAIL (*(unsigned short*) (frame + 0x70))
#define X_SLOT_UPGRADE_HEADER_BYTE_36 (*(char*) (frame + 0x72))
#define X_SLOT_UPGRADE_STORAGE_ENTITY_ID (*(unsigned int*) (frame + 0x94))
#define X_SLOT_UPGRADE_X_SLOT_DELTA (*(unsigned int*) (frame + 0x98))
#define X_SLOT_UPGRADE_Y_SLOT_DELTA (*(unsigned int*) (frame + 0x9c))
#define Y_SLOT_UPGRADE_ACTION_KIND (*(char*) (frame + 0x138))
#define Y_SLOT_UPGRADE_OWNER_HANDLE (*(unsigned int*) (frame + 0x13c))
#define Y_SLOT_UPGRADE_BUILDING_ID (*(unsigned int*) (frame + 0x140))
#define Y_SLOT_UPGRADE_GAME_TIME (*(unsigned int*) (frame + 0x15c))
#define Y_SLOT_UPGRADE_GAME_TIME_HOUR (*(unsigned int*) (frame + 0x160))
#define Y_SLOT_UPGRADE_GAME_TIME_SLICE (*(unsigned int*) (frame + 0x164))
#define Y_SLOT_UPGRADE_GAME_TIME_TAIL (*(unsigned short*) (frame + 0x168))
#define Y_SLOT_UPGRADE_HEADER_BYTE_36 (*(char*) (frame + 0x16a))
#define Y_SLOT_UPGRADE_STORAGE_ENTITY_ID (*(unsigned int*) (frame + 0x18c))
#define Y_SLOT_UPGRADE_X_SLOT_DELTA (*(unsigned int*) (frame + 0x190))
#define Y_SLOT_UPGRADE_Y_SLOT_DELTA (*(unsigned int*) (frame + 0x194))
#define CAPACITY_UPGRADE_ACTION_KIND (*(char*) (frame + 0x230))
#define CAPACITY_UPGRADE_OWNER_HANDLE (*(unsigned int*) (frame + 0x234))
#define CAPACITY_UPGRADE_BUILDING_ID (*(unsigned int*) (frame + 0x238))
#define CAPACITY_UPGRADE_GAME_TIME (*(unsigned int*) (frame + 0x254))
#define CAPACITY_UPGRADE_GAME_TIME_HOUR (*(unsigned int*) (frame + 0x258))
#define CAPACITY_UPGRADE_GAME_TIME_SLICE (*(unsigned int*) (frame + 0x25c))
#define CAPACITY_UPGRADE_GAME_TIME_TAIL (*(unsigned short*) (frame + 0x260))
#define CAPACITY_UPGRADE_HEADER_BYTE_36 (*(char*) (frame + 0x262))
#define CAPACITY_UPGRADE_STORAGE_ENTITY_ID (*(unsigned int*) (frame + 0x284))
#define CAPACITY_UPGRADE_CAPACITY_DELTA (*(unsigned int*) (frame + 0x288))
#define building_prototype (*(int*) (frame + 0x4))
#define pending_capacity_upgrade (*(int*) (frame + 0x18))
#define confirmation_text ((char*) (frame + 0x324))

/* Record blocks begin at 0x3c/0x134/0x22c; the 0x400-byte text buffer
   begins at 0x324. Keep the full 0x724-byte extent addressable. */

extern int gm_GameTime;
#if defined(REBREW_GOLDDETL) /* German twin GOLDDETL 0x5a05a0: addresses read from its body (D18) */
#define LAGER_ADDR(tl, de) (de)
#else
#define LAGER_ADDR(tl, de) (tl)
#endif
void d2_ShowLagerOptions(unsigned char* buildingRecord, int ownerEntityId)
{
	unsigned int* prototype_or_next_word;
	int owner_lookup_or_pending_upgrade;
	unsigned int dialogId;
	unsigned int credit_command_or_control_value;
	int status_or_player_or_clear_count;
	int expansion_confirmed;
	unsigned int* message_write_cursor;
	unsigned int x_count_or_y_limit;
	unsigned int pending_y_upgrade;
	OBJECT_INSTANCE* storage_record;
	unsigned int y_count_or_x_limit;
	int chosen_slot_axis;
	int kind;
	unsigned char frame[0x718];
	owner_lookup_or_pending_upgrade = d2_CheckOwnerBlocked(buildingRecord);
	if (owner_lookup_or_pending_upgrade) {
		return;
	}
	kind = (unsigned char) *buildingRecord;
	prototype_or_next_word = (unsigned int*) ((*(int*) LAGER_ADDR(0x868050, 0x8100f0)) + kind);
	kind = kind + kind * 2;
	kind = kind << 4;
	kind = kind + (unsigned char) *buildingRecord;
	owner_lookup_or_pending_upgrade = ownerEntityId;
	kind = kind + kind * 2;
	building_prototype = (int) prototype_or_next_word + kind * 4;
	if (!owner_lookup_or_pending_upgrade) {
		owner_lookup_or_pending_upgrade =
			gm_QueryEntities(((BUILDING_RECORD*) buildingRecord)->object_list_head.u32, 1, 4, 2);
		if (owner_lookup_or_pending_upgrade) { /* branch-flip */
			owner_lookup_or_pending_upgrade = *(int*) (owner_lookup_or_pending_upgrade + 0x14);
		}
		else {
			owner_lookup_or_pending_upgrade = ((BUILDING_RECORD*) buildingRecord)->object_list_head.s32;
		}
	}
	storage_record = (OBJECT_INSTANCE*) gm_QueryEntities(owner_lookup_or_pending_upgrade, 2, 0, 0x2a, 6);
	if (((!storage_record) &&
		 (storage_record = (OBJECT_INSTANCE*) gm_QueryEntities(owner_lookup_or_pending_upgrade, 2, 0, 0x116, 6),
		  !storage_record)) &&
		(storage_record = (OBJECT_INSTANCE*)
			 gm_QueryEntities(((BUILDING_RECORD*) buildingRecord)->object_list_head.u32, 2, 0, 0x2a, 6),
		 !storage_record)) {
		return;
	}
	d2_DispatchTutorialInput(0x1d, buildingRecord, 0, 0);
	dialogId = d2_LoadForm(0, 0, str_Handel_Handel_Lageroptionen);
	d2_CenterDialogWindows(dialogId);
	d2_SetForm(dialogId, 3);
	io_AppendText((char*) (0xfa));
	d2_SetForm(dialogId, 0);
	d2_DrawPanelFrame(d2_CurrentWindowId, 0x70b, 0x740);
	d2_SetForm(dialogId, 4);
	d2_CreateButtonRow(
		d2_CurrentWindowId,
		0,
		&generated_slot_button,
		2,
		(*(int*) LAGER_ADDR(0x14a570c, 0x144a66c)),
		(*(int*) LAGER_ADDR(0x14a5710, 0x144a670))
	);
	slot_button = generated_slot_button;
	capacity_button = generated_capacity_button;
	if (!((*(signed char*) LAGER_ADDR(0x7747b0, 0x71d8d0)) >= 0)) {
		d2_SetElementEnabled(generated_capacity_button, 0);
	}
	d2_ResetBuildingUiSlots();
	d2_SetOverlayAnimation(0, 0);
	do {
		owner_lookup_or_pending_upgrade =
			he_StartHandlungSearch(2, 0, 0x12, 3, ((BUILDING_RECORD*) buildingRecord)->entity_id.u32);
		while (owner_lookup_or_pending_upgrade && !*(int*) (owner_lookup_or_pending_upgrade + 0xb0)) {
			owner_lookup_or_pending_upgrade = he_fn_Handlung();
		}
		pending_y_upgrade = he_StartHandlungSearch(2, 0, 0x12, 3, ((BUILDING_RECORD*) buildingRecord)->entity_id.u32);
		while (pending_y_upgrade && !*(int*) (pending_y_upgrade + 0xb4)) {
			pending_y_upgrade = he_fn_Handlung();
		}
		pending_capacity_upgrade =
			he_StartHandlungSearch(2, 0, 0x13, 3, ((BUILDING_RECORD*) buildingRecord)->entity_id.u32);
		d2_SetForm(dialogId, 2);
		if (storage_record->type.s16 != 0x116) { /* branch-flip */
			io_AppendText(
				(char*) (0xfe),
				(unsigned char) storage_record->f_1c.s16,
				*(unsigned char*) (building_prototype + 0x240)
			);
			io_AppendText((char*) (0xff), 8000);
			if (owner_lookup_or_pending_upgrade) { /* branch-flip */
				io_AppendText((char*) (0x100), *(unsigned int*) (owner_lookup_or_pending_upgrade + 0xb0));
			}
			else {
				io_AppendText((char*) (0x101));
			}
			io_AppendText((char*) (0x102), storage_record->f_1c.u8[1], *(unsigned char*) (building_prototype + 0x241));
			io_AppendText((char*) (0xff), 8000);
			if (pending_y_upgrade) {
				io_AppendText((char*) (0x100), *(unsigned int*) (pending_y_upgrade + 0xb4));
			}
			else {
				io_AppendText((char*) (0x101));
			}
		}
		else {
			io_AppendText(
				(char*) (0x104),
				(unsigned char) storage_record->f_1c.s16,
				*(unsigned char*) (building_prototype + 0x242)
			);
			io_AppendText((char*) (0x105), 8000);
			if (owner_lookup_or_pending_upgrade) {
				io_AppendText((char*) (0x106), *(unsigned int*) (owner_lookup_or_pending_upgrade + 0xb0));
			}
			else {
				io_AppendText((char*) (0x107));
			}
		}
		io_AppendText((char*) (0x103), storage_record->quantity + 0x107, 0x3200);
		if ((*(int*) LAGER_ADDR(0x100f1dc, 0xfb66d4)) != -1) {
			if ((*(int*) LAGER_ADDR(0x67d370, 0x627b78)) == slot_button) {
				x_count_or_y_limit = storage_record->f_1c.u8[0];
				if (owner_lookup_or_pending_upgrade) {
					x_count_or_y_limit += *(int*) (owner_lookup_or_pending_upgrade + 0xb0);
				}
				y_count_or_x_limit = storage_record->f_1c.u8[1];
				if (pending_y_upgrade) {
					y_count_or_x_limit += *(int*) (pending_y_upgrade + 0xb4);
				}
				chosen_slot_axis = d2_RunRoomSlotDialog(
					(short*) storage_record,
					buildingRecord,
					x_count_or_y_limit,
					y_count_or_x_limit
				);
				gm_SumQueryEntryValues(
					*(unsigned int*) ((unsigned int) gm_LocalPlayerSlot * 0x21c + ((int) (gm_EntitySlotTable + 0x178))),
					gm_ActiveTownIndex
				);
				if (chosen_slot_axis == 1) {
					if (gm_CheckEntityStock(
							(unsigned int) gm_LocalPlayerSlot * 0x21c + ((int) gm_EntitySlotTable),
							8000,
							gm_ActiveTownIndex
						)) {
						credit_command_or_control_value = cm_RequestMoveCredits(
							0xffffffff,
							*(unsigned int*) ((unsigned int) gm_LocalPlayerSlot * 0x21c +
											  ((int) (gm_EntitySlotTable + 4))),
							gm_ActiveTownIndex,
							8000
						);
						status_or_player_or_clear_count = cm_GetCommandStatus(credit_command_or_control_value);
						while (!status_or_player_or_clear_count) {
							cm_StepCommandQueue();
							status_or_player_or_clear_count = cm_GetCommandStatus(credit_command_or_control_value);
						}
						if (cm_GetCommandStatus(credit_command_or_control_value) == 1) {
							status_or_player_or_clear_count = gm_GetEntityTableEntry(
								(unsigned int) gm_LocalPlayerSlot * 0x21c + ((int) gm_EntitySlotTable)
							);
							if (status_or_player_or_clear_count) {
								*(int*) (status_or_player_or_clear_count + 0x50) =
									*(int*) (status_or_player_or_clear_count + 0x50) + 8000;
							}
							if (owner_lookup_or_pending_upgrade) {
								*(int*) (owner_lookup_or_pending_upgrade + 0xb0) =
									*(int*) (owner_lookup_or_pending_upgrade + 0xb0) + 1;
							}
							else {
								status_or_player_or_clear_count = 0x3e;
								message_write_cursor = (unsigned int*) (frame + 0x3c);
								while (status_or_player_or_clear_count) {
									prototype_or_next_word = &message_write_cursor[1];
									*message_write_cursor = 0;
									status_or_player_or_clear_count -= 1;
									message_write_cursor = prototype_or_next_word;
								}
								X_SLOT_UPGRADE_ACTION_KIND = 0x12;
								X_SLOT_UPGRADE_HEADER_BYTE_36 = 1;
								X_SLOT_UPGRADE_X_SLOT_DELTA = 1;
								X_SLOT_UPGRADE_OWNER_HANDLE =
									*(unsigned int*) ((unsigned int) ((BUILDING_RECORD*) buildingRecord)
															  ->slot_index.u16 *
														  0x21c +
													  ((int) (gm_EntitySlotTable + 4)));
								X_SLOT_UPGRADE_Y_SLOT_DELTA = 0;
								X_SLOT_UPGRADE_BUILDING_ID = ((BUILDING_RECORD*) buildingRecord)->entity_id.u32;
								X_SLOT_UPGRADE_GAME_TIME = (*(int*) ((int) &gm_GameTime));
								X_SLOT_UPGRADE_GAME_TIME_HOUR = (*(int*) ((int) &gm_GameTimeHour));
								X_SLOT_UPGRADE_GAME_TIME_SLICE = (*(int*) ((int) &gm_GameTimeSliceDword));
								X_SLOT_UPGRADE_GAME_TIME_TAIL = (*(int*) ((int) &gm_GameTimeTailWord));
								X_SLOT_UPGRADE_STORAGE_ENTITY_ID = storage_record->entity_id.u32;
								message_write_cursor = (unsigned int*) (frame + 0x3c);
								goto send_storage_upgrade;
							}
						}
					}
				}
				if (chosen_slot_axis == 2) {
					if (gm_CheckEntityStock(
							(unsigned int) gm_LocalPlayerSlot * 0x21c + ((int) gm_EntitySlotTable),
							8000,
							gm_ActiveTownIndex
						)) {
						credit_command_or_control_value = cm_RequestMoveCredits(
							0xffffffff,
							*(unsigned int*) ((unsigned int) gm_LocalPlayerSlot * 0x21c +
											  ((int) (gm_EntitySlotTable + 4))),
							gm_ActiveTownIndex,
							8000
						);
						status_or_player_or_clear_count = cm_GetCommandStatus(credit_command_or_control_value);
						while (!status_or_player_or_clear_count) {
							cm_StepCommandQueue();
							status_or_player_or_clear_count = cm_GetCommandStatus(credit_command_or_control_value);
						}
						if (cm_GetCommandStatus(credit_command_or_control_value) == 1) {
							status_or_player_or_clear_count = gm_GetEntityTableEntry(
								(unsigned int) gm_LocalPlayerSlot * 0x21c + ((int) gm_EntitySlotTable)
							);
							if (status_or_player_or_clear_count) {
								*(int*) (status_or_player_or_clear_count + 0x50) =
									*(int*) (status_or_player_or_clear_count + 0x50) + 8000;
							}
							if (pending_y_upgrade) {
								*(int*) (pending_y_upgrade + 0xb4) = *(int*) (pending_y_upgrade + 0xb4) + 1;
							}
							else {
								status_or_player_or_clear_count = 0x3e;
								message_write_cursor = (unsigned int*) (frame + 0x134);
								while (status_or_player_or_clear_count) {
									prototype_or_next_word = &message_write_cursor[1];
									*message_write_cursor = 0;
									status_or_player_or_clear_count -= 1;
									message_write_cursor = prototype_or_next_word;
								}
								Y_SLOT_UPGRADE_ACTION_KIND = 0x12;
								Y_SLOT_UPGRADE_GAME_TIME_SLICE = (*(int*) ((int) &gm_GameTimeSliceDword));
								Y_SLOT_UPGRADE_HEADER_BYTE_36 = 1;
								Y_SLOT_UPGRADE_X_SLOT_DELTA = 0;
								Y_SLOT_UPGRADE_Y_SLOT_DELTA = 1;
								Y_SLOT_UPGRADE_OWNER_HANDLE =
									*(unsigned int*) ((unsigned int) ((BUILDING_RECORD*) buildingRecord)
															  ->slot_index.u16 *
														  0x21c +
													  ((int) (gm_EntitySlotTable + 4)));
								Y_SLOT_UPGRADE_GAME_TIME = (*(int*) ((int) &gm_GameTime));
								Y_SLOT_UPGRADE_GAME_TIME_TAIL = (*(int*) ((int) &gm_GameTimeTailWord));
								Y_SLOT_UPGRADE_GAME_TIME_HOUR = (*(int*) ((int) &gm_GameTimeHour));
								Y_SLOT_UPGRADE_BUILDING_ID = ((BUILDING_RECORD*) buildingRecord)->entity_id.u32;
								message_write_cursor = (unsigned int*) (frame + 0x134);
								Y_SLOT_UPGRADE_STORAGE_ENTITY_ID = storage_record->entity_id.u32;
							send_capacity_upgrade:
							send_storage_upgrade:
								cm_SendCopyEntityData(message_write_cursor);
							}
						}
					}
				}
			}
			else { /* branch-flip */
				if (((capacity_button == (*(int*) LAGER_ADDR(0x67d370, 0x627b78))) &&
					 ((*(signed char*) LAGER_ADDR(0x7747b0, 0x71d8d0)) >= 0)) &&
					gm_CheckEntityStock(
						(unsigned int) gm_LocalPlayerSlot * 0x21c + ((int) gm_EntitySlotTable),
						0x3200,
						gm_ActiveTownIndex
					)) {
					io_FormatTextBuffer(confirmation_text, 0x113, 0x3200);
					expansion_confirmed = d2_ShowModalMessageBox(confirmation_text, 0x101);
					if (expansion_confirmed) {
						credit_command_or_control_value = cm_RequestMoveCredits(
							0xffffffff,
							*(unsigned int*) ((unsigned int) gm_LocalPlayerSlot * 0x21c +
											  ((int) (gm_EntitySlotTable + 4))),
							gm_ActiveTownIndex,
							0x3200
						);
						status_or_player_or_clear_count = cm_GetCommandStatus(credit_command_or_control_value);
						while (!status_or_player_or_clear_count) {
							cm_StepCommandQueue();
							status_or_player_or_clear_count = cm_GetCommandStatus(credit_command_or_control_value);
						}
						if (cm_GetCommandStatus(credit_command_or_control_value) == 1) {
							status_or_player_or_clear_count = gm_GetEntityTableEntry(
								(unsigned int) gm_LocalPlayerSlot * 0x21c + ((int) gm_EntitySlotTable)
							);
							if (status_or_player_or_clear_count) {
								*(int*) (status_or_player_or_clear_count + 0x50) =
									*(int*) (status_or_player_or_clear_count + 0x50) + 0x3200;
							}
							if (pending_capacity_upgrade) {
								*(int*) (pending_capacity_upgrade + 0xb0) =
									*(int*) (pending_capacity_upgrade + 0xb0) + 1;
							}
							else {
								status_or_player_or_clear_count = 0x3e;
								message_write_cursor = (unsigned int*) (frame + 0x22c);
								while (status_or_player_or_clear_count) {
									prototype_or_next_word = &message_write_cursor[1];
									*message_write_cursor = 0;
									status_or_player_or_clear_count -= 1;
									message_write_cursor = prototype_or_next_word;
								}
								CAPACITY_UPGRADE_ACTION_KIND = 0x13;
								CAPACITY_UPGRADE_HEADER_BYTE_36 = 1;
								CAPACITY_UPGRADE_CAPACITY_DELTA = 1;
								CAPACITY_UPGRADE_OWNER_HANDLE =
									*(unsigned int*) ((unsigned int) ((BUILDING_RECORD*) buildingRecord)
															  ->slot_index.u16 *
														  0x21c +
													  ((int) (gm_EntitySlotTable + 4)));
								CAPACITY_UPGRADE_BUILDING_ID = ((BUILDING_RECORD*) buildingRecord)->entity_id.u32;
								CAPACITY_UPGRADE_GAME_TIME = (*(int*) ((int) &gm_GameTime));
								CAPACITY_UPGRADE_GAME_TIME_HOUR = (*(int*) ((int) &gm_GameTimeHour));
								CAPACITY_UPGRADE_GAME_TIME_SLICE = (*(int*) ((int) &gm_GameTimeSliceDword));
								CAPACITY_UPGRADE_GAME_TIME_TAIL = (*(int*) ((int) &gm_GameTimeTailWord));
								CAPACITY_UPGRADE_STORAGE_ENTITY_ID = storage_record->entity_id.u32;
								message_write_cursor = (unsigned int*) (frame + 0x22c);
								goto send_capacity_upgrade;
							}
						}
					}
				}
			}
		}
		if (storage_record->type.s16 != 0x116) { /* branch-flip */
			y_count_or_x_limit = *(unsigned char*) (building_prototype + 0x240);
			if (owner_lookup_or_pending_upgrade) {
				y_count_or_x_limit -= *(int*) (owner_lookup_or_pending_upgrade + 0xb0);
			}
			x_count_or_y_limit = *(unsigned char*) (building_prototype + 0x241);
			if (pending_y_upgrade) {
				x_count_or_y_limit -= *(int*) (pending_y_upgrade + 0xb4);
			}
			if ((int) (unsigned char) storage_record->f_1c.u8[0] >= (int) y_count_or_x_limit) {
				if ((int) (unsigned char) storage_record->f_1c.u8[1] >= (int) x_count_or_y_limit) {
					if (slot_button != -1) {
						credit_command_or_control_value = slot_button * 0x2f4;
						*(unsigned int*) (credit_command_or_control_value + 0x60 + (*(int*) ((int) &d2_Controls))) = 1;
						*(unsigned int*) (credit_command_or_control_value + 0x4c + (*(int*) ((int) &d2_Controls))) = 1;
					}
				}
			}
		}
		else {
			x_count_or_y_limit = 0;
			y_count_or_x_limit = *(unsigned char*) (building_prototype + 0x242);
			if (owner_lookup_or_pending_upgrade) {
				y_count_or_x_limit -= *(int*) (owner_lookup_or_pending_upgrade + 0xb0);
			}
			if ((int) (unsigned char) storage_record->f_1c.u8[0] >= (int) y_count_or_x_limit) {
				if (slot_button != -1) {
					credit_command_or_control_value = slot_button * 0x2f4;
					*(unsigned int*) (credit_command_or_control_value + 0x60 + (*(int*) ((int) &d2_Controls))) = 1;
					*(unsigned int*) (credit_command_or_control_value + 0x4c + (*(int*) ((int) &d2_Controls))) = 1;
				}
			}
		}
		if ((3 <= storage_record->quantity) || (pending_capacity_upgrade)) {
			if (capacity_button != -1) {
				credit_command_or_control_value = capacity_button * 0x2f4;
				*(unsigned int*) (credit_command_or_control_value + 0x60 + (*(int*) ((int) &d2_Controls))) = 1;
				*(unsigned int*) (credit_command_or_control_value + 0x4c + (*(int*) ((int) &d2_Controls))) = 1;
				if (pending_capacity_upgrade) {
					credit_command_or_control_value = (*(int*) LAGER_ADDR(0x14a5714, 0x144a674));
					d2_SetControlText(capacity_button, credit_command_or_control_value);
				}
				else {
					goto refresh_capacity_button_text;
				}
			}
		}
		else if (capacity_button != -1) {
			credit_command_or_control_value = capacity_button * 0x2f4;
			*(unsigned int*) (credit_command_or_control_value + 0x60 + (*(int*) ((int) &d2_Controls))) = 0;
			*(unsigned int*) (credit_command_or_control_value + 0x4c + (*(int*) ((int) &d2_Controls))) = 0;
		refresh_capacity_button_text:
			credit_command_or_control_value = (*(int*) LAGER_ADDR(0x14a5710, 0x144a670));
			d2_SetControlText(capacity_button, credit_command_or_control_value);
		}
		if (((3 <= storage_record->quantity) &&
			 ((int) (unsigned int) storage_record->f_1c.u8[0] >= (int) y_count_or_x_limit)) &&
			((int) (unsigned int) storage_record->f_1c.u8[1] >= (int) x_count_or_y_limit)) {
			if (capacity_button != -1) {
				d2_SetSlotVisibility(capacity_button, 0);
			}
			d2_SetForm(dialogId, 4);
			io_AppendText((char*) (0x112));
			capacity_button = -1;
			slot_button = -1;
		}
		if (storage_record->type.s16 == 0x116) {
			d2_SyncProduktionSlotGrid(buildingRecord, (short*) storage_record);
			d2_DrawProduktionSlotGrid(dialogId, 1, 1, (int) buildingRecord, (short*) storage_record);
		}
		else { /* branch-flip */
			d2_SyncWareProduktionSlotGrid(buildingRecord, (short*) storage_record);
			d2_RefreshWorkshopInventoryGrids(dialogId, 1, 0, buildingRecord);
		}
		if (((*(int*) LAGER_ADDR(0x14ce8e0, 0x14737e0))) && (d2_CanCloseWindowDuringTutorial() == 1)) {
			(*(int*) LAGER_ADDR(0x774654, 0x71d770)) = 1;
		}
		if (!main_RunFrameLoop(LAGER_ADDR(0x5be140, 0x5a05a0), 0x657c7)) {
			d3_EndCameraAndUiMode();
			d2_DestroyForm(dialogId);
			d2_DispatchTutorialInput(0x1d, buildingRecord, 1, 0);
			return;
		}
	} while (1);
}
#else
extern unsigned short gm_GameTimeHour;
#include "Develop/DieGildeAddOn/game/building_record.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/game/object_instance.h"
#include "Develop/Units/d2.v1/d2_gui.h"
#include "Develop/client_types.h"

#include <math.h>
#include <string.h>
extern char str_Handel_Handel_Lageroptionen[28];
extern pos14_7f4c00 gm_GameTime;

void d2_SetControlText(int idx, char* text);
int d2_LoadForm(int posX, int posY, char* formName);
void d2_CenterDialogWindows(int k);
void d2_DestroyForm(int dialogIndex);
void d2_SetSlotVisibility(int slot, int flag);
void d2_SetElementEnabled(int elementId, int enabled);
int d2_SetForm(int k, int i);
void d2_SetOverlayAnimation(int unused_arg, int resource_id);
int cm_GetCommandStatus(int command_handle);
int cm_RequestMoveCredits(int destination_entity_id, int source_entity_id, char slot_kind, int amount);
void cm_SendCopyEntityData(char* packet);
OBJECT_INSTANCE* gm_QueryEntities(int container_id, int arg_count, ...);
char* gm_GetEntityTableEntry(char* param);
int gm_SumQueryEntryValues(int list, unsigned char town);
int io_AppendText(char*, ...);
void io_FormatTextBuffer(char* output, int format_selector, ...);
int d2_CheckOwnerBlocked(void* entity);
int gm_CheckEntityStock(void* entity, int amount, unsigned char town);
int d2_ShowModalMessageBox(char* text, int flags);
void d3_EndCameraAndUiMode(void);
void d2_CreateButtonRow(int windowId, int y, int* outIds, int labelCount, ...);
void d2_DrawPanelFrame(int wnd, int page, int icon);
void cm_StepCommandQueue(void);
int main_RunFrameLoop(int handler_fn, unsigned int flags);
char* he_fn_Handlung(void);
char* he_StartHandlungSearch(int n, ...);
void d2_DispatchTutorialInput(int a, int b, int c, int d);
int d2_CanCloseWindowDuringTutorial(void);
void d2_ResetBuildingUiSlots(void);
int d2_SyncWareProduktionSlotGrid(char* building, char* a1);
void d2_RefreshWorkshopInventoryGrids(int dialog, int form, int make_icon, unsigned int building_address);
int d2_SyncProduktionSlotGrid(int market_context, char* storage_panel);
int d2_RunRoomSlotDialog(unsigned short* room, unsigned char* building, int slotCountA, int slotCountB);

#if defined(REBREW_GOLDDETL) /* German twin GOLDDETL 0x5a05a0: addresses read from its body (D18) */
#define LAGER_ADDR(tl, de) (de)
#else
#define LAGER_ADDR(tl, de) (tl)
#endif
#define LAGER_TEXT(tl, de) (*(char**) LAGER_ADDR(tl, de))
#define LAGER_ENTITY(n) (gm_EntitySlotTable + (n) * 0x21c)
#define LAGER_ENTITY_ID(n) (*(int*) (gm_EntityIdField + (n) * 0x21c))
#define LAGER_CONTROL(n) (((D2_CONTROL_TL*) d2_Controls)[n])
#define LAGER_BUILDING ((BUILDING_RECORD*) buildingRecord)

typedef struct LAGER_UPGRADE_MSG {
	char unk_00[4];
	char kind; /* +0x04 */
	char unk_05[3];
	int owner_id;    /* +0x08 */
	int building_id; /* +0x0c */
	char unk_10[0x18];
	pos14_7f4c00 when; /* +0x28 */
	char f_36;         /* +0x36 */
	char unk_37[0x21];
	int storage_id; /* +0x58 */
	int f_5c;       /* +0x5c */
	int f_60;       /* +0x60 */
	char unk_64[0x94];
} LAGER_UPGRADE_MSG;

/* ADDRESS: GOLDTL 0x005be140 */
/* ADDRESS: GOLDDETL 0x005a05a0 */
/* ADDRESS: GOLDDE 0x005b26b0 */
void d2_ShowLagerOptions(unsigned char* buildingRecord, int ownerEntityId)
{
	char text[1024];
	int ids[8];
	char* pending_capacity;
	char* pending_y;
	char* pending_x;
	int dialogId;
	int slot_button;
	unsigned char* prototype;
	int capacity_button;
	OBJECT_INSTANCE* storage;
	int x_limit;
	int y_limit;
	int x_count;
	int y_count;
	int axis;
	int command;
	char* entry;

	if (d2_CheckOwnerBlocked(buildingRecord)) {
		return;
	}
	prototype = lpGebaeudePROT + *buildingRecord * 0x24d;
	if (ownerEntityId == 0) {
		storage = gm_QueryEntities(LAGER_BUILDING->object_list_head.s32, 1, 4, 2);
		if (storage) {
			ownerEntityId = storage->children;
		}
		else {
			ownerEntityId = LAGER_BUILDING->object_list_head.s32;
		}
	}
	storage = gm_QueryEntities(ownerEntityId, 2, 0, 0x2a, 6);
	if (!storage) {
		storage = gm_QueryEntities(ownerEntityId, 2, 0, 0x116, 6);
		if (!storage) {
			storage = gm_QueryEntities(LAGER_BUILDING->object_list_head.s32, 2, 0, 0x2a, 6);
			if (!storage) {
				return;
			}
		}
	}
	d2_DispatchTutorialInput(0x1d, (int) buildingRecord, 0, 0);
	dialogId = d2_LoadForm(0, 0, str_Handel_Handel_Lageroptionen);
	d2_CenterDialogWindows(dialogId);
	d2_SetForm(dialogId, 3);
	io_AppendText((char*) (0xfa));
	d2_SetForm(dialogId, 0);
	d2_DrawPanelFrame(d2_CurrentWindowId, 0x70b, 0x740);
	d2_SetForm(dialogId, 4);
	d2_CreateButtonRow(
		d2_CurrentWindowId,
		0,
		ids,
		2,
		LAGER_TEXT(((int) txt_TextEntries + 0x3ec), ((int) txt_TextEntries + 0x3ec)),
		LAGER_TEXT(((int) txt_TextEntries + 0x3f0), ((int) txt_TextEntries + 0x3f0))
	);
	slot_button = ids[0];
	capacity_button = ids[1];
	if (gm_ClientModeFlags & 0x80) {
		d2_SetElementEnabled(capacity_button, 0);
	}
	d2_ResetBuildingUiSlots();
	d2_SetOverlayAnimation(0, 0);
	do {
		pending_y = he_StartHandlungSearch(2, 0, 0x12, 3, LAGER_BUILDING->entity_id.s32);
		while (pending_y && *(int*) (pending_y + 0xb0) == 0) {
			pending_y = he_fn_Handlung();
		}
		pending_x = pending_y;
		pending_y = he_StartHandlungSearch(2, 0, 0x12, 3, LAGER_BUILDING->entity_id.s32);
		while (pending_y && *(int*) (pending_y + 0xb4) == 0) {
			pending_y = he_fn_Handlung();
		}
		pending_capacity = he_StartHandlungSearch(2, 0, 0x13, 3, LAGER_BUILDING->entity_id.s32);
		d2_SetForm(dialogId, 2);
		if (storage->type.u16 != 0x116) {
			io_AppendText((char*) (0xfe), storage->f_1c.u8[0], prototype[0x240]);
			io_AppendText((char*) (0xff), 8000);
			if (pending_x) {
				io_AppendText((char*) (0x100), *(int*) (pending_x + 0xb0));
			}
			else {
				io_AppendText((char*) (0x101));
			}
			io_AppendText((char*) (0x102), storage->f_1c.u8[1], prototype[0x241]);
			io_AppendText((char*) (0xff), 8000);
			if (pending_y) {
				io_AppendText((char*) (0x100), *(int*) (pending_y + 0xb4));
			}
			else {
				io_AppendText((char*) (0x101));
			}
		}
		else {
			io_AppendText((char*) (0x104), storage->f_1c.u8[0], prototype[0x242]);
			io_AppendText((char*) (0x105), 8000);
			if (pending_x) {
				io_AppendText((char*) (0x106), *(int*) (pending_x + 0xb0));
			}
			else {
				io_AppendText((char*) (0x107));
			}
		}
		io_AppendText((char*) (0x103), storage->quantity + 0x107, 0x3200);
		if (d2_DialogButtonAction != -1) {
			if (d2_CurrentElementId == slot_button) {
				x_count = storage->f_1c.u8[0];
				if (pending_x) {
					x_count += *(int*) (pending_x + 0xb0);
				}
				y_count = storage->f_1c.u8[1];
				if (pending_y) {
					y_count += *(int*) (pending_y + 0xb4);
				}
				axis = d2_RunRoomSlotDialog((unsigned short*) storage, buildingRecord, x_count, y_count);
				gm_SumQueryEntryValues(
					*(int*) (gm_EntitySlotTable + 0x178 + gm_LocalPlayerSlot * 0x21c),
					gm_ActiveTownIndex
				);
				if (axis == 1) {
					if (gm_CheckEntityStock(LAGER_ENTITY(gm_LocalPlayerSlot), 8000, gm_ActiveTownIndex)) {
						command =
							cm_RequestMoveCredits(-1, LAGER_ENTITY_ID(gm_LocalPlayerSlot), gm_ActiveTownIndex, 8000);
						while (cm_GetCommandStatus(command) == 0) {
							cm_StepCommandQueue();
						}
						if (cm_GetCommandStatus(command) == 1) {
							entry = gm_GetEntityTableEntry(LAGER_ENTITY(gm_LocalPlayerSlot));
							if (entry) {
								*(int*) (entry + 0x50) += 8000;
							}
							if (pending_x) {
								*(int*) (pending_x + 0xb0) += 1;
							}
							else {
								LAGER_UPGRADE_MSG x_msg;

								memset(&x_msg, 0, sizeof(x_msg));
								x_msg.kind = 0x12;
								x_msg.owner_id = LAGER_ENTITY_ID(LAGER_BUILDING->slot_index.u16);
								x_msg.building_id = LAGER_BUILDING->entity_id.s32;
								x_msg.when.a = *(int*) &gm_GameTime;
								x_msg.when.b = *(int*) &gm_GameTimeHour;
								x_msg.when.c = gm_GameTimeSliceDword;
								x_msg.when.d = gm_GameTimeTailWord;
								x_msg.f_36 = 1;
								x_msg.f_5c = 1;
								x_msg.f_60 = 0;
								x_msg.storage_id = storage->entity_id.s32;
								cm_SendCopyEntityData((char*) &x_msg);
							}
						}
					}
				}
				else if (axis == 2) {
					if (gm_CheckEntityStock(LAGER_ENTITY(gm_LocalPlayerSlot), 8000, gm_ActiveTownIndex)) {
						command =
							cm_RequestMoveCredits(-1, LAGER_ENTITY_ID(gm_LocalPlayerSlot), gm_ActiveTownIndex, 8000);
						while (cm_GetCommandStatus(command) == 0) {
							cm_StepCommandQueue();
						}
						if (cm_GetCommandStatus(command) == 1) {
							entry = gm_GetEntityTableEntry(LAGER_ENTITY(gm_LocalPlayerSlot));
							if (entry) {
								*(int*) (entry + 0x50) += 8000;
							}
							if (pending_y) {
								*(int*) (pending_y + 0xb4) += 1;
							}
							else {
								LAGER_UPGRADE_MSG y_msg;

								memset(&y_msg, 0, sizeof(y_msg));
								y_msg.kind = 0x12;
								y_msg.owner_id = LAGER_ENTITY_ID(LAGER_BUILDING->slot_index.u16);
								y_msg.building_id = LAGER_BUILDING->entity_id.s32;
								y_msg.when.a = *(int*) &gm_GameTime;
								y_msg.when.b = *(int*) &gm_GameTimeHour;
								y_msg.when.c = gm_GameTimeSliceDword;
								y_msg.when.d = gm_GameTimeTailWord;
								y_msg.f_36 = 1;
								y_msg.f_5c = 0;
								y_msg.f_60 = 1;
								y_msg.storage_id = storage->entity_id.s32;
								cm_SendCopyEntityData((char*) &y_msg);
							}
						}
					}
				}
			}
			else if (d2_CurrentElementId == capacity_button && !(gm_ClientModeFlags & 0x80)) {
				if (gm_CheckEntityStock(LAGER_ENTITY(gm_LocalPlayerSlot), 0x3200, gm_ActiveTownIndex)) {
					io_FormatTextBuffer(text, 0x113, 0x3200);
					if (d2_ShowModalMessageBox(text, 0x101)) {
						command =
							cm_RequestMoveCredits(-1, LAGER_ENTITY_ID(gm_LocalPlayerSlot), gm_ActiveTownIndex, 0x3200);
						while (cm_GetCommandStatus(command) == 0) {
							cm_StepCommandQueue();
						}
						if (cm_GetCommandStatus(command) == 1) {
							entry = gm_GetEntityTableEntry(LAGER_ENTITY(gm_LocalPlayerSlot));
							if (entry) {
								*(int*) (entry + 0x50) += 0x3200;
							}
							if (pending_capacity) {
								*(int*) (pending_capacity + 0xb0) += 1;
							}
							else {
								LAGER_UPGRADE_MSG capacity_msg;

								memset(&capacity_msg, 0, sizeof(capacity_msg));
								capacity_msg.kind = 0x13;
								capacity_msg.owner_id = LAGER_ENTITY_ID(LAGER_BUILDING->slot_index.u16);
								capacity_msg.building_id = LAGER_BUILDING->entity_id.s32;
								capacity_msg.when.a = *(int*) &gm_GameTime;
								capacity_msg.when.b = *(int*) &gm_GameTimeHour;
								capacity_msg.when.c = gm_GameTimeSliceDword;
								capacity_msg.when.d = gm_GameTimeTailWord;
								capacity_msg.f_36 = 1;
								capacity_msg.f_5c = 1;
								capacity_msg.storage_id = storage->entity_id.s32;
								cm_SendCopyEntityData((char*) &capacity_msg);
							}
						}
					}
				}
			}
		}
		if (storage->type.u16 != 0x116) {
			x_limit = prototype[0x240];
			if (pending_x) {
				x_limit -= *(int*) (pending_x + 0xb0);
			}
			y_limit = prototype[0x241];
			if (pending_y) {
				y_limit -= *(int*) (pending_y + 0xb4);
			}
			if (storage->f_1c.u8[0] >= x_limit && storage->f_1c.u8[1] >= y_limit) {
				if (slot_button != -1) {
					LAGER_CONTROL(slot_button).value_060 = 1;
					LAGER_CONTROL(slot_button).disabled = 1;
				}
			}
		}
		else {
			x_limit = prototype[0x242];
			y_limit = 0;
			if (pending_x) {
				x_limit -= *(int*) (pending_x + 0xb0);
			}
			if (storage->f_1c.u8[0] >= x_limit) {
				if (slot_button != -1) {
					LAGER_CONTROL(slot_button).value_060 = 1;
					LAGER_CONTROL(slot_button).disabled = 1;
				}
			}
		}
		if (storage->quantity >= 3 || pending_capacity) {
			if (capacity_button != -1) {
				LAGER_CONTROL(capacity_button).value_060 = 1;
				LAGER_CONTROL(capacity_button).disabled = 1;
				if (pending_capacity) {
					d2_SetControlText(
						capacity_button,
						LAGER_TEXT(((int) txt_TextEntries + 0x3f4), ((int) txt_TextEntries + 0x3f4))
					);
				}
				else {
					goto set_capacity_text;
				}
			}
		}
		else {
			if (capacity_button != -1) {
				LAGER_CONTROL(capacity_button).value_060 = 0;
				LAGER_CONTROL(capacity_button).disabled = 0;
			set_capacity_text:
				d2_SetControlText(
					capacity_button,
					LAGER_TEXT(((int) txt_TextEntries + 0x3f0), ((int) txt_TextEntries + 0x3f0))
				);
			}
		}
		if (storage->quantity >= 3 && storage->f_1c.u8[0] >= x_limit && storage->f_1c.u8[1] >= y_limit) {
			if (capacity_button != -1) {
				d2_SetSlotVisibility(capacity_button, 0);
			}
			d2_SetForm(dialogId, 4);
			io_AppendText((char*) (0x112));
			slot_button = capacity_button = -1;
		}
		if (storage->type.u16 == 0x116) {
			d2_SyncProduktionSlotGrid((int) buildingRecord, (char*) storage);
			d2_DrawProduktionSlotGrid(dialogId, 1, 1, (int) buildingRecord, (short*) storage);
		}
		else {
			d2_SyncWareProduktionSlotGrid((char*) buildingRecord, (char*) storage);
			d2_RefreshWorkshopInventoryGrids(dialogId, 1, 0, (unsigned int) buildingRecord);
		}
		if (io_RightButtonReleased && d2_CanCloseWindowDuringTutorial() == 1) {
			d2_DialogCloseRequested = 1;
		}
	} while (main_RunFrameLoop(((int) d2_ShowLagerOptions), 0x657c7));
	d3_EndCameraAndUiMode();
	d2_DestroyForm(dialogId);
	d2_DispatchTutorialInput(0x1d, (int) buildingRecord, 1, 0);
}
#endif
