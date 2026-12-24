#if defined(REBREW_GOLD)
extern char* d2_CurrentWindow;
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d2.v1/client_dialog_state.h"
#include "Develop/Units/d2.v1/d2_gui_control.h"

void* gm_SearchTable67(int);
int d2_LoadForm(D2_COORD, D2_COORD, char*);
void d2_CenterDialogWindows(int);
void d2_SetOverlayAnimation(int, int);
void d2_SetForm(int, int);
int io_AppendText(char*, ...);
int d2_GetWindowListItem(int, int, int);
int gm_GetBuildingTechEffect(unsigned char*, int, int);
int d2_AddElementToWindow(D2_COORD, D2_COORD, int, int);
void d2_SetControlText(int, char*);
int d2_AddWindowValueGauge(int x, int y, int barLength, int value, int maxValue, int resourceId, int flags, int win);
void io_FormatTextBuffer(char*, char*, ...);
int d2_ShowModalMessageBox(void*, int);
int main_RunFrameLoop(void*, int);
void d2_SetGroupVisibility(int, int);
void d2_DestroyForm(int);
void d2_SetElementValue(int, ...);
#include "Develop/DieGildeAddOn/game/gold_client_globals.h"
#include "Develop/Units/d2.v1/d2_gui.h"
#define ADDR_14A9180 ((int) txt_TextEntries + 0x3e60)
#if defined(REBREW_GOLD)
#include "Develop/Units/d2.v1/gold_window.h"
#define CURRENT_WINDOW_HEIGHT (((GOLD_GUI_WINDOW*) d2_CurrentWindow)->height)
#define EFFECT_LABEL_IMAGE 0
#define EFFECT_LABEL_Y (top + count * step)
#else
#define CURRENT_WINDOW_HEIGHT (*(int*) (d2_CurrentWindow + 0x10))
#define EFFECT_LABEL_IMAGE 2
#define EFFECT_LABEL_Y height
#endif
/* ADDRESS: GOLD 0x005b7f20 */
void d2_ShowTechTreeEffects(unsigned char* building)
{
	int table[37] = {1, 2, 0xb, 0xc, 9, 5, 6, 3, 4, 0xa, 0xd, 0xe, 0xf, 0x10, 0x11, 7, 8, 0};
	int elems[37];
	int wins[37];
	char buf[1024];
	int window;
	int elem;
	int label;
	int gauge;
	int found;
	int id;
	int step;
	int height;
#if defined(REBREW_GOLD)
	int top;
#endif
	int entry;
	int type;
	int i;
	int count;

	id = *(int*) (building + 1);
	for (i = 0; i < 0x24; i++) {
		table[i] = i + 1;
	}
	for (i = 0; i < 0x25; i++) {
		elems[i] = -1;
	}
	table[0x24] = 0;
	window = d2_LoadForm(0, 0, "techtree\\auswirkungen");
	d2_CenterDialogWindows(window);
	d2_SetOverlayAnimation(0, 0);
	d2_SetForm(window, 1);
	io_AppendText((char*) (0x17e0), building);
	d2_SetForm(window, 3);
	elem = d2_GetWindowListItem(window, 3, io_AppendText((char*) (0x17e1)));
	d2_SetForm(window, 2);
	count = 0;
	for (i = 0; table[i] != 0; i++) {
		if (gm_SumBuildingComponentValues(building[0], table[i]) != 0) {
			count++;
		}
	}
	step = (10.0f / count * 24.0f);
#if defined(REBREW_GOLD)
	top = (CURRENT_WINDOW_HEIGHT - step * count) / 2 + 0xe;
	height = top;
#else
	height = (CURRENT_WINDOW_HEIGHT - step * count) / 2 + 0xe;
#endif
#if defined(REBREW_GOLD)
	count = 0;
#endif
	entry = table[0];
	for (i = 0; entry != 0; i++) {
		if (gm_SumBuildingComponentValues(building[0], entry) != 0) {
			label = d2_AddElementToWindow(0, EFFECT_LABEL_Y, EFFECT_LABEL_IMAGE, d2_CurrentWindowId);
			wins[i] = label;
			((D2_GUI_CONTROL*) (d2_Controls))[label].flags_1d0 = 3;
			((D2_GUI_CONTROL*) (d2_Controls))[label].font = 0x55;
			io_FormatTextBuffer(buf, "%s:", *(unsigned int*) (entry * 8 + ADDR_14A9180));
			d2_SetControlText(label, buf);
			((D2_GUI_CONTROL*) (d2_Controls))[label].value_05c = 1;
			if (entry == 3) {
				type = 6;
			}
			else if (entry == 0x24) {
				type = 4;
			}
			else {
				type = gm_SumBuildingComponentValues(building[0], entry);
			}
			gauge = d2_AddWindowValueGauge(0x140, height, 0x82, 0, type, 0x6f, 0x56, d2_CurrentWindowId);
			elems[i] = gauge;
			d2_SetElementValue(gauge, 0, type, 0, 0);
#if defined(REBREW_GOLD)
			count++;
#endif
			height += step;
			entry = table[i + 1];
		}
		else {
			wins[i] = -1;
			entry = table[i + 1];
		}
	}
	d2_DialogButtonAction = -1;
	for (;;) {
		found = (int) gm_SearchTable67(id);
		if ((building[0x5b] & 4) != 0 || found == 0) {
			d2_DialogCloseRequested = 1;
		}
		if (io_RightButtonReleased != 0 || (d2_DialogButtonAction != -1 && d2_CurrentElementId == elem)) {
			d2_DialogCloseRequested = 1;
		}
		if (d2_DialogButtonAction != -1) {
			for (i = 0; table[i] != 0; i++) {
				if (wins[i] != -1 && d2_CurrentElementId == wins[i]) {
					io_FormatTextBuffer(buf, "$Z$[%s$]$N%s", table[i] * 2 + 0xf98, table[i] * 2 + 0xf99);
					d2_SetGroupVisibility(window, 0);
					d2_ShowModalMessageBox(buf, 0x10);
					d2_SetGroupVisibility(window, 1);
				}
			}
		}
		for (i = 0; table[i] != 0; i++) {
			entry = table[i];
			if (gm_SumBuildingComponentValues(building[0], entry) != 0 && elems[i] != -1) {
				if (entry == 3) {
					type = 6;
				}
				else if (entry == 0x24) {
					type = 4;
				}
				else {
					type = gm_SumBuildingComponentValues(building[0], entry);
				}
				{
					int effect_value_0;
					int effect_value_1;
					gm_GetBuildingTechEffect(building, entry, 0);
					effect_value_0 = gm_GetBuildingTechEffect(building, entry, 0);
					effect_value_1 = gm_GetBuildingTechEffect(building, entry, 1);
					d2_SetElementValue(elems[i], 0, type, effect_value_1, effect_value_0);
				}
			}
		}
		if (main_RunFrameLoop((void*) d2_ShowTechTreeEffects, 0x677c7) == 0) {
			d2_DestroyForm(window);
			return;
		}
	}
}
#else
extern char* d2_CurrentWindow;
#ifndef REBREW_GOLD
extern char* d2_Controls;
#endif
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d2.v1/client_dialog_state.h"
#include "Develop/DieGildeAddOn/game/building_record.h"

void* gm_SearchTable67(int);
int d2_LoadForm(int, int, char*);
void d2_CenterDialogWindows(int);
void d2_SetOverlayAnimation(int, int);
void d2_SetForm(int, int);
int io_AppendText(char*, ...);
int d2_GetWindowListItem(int, int, int);
int gm_GetBuildingTechEffect(void*, int, int);
int d2_AddElementToWindow(int, int, int, int);
void d2_SetControlText(int, char*);
int d2_AddWindowValueGauge(int x, int y, int barLength, int value, int maxValue, int resourceId, int flags, int win);
void io_FormatTextBuffer(char*, char*, ...);
int d2_ShowModalMessageBox(void*, int);
int main_RunFrameLoop(void*, int);
void d2_SetGroupVisibility(int, int);
void d2_DestroyForm(int);
void d2_SetElementValue(int, ...);
#include "Develop/Units/d2.v1/d2_gui.h"
/* ADDRESS: GOLDTL 0x005c3820 */
/* ADDRESS: GOLDDE 0x005b7dd0 */
/* ADDRESS: GOLDDETL 0x005a5c60 */
void d2_ShowTechTreeEffects(BUILDING_RECORD* building)
{
	int table[37] = {1, 2, 0xb, 0xc, 9, 5, 6, 3, 4, 0xa, 0xd, 0xe, 0xf, 0x10, 0x11, 7, 8, 0};
	int elems[37];
	int wins[37];
	char buf[1024];
	int window;
	int elem;
	int label;
	int gauge;
	int found;
	int id;
	int step;
	int height;
	int type;
	int i;
	int count;
	int effect_value_0;
	int effect_value_1;

	id = building->entity_id.s32;
	for (i = 0; i < 0x24; i++) {
		table[i] = i + 1;
	}
	for (i = 0; i < 0x25; i++) {
		elems[i] = -1;
	}
	table[0x24] = 0;
	window = d2_LoadForm(0, 0, "techtree\\auswirkungen");
	d2_CenterDialogWindows(window);
	d2_SetOverlayAnimation(0, 0);
	d2_SetForm(window, 1);
	io_AppendText((char*) (0x17e0), building);
	d2_SetForm(window, 3);
	elem = d2_GetWindowListItem(window, 3, io_AppendText((char*) (0x17e1)));
	d2_SetForm(window, 2);
	count = 0;
	for (i = 0; table[i] != 0; i++) {
		if (gm_SumBuildingComponentValues(building->type.u8, table[i]) != 0) {
			count++;
		}
	}
	step = (10.0f / count * 24.0f);
	height = (*(int*) (d2_CurrentWindow + 0x10) - step * count) / 2 + 0xe;
	count = 0;
	for (i = 0; table[i] != 0; i++) {
		if (gm_SumBuildingComponentValues(building->type.u8, table[i]) != 0) {
			label = d2_AddElementToWindow(0, height + count * step, 2, d2_CurrentWindowId);
			wins[i] = label;
			((D2_CONTROL_TL*) (d2_Controls))[label].flags_1d0 = 3;
			((D2_CONTROL_TL*) (d2_Controls))[label].font = 0x55;
			io_FormatTextBuffer(buf, "%s:", txt_TextEntries[table[i] * 2 + 0xf98]);
			d2_SetControlText(label, buf);
			((D2_CONTROL_TL*) (d2_Controls))[label].value_05c = 1;
			if (table[i] == 3) {
				type = 6;
			}
			else if (table[i] == 0x24) {
				type = 4;
			}
			else {
				type = gm_SumBuildingComponentValues(building->type.u8, table[i]);
			}
			gauge = d2_AddWindowValueGauge(0x140, height + count * step, 0x82, 0, type, 0x6f, 0x56, d2_CurrentWindowId);
			elems[i] = gauge;
			d2_SetElementValue(gauge, 0, type, 0, 0);
			count++;
		}
		else {
			wins[i] = -1;
		}
	}
	d2_DialogButtonAction = -1;
	for (;;) {
		found = (int) gm_SearchTable67(id);
		if ((building->state_flags.u16 & 0x400) != 0 || found == 0) {
			d2_DialogCloseRequested = 1;
		}
		if (io_RightButtonReleased != 0 || (d2_DialogButtonAction != -1 && d2_CurrentElementId == elem)) {
			d2_DialogCloseRequested = 1;
		}
		if (d2_DialogButtonAction != -1) {
			for (i = 0; table[i] != 0; i++) {
				if (wins[i] != -1 && d2_CurrentElementId == wins[i]) {
					io_FormatTextBuffer(buf, "$Z$[%s$]$N%s", table[i] * 2 + 0xf98, table[i] * 2 + 0xf99);
					d2_SetGroupVisibility(window, 0);
					d2_ShowModalMessageBox(buf, 0x10);
					d2_SetGroupVisibility(window, 1);
				}
			}
		}
		for (i = 0; table[i] != 0; i++) {
			if (gm_SumBuildingComponentValues(building->type.u8, table[i]) != 0 && elems[i] != -1) {
				if (table[i] == 3) {
					type = 6;
				}
				else if (table[i] == 0x24) {
					type = 4;
				}
				else {
					type = gm_SumBuildingComponentValues(building->type.u8, table[i]);
				}
				gm_GetBuildingTechEffect(building, table[i], 0);
				effect_value_0 = gm_GetBuildingTechEffect(building, table[i], 0);
				effect_value_1 = gm_GetBuildingTechEffect(building, table[i], 1);
				d2_SetElementValue(elems[i], 0, type, effect_value_1, effect_value_0);
			}
		}
		if (main_RunFrameLoop((void*) d2_ShowTechTreeEffects, 0x677c7) == 0) {
			d2_DestroyForm(window);
			return;
		}
	}
}
#endif
