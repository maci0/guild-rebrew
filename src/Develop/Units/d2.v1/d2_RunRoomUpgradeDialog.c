#include "Develop/DieGildeAddOn/game/building_record.h"
#include "Develop/DieGildeAddOn/game/he_message_header.h"
#include "Develop/Units/d2.v1/d2_window_scrollbar.h"
#include "Develop/client_types.h"

#include <string.h>
extern pos14_7f4c00 gm_GameTime;
extern int gm_GameTimeHour;
extern int gm_GameTimeSliceDword;
extern short gm_GameTimeTailWord;
extern char* g_entity_type_table;
extern char* g_item_def_table;
#ifndef REBREW_GOLD
extern char* d2_Controls;
#endif
extern char gm_EntitySlotTable[];
extern char gm_EntityIdField[];
extern int d2_CurrentWindowId;
extern int gm_DifficultyLevel;
#include "Develop/DieGildeAddOn/game/game_player.h"
extern unsigned char gm_ActiveTownIndex;
extern int d2_CurrentElementId;
extern int io_RightButtonReleased;
extern int d2_DialogButtonAction;
#include "Develop/Units/d2.v1/client_dialog_state.h"
extern char str_Panel_Gebaeude_Raum_Erweitern[];
extern char str_room_upgrade[];

int he_StartHandlungSearch(int, int, int, int, int);
int he_fn_Handlung(void);
unsigned short* gm_QueryEntities(int, int, int, int);
unsigned short* gm_NextEntityQueryMatch(void);
int d2_LoadForm(int, int, char*);
void d2_CenterDialogWindows(int);
void d2_SetForm(int, int);
int io_AppendText(char*, ...);
#include "Develop/Units/d2.v1/d2_form_window.h"
float eval_ObjektPreis2Credits(int, int);
int d2_AddElementToWindow(int, int, char*, int);
int io_FormatTextBuffer(char*, int, ...);
int d2_EqualizeWindowButtonWidths(int, int, char*, int);
void d2_SetOverlayAnimation(int, int);
void d2_ResetSelectionAndInput(void);
char* gm_SearchTable67(int);
int d2_ShowModalMessageBox(int, int);
int gm_CheckEntityStock(void*, int, unsigned char);
char* cm_SendLogAction(char*);
void cm_RequestMoveCredits(int, int, char, int);
void cm_SendTraceEnd(char*);
void cm_SendCopyEntityData(char*);
int main_RunFrameLoop(void*, int);
void d2_DestroyForm(int);
int gm_GetElapsedMinutes(char*, char*);
void d2_SetLabelText(int, int);
#include "Develop/Units/d2.v1/d2_gui.h"
#ifdef REBREW_GOLD
typedef struct D2_CONTROL_TL {
	char pad00[0x4c];
	int value_05c;
	char pad50[0x74 - 0x50];
	short font;
	char pad76[0x1c0 - 0x76];
	int flags_1d0;
	char pad1c4[0x1d4 - 0x1c4];
	int overlay_sprite_resource_id;
	int overlay_sprite_offset_x;
	int overlay_sprite_offset_y;
	char pad1e0[0x1e4 - 0x1e0];
	union {
		float real;
		int bits;
	} value_1f4;
	char pad1e8[0x2ec - 0x1e8];
} D2_CONTROL_TL;
#endif

#if defined(REBREW_GOLDDE)
#define UPGRADE_TYPE_NAMES 0x144c920
#define ROOM_LIMIT_MESSAGE 0x14501c0
#define ROOM_IN_PROGRESS_LABEL 0x14501c4
#define ROOM_INSTALLED_LABEL 0x14501c8
#else
#define UPGRADE_TYPE_NAMES 0x14a79c0
#define ROOM_LIMIT_MESSAGE 0x14ab260
#define ROOM_IN_PROGRESS_LABEL 0x14ab264
#define ROOM_INSTALLED_LABEL 0x14ab268
#endif

/* ADDRESS: GOLDTL 0x005c2a40 */
/* ADDRESS: GOLDDE 0x005a4e80 */
void d2_RunRoomUpgradeDialog(unsigned char* productionBuilding)
{
	int room_slots[96];
	char msg[0x100];
	int active_upgrade_count;
	int room_count;
	int installed_room_count;
	int i;
	char* base;
	int building_id;
	int down_button_id;
	int form_id;
	int up_button_id;
	int count_label_id;
	char* r;
	unsigned short* p;
	int* slot_cursor;
	int duration_minutes;
	int row_y;
	int room_index;
	int room_type;
	int room_button_id;
	int room_price;

	room_count = 0;
	installed_room_count = 0;
	active_upgrade_count = 0;
	building_id = ((BUILDING_RECORD*) productionBuilding)->entity_id.s32;
	slot_cursor = room_slots;
	for (i = 0x20; i != 0; i--) {
		slot_cursor[1] = -1;
		slot_cursor[2] = -1;
		slot_cursor[0] = 0;
		slot_cursor += 3;
	}
	if (he_StartHandlungSearch(2, 0, 0x1f, 3, building_id) != 0) {
		do {
			active_upgrade_count++;
		} while (he_fn_Handlung() != 0);
	}
	base = g_entity_type_table + (int) (*productionBuilding) * 0x24d;
	p = (unsigned short*) (base + 0x23);
	i = 0;
	while (i < 0x40) {
		if (room_count >= 0x20) {
			break;
		}
		if (*p != 0xffff) {
			room_type = *p & 0x7fff;
			r = g_item_def_table + room_type * 0x41;
			if ((*r == 2 || *r == 6) && room_type != 0xfd) {
				room_slots[room_count * 3] = room_type;
				room_count++;
			}
		}
		i++;
		p++;
	}
	p = ((unsigned short* (*)(int, int, int) ) gm_QueryEntities)(*(int*) (productionBuilding + 0x5d), 1, 5);
	while (p != 0) {
		r = g_item_def_table + (int) (*p) * 0x41;
		if ((*r == 2 || *r == 6) && *p != 0xfd) {
			installed_room_count++;
		}
		p = gm_NextEntityQueryMatch();
	}
	form_id = d2_LoadForm(0, 0, str_Panel_Gebaeude_Raum_Erweitern);
	d2_CenterDialogWindows(form_id);
	d2_SetForm(form_id, 1);
	io_AppendText((char*) (0x17ce));
	d2_SetForm(form_id, 0);
	if (room_count > 4) {
		extern char* d2_CurrentWindow;
		D2_WINDOW_SCROLLBAR(
			((int*) d2_CurrentWindow)[3] - 0x20,
			((int*) d2_CurrentWindow)[4] - 0x4c,
			d2_CurrentWindowId,
			D2_GET_FORM_WINDOW(form_id, 2),
			0x3c,
			&down_button_id,
			&up_button_id,
			&count_label_id
		);
		((D2_CONTROL_TL*) (d2_Controls))[count_label_id].font = 0x56;
	}
	d2_SetForm(form_id, 2);
	if (room_count > 0) {
		row_y = 0;
		room_index = 0;
		i = room_count;
		do {
			float price_multiplier;
			room_type = room_slots[room_index * 3];
			price_multiplier = ((double) gm_DifficultyLevel * 0.25 + 0.5);
			room_price = (eval_ObjektPreis2Credits(room_type, 100) * price_multiplier);
			room_button_id = d2_AddElementToWindow(0x10, row_y, (char*) (room_type + 0xdf), d2_CurrentWindowId);
			room_slots[room_index * 3 + 1] = room_button_id;
			((D2_CONTROL_TL*) d2_Controls)[room_button_id].value_05c = 1;
			((D2_CONTROL_TL*) d2_Controls)[room_button_id].flags_1d0 = 3;
			((D2_CONTROL_TL*) d2_Controls)[room_button_id].overlay_sprite_resource_id = 0x520;
			((D2_CONTROL_TL*) d2_Controls)[room_button_id].overlay_sprite_offset_x = -2;
			((D2_CONTROL_TL*) d2_Controls)[room_button_id].overlay_sprite_offset_y = -2;
			io_FormatTextBuffer(msg, 0x17d3, *(int*) (room_type * 8 + UPGRADE_TYPE_NAMES), room_price);
			room_slots[room_index * 3 + 2] = d2_EqualizeWindowButtonWidths(0x60, row_y + 10, msg, d2_CurrentWindowId);
			row_y += 0x3c;
			room_index++;
			i--;
		} while (i != 0);
	}
	d2_SetOverlayAnimation(0, 0);
	d2_ResetSelectionAndInput();
	do {
		r = gm_SearchTable67(building_id);
		if ((((BUILDING_RECORD*) productionBuilding)->state_flags.u16 & 0x400) || r == 0) {
			d2_DialogCloseRequested = 1;
		}
		if (io_RightButtonReleased != 0 || d2_DialogButtonAction == 1) {
			d2_DialogCloseRequested = 1;
		}
		if (d2_DialogButtonAction != -1) {
			room_index = 0;
			if (room_count > 0) {
				slot_cursor = room_slots + 1;
				do {
					if (d2_CurrentElementId == *slot_cursor) {
						float price_multiplier;
						price_multiplier = ((double) gm_DifficultyLevel * 0.25 + 0.5);
						room_price = (eval_ObjektPreis2Credits(room_slots[room_index * 3], 100) * price_multiplier);
						if (active_upgrade_count + installed_room_count >= (int) (unsigned char) *(base + 0x21)) {
							d2_ShowModalMessageBox(*(int*) ROOM_LIMIT_MESSAGE, 0);
						}
						else if (
							gm_CheckEntityStock(
								&gm_EntitySlotTable[(int) gm_LocalPlayerSlot * 0x21c],
								room_price,
								gm_ActiveTownIndex
							) != 0
						) {
							memset(msg, 0, 0xf8);
							msg[4] = 0x1f;
							((HE_MESSAGE_HEADER*) msg)->f_8.s32 =
								*(int*) &gm_EntityIdField[(int) gm_LocalPlayerSlot * 0x21c];
							((HE_MESSAGE_HEADER*) msg)->f_c.s32 =
								((BUILDING_RECORD*) productionBuilding)->entity_id.s32;
							((HE_MESSAGE_HEADER*) msg)->game_time = *(int*) &gm_GameTime;
							((HE_MESSAGE_HEADER*) msg)->game_time_hour.s32 = gm_GameTimeHour;
							((HE_MESSAGE_HEADER*) msg)->game_time_slice = gm_GameTimeSliceDword;
							((HE_MESSAGE_HEADER*) msg)->game_time_tail.s16 = gm_GameTimeTailWord;
							msg[0x36] = 1;
							*(int*) (msg + 0x58) = ((BUILDING_RECORD*) productionBuilding)->entity_id.s32;
							*(short*) (msg + 0x5c) = room_slots[room_index * 3];
							cm_SendLogAction(str_room_upgrade);
							cm_RequestMoveCredits(
								-1,
								*(int*) &gm_EntityIdField[(int) gm_LocalPlayerSlot * 0x21c],
								gm_ActiveTownIndex,
								room_price
							);
							cm_SendCopyEntityData(msg);
							cm_SendTraceEnd(str_room_upgrade);
						}
						break;
					}
					room_index++;
					slot_cursor += 3;
				} while (room_index < room_count);
			}
		}
		active_upgrade_count = 0;
		r = (char*) he_StartHandlungSearch(2, 0, 0x1f, 3, ((BUILDING_RECORD*) productionBuilding)->entity_id.s32);
		while (r != 0) {
			for (room_index = 0; room_index < room_count; room_index++) {
				((D2_CONTROL_TL*) (d2_Controls))[room_slots[room_index * 3 + 1]].value_1f4.bits = 0;
				if ((unsigned short) *(short*) (r + 0xb0) == room_slots[room_index * 3]) {
					float duration;
					int elapsed_minutes;
					room_button_id = room_slots[room_index * 3 + 1];
					((D2_CONTROL_TL*) (d2_Controls))[room_button_id].value_05c = 0;
					d2_SetLabelText(room_slots[room_index * 3 + 2], *(int*) ROOM_IN_PROGRESS_LABEL);
					duration_minutes = gm_GetElapsedMinutes(r + 0x44, r + 0x52);
					duration = (float) duration_minutes;
					elapsed_minutes = gm_GetElapsedMinutes(r + 0x44, (char*) &gm_GameTime);
					((D2_CONTROL_TL*) (d2_Controls))[room_button_id].value_1f4.real =
						(float) elapsed_minutes / duration;
					break;
				}
			}
			active_upgrade_count++;
			r = (char*) he_fn_Handlung();
		}
		installed_room_count = 0;
		if (room_count > 0) {
			room_index = 0;
			i = room_count;
			do {
				if (gm_QueryEntities(*(int*) (productionBuilding + 0x5d), 1, 0, room_slots[room_index * 3]) != 0) {
					((D2_CONTROL_TL*) (d2_Controls))[room_slots[room_index * 3 + 1]].value_05c = 0;
					d2_SetLabelText(room_slots[room_index * 3 + 2], *(int*) ROOM_INSTALLED_LABEL);
					installed_room_count++;
				}
				room_index++;
				i--;
			} while (i != 0);
		}
		d2_SetForm(form_id, 3);
		io_AppendText(
			(char*) (0x17cf),
			productionBuilding,
			(int) (unsigned char) *(base + 0x21) - active_upgrade_count - installed_room_count,
			0x17d4
		);
	} while (main_RunFrameLoop((void*) d2_RunRoomUpgradeDialog, 0x657c7) != 0);
	d2_DestroyForm(form_id);
}
