extern char* txt_TextEntries[];
extern void d2_ShowLagerOptions(unsigned char* buildingRecord, int ownerEntityId);
extern unsigned short gm_GameTimeHour;
#include "Develop/DieGildeAddOn/game/building_record.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/game/object_instance.h"
#include "Develop/Units/d2.v1/d2_gui.h"
#include "Develop/Units/d2.v1/d2_gui_control.h"
#include "Develop/client_types.h"

#include <math.h>
#include <string.h>
extern char str_Handel_Handel_Lageroptionen[28];
extern pos14_7f4c00 gm_GameTime;

void d2_SetControlText(int idx, char* text);
int d2_LoadForm(int posX, int posY, char* formName);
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

#define LAGER_TEXT(offset) (*(char**) ((int) txt_TextEntries + (offset)))
#define LAGER_ENTITY(n) (gm_EntitySlotTable + (n) * 0x21c)
#define LAGER_ENTITY_ID(n) (*(int*) (gm_EntityIdField + (n) * 0x21c))
#define LAGER_CONTROL(n) (((D2_GUI_CONTROL*) d2_Controls)[n])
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
	d2_CreateButtonRow(d2_CurrentWindowId, 0, ids, 2, LAGER_TEXT(0x3ec), LAGER_TEXT(0x3f0));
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
					d2_SetControlText(capacity_button, LAGER_TEXT(0x3f4));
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
				d2_SetControlText(capacity_button, LAGER_TEXT(0x3f0));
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
