#include "Develop/DieGildeAddOn/game/he_message_header.h"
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
int d2_GetFormWindow(int, int, int, int*, int*, int*);
void d2_CreateWindowScrollbar(int, int, int, int);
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
/* ADDRESS: GOLDTL 0x005c2a40 */
/* ADDRESS: GOLDDE 0x005a4e80 */
void d2_RunRoomUpgradeDialog(unsigned char* productionBuilding)
{
	int slots[96];
	char msg[0x100];
	int total;
	int nslots;
	int others;
	int i;
	char* base;
	int owner;
	int coord_y;
	int han;
	int coord_x;
	int child;
	char* r;
	unsigned short* p;
	int* ep;
	int removed;
	int cnt;
	int sel;
	int id;
	int handle;
	int val;

	nslots = 0;
	others = 0;
	total = 0;
	owner = *(int*) (productionBuilding + 1);
	ep = slots;
	for (i = 0x20; i != 0; i--) {
		ep[1] = -1;
		ep[2] = -1;
		ep[0] = 0;
		ep += 3;
	}
	if (he_StartHandlungSearch(2, 0, 0x1f, 3, owner) != 0) {
		do {
			total++;
		} while (he_fn_Handlung() != 0);
	}
	base = g_entity_type_table + (int) (*productionBuilding) * 0x24d;
	p = (unsigned short*) (base + 0x23);
	i = 0;
	while (i < 0x40) {
		if (nslots >= 0x20) {
			break;
		}
		if (*p != 0xffff) {
			id = *p & 0x7fff;
			r = g_item_def_table + id * 0x41;
			if ((*r == 2 || *r == 6) && id != 0xfd) {
				slots[nslots * 3] = id;
				nslots++;
			}
		}
		i++;
		p++;
	}
	p = ((unsigned short* (*)(int, int, int) ) gm_QueryEntities)(*(int*) (productionBuilding + 0x5d), 1, 5);
	while (p != 0) {
		r = g_item_def_table + (int) (*p) * 0x41;
		if ((*r == 2 || *r == 6) && *p != 0xfd) {
			others++;
		}
		p = gm_NextEntityQueryMatch();
	}
	han = d2_LoadForm(0, 0, str_Panel_Gebaeude_Raum_Erweitern);
	d2_CenterDialogWindows(han);
	d2_SetForm(han, 1);
	io_AppendText((char*) (0x17ce));
	d2_SetForm(han, 0);
	if (nslots > 4) {
		extern char* d2_CurrentWindow;
		ep = (int*) d2_CurrentWindow;
		d2_CreateWindowScrollbar(
			ep[3] - 0x20,
			ep[4] - 0x4c,
			d2_CurrentWindowId,
			d2_GetFormWindow(han, 2, 0x3c, &coord_y, &coord_x, &child)
		);
		((D2_CONTROL_TL*) (d2_Controls))[child].font = 0x56;
	}
	d2_SetForm(han, 2);
	if (nslots > 0) {
		cnt = 0;
		ep = slots;
		sel = 0;
		i = nslots;
		do {
			float scale;
			id = *ep;
			scale = ((double) gm_DifficultyLevel * 0.25 + 0.5);
			val = (eval_ObjektPreis2Credits(id, 100) * scale);
			handle = d2_AddElementToWindow(0x10, cnt, (char*) (id + 0xdf), d2_CurrentWindowId);
			ep[1] = handle;
			((D2_CONTROL_TL*) d2_Controls)[handle].value_05c = 1;
			((D2_CONTROL_TL*) d2_Controls)[handle].flags_1d0 = 3;
			((D2_CONTROL_TL*) d2_Controls)[handle].overlay_sprite_resource_id = 0x520;
			((D2_CONTROL_TL*) d2_Controls)[handle].overlay_sprite_offset_x = -2;
			((D2_CONTROL_TL*) d2_Controls)[handle].overlay_sprite_offset_y = -2;
			io_FormatTextBuffer(msg, 0x17d3, *(int*) (id * 8 + 0x14a79c0), val);
			ep[2] = d2_EqualizeWindowButtonWidths(0x60, cnt + 10, msg, d2_CurrentWindowId);
			cnt += 0x3c;
			ep += 3;
			sel++;
			i--;
		} while (i != 0);
	}
	d2_SetOverlayAnimation(0, 0);
	d2_ResetSelectionAndInput();
	do {
		r = gm_SearchTable67(owner);
		if ((productionBuilding[0x5b] & 4) || r == 0) {
			d2_DialogCloseRequested = 1;
		}
		if (io_RightButtonReleased != 0 || d2_DialogButtonAction == 1) {
			d2_DialogCloseRequested = 1;
		}
		if (d2_DialogButtonAction != -1) {
			sel = 0;
			if (nslots > 0) {
				ep = slots + 1;
				do {
					if (d2_CurrentElementId == *ep) {
						float scale;
						scale = ((double) gm_DifficultyLevel * 0.25 + 0.5);
						val = (eval_ObjektPreis2Credits(slots[sel * 3], 100) * scale);
						if (total + others >= (int) (unsigned char) *(base + 0x21)) {
							d2_ShowModalMessageBox(*(int*) 0x14ab260, 0);
						}
						else if (
							gm_CheckEntityStock(
								&gm_EntitySlotTable[(int) gm_LocalPlayerSlot * 0x21c],
								val,
								gm_ActiveTownIndex
							) != 0
						) {
							memset(msg, 0, 0xf8);
							msg[4] = 0x1f;
							((HE_MESSAGE_HEADER*) msg)->f_8.s32 =
								*(int*) &gm_EntityIdField[(int) gm_LocalPlayerSlot * 0x21c];
							((HE_MESSAGE_HEADER*) msg)->f_c.s32 = *(int*) (productionBuilding + 1);
							((HE_MESSAGE_HEADER*) msg)->game_time = *(int*) &gm_GameTime;
							((HE_MESSAGE_HEADER*) msg)->game_time_hour.s32 = gm_GameTimeHour;
							((HE_MESSAGE_HEADER*) msg)->game_time_slice = gm_GameTimeSliceDword;
							((HE_MESSAGE_HEADER*) msg)->game_time_tail.s16 = gm_GameTimeTailWord;
							msg[0x36] = 1;
							*(int*) (msg + 0x58) = *(int*) (productionBuilding + 1);
							*(short*) (msg + 0x5c) = slots[sel * 3];
							cm_SendLogAction(str_room_upgrade);
							cm_RequestMoveCredits(
								-1,
								*(int*) &gm_EntityIdField[(int) gm_LocalPlayerSlot * 0x21c],
								gm_ActiveTownIndex,
								val
							);
							cm_SendCopyEntityData(msg);
							cm_SendTraceEnd(str_room_upgrade);
						}
						break;
					}
					sel++;
					ep += 3;
				} while (sel < nslots);
			}
		}
		total = 0;
		r = (char*) he_StartHandlungSearch(2, 0, 0x1f, 3, *(int*) (productionBuilding + 1));
		while (r != 0) {
			for (sel = 0; sel < nslots; sel++) {
				((D2_CONTROL_TL*) (d2_Controls))[slots[sel * 3 + 1]].value_1f4.bits = 0;
				if ((unsigned short) *(short*) (r + 0xb0) == slots[sel * 3]) {
					float scale;
					handle = slots[sel * 3 + 1];
					((D2_CONTROL_TL*) (d2_Controls))[handle].value_05c = 0;
					d2_SetLabelText(slots[sel * 3 + 2], *(int*) 0x14ab264);
					removed = gm_GetElapsedMinutes(r + 0x44, r + 0x52);
					scale = (float) removed;
					cnt = gm_GetElapsedMinutes(r + 0x44, (char*) &gm_GameTime);
					((D2_CONTROL_TL*) (d2_Controls))[handle].value_1f4.real = (float) cnt / scale;
					break;
				}
			}
			total++;
			r = (char*) he_fn_Handlung();
		}
		others = 0;
		if (nslots > 0) {
			sel = 0;
			i = nslots;
			do {
				if (gm_QueryEntities(*(int*) (productionBuilding + 0x5d), 1, 0, slots[sel * 3]) != 0) {
					((D2_CONTROL_TL*) (d2_Controls))[slots[sel * 3 + 1]].value_05c = 0;
					d2_SetLabelText(slots[sel * 3 + 2], *(int*) 0x14ab268);
					others++;
				}
				sel++;
				i--;
			} while (i != 0);
		}
		d2_SetForm(han, 3);
		io_AppendText(
			(char*) (0x17cf),
			productionBuilding,
			(int) (unsigned char) *(base + 0x21) - total - others,
			0x17d4
		);
	} while (main_RunFrameLoop((void*) d2_RunRoomUpgradeDialog, 0x657c7) != 0);
	d2_DestroyForm(han);
}
