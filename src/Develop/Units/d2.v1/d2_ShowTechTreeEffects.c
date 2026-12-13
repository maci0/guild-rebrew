extern char* d2_CurrentWindow;
#ifndef REBREW_GOLD
extern char* d2_Controls;
#endif
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d2.v1/client_dialog_state.h"

void* gm_SearchTable67(int);
int d2_LoadForm(int, int, char*);
void d2_CenterDialogWindows(int);
void d2_SetOverlayAnimation(int, int);
void d2_SetForm(int, int);
int io_AppendText(char*, ...);
int d2_GetWindowListItem(int, int, int);
int gm_GetBuildingTechEffect(unsigned char*, int, int);
int d2_AddElementToWindow(int, int, int, int);
void d2_SetControlText(int, char*);
int d2_AddWindowValueGauge(int, int, int, int, int, int, int, int);
void io_FormatTextBuffer(char*, char*, ...);
int d2_ShowModalMessageBox(void*, int);
int main_RunFrameLoop(void*, int);
void d2_SetGroupVisibility(int, int);
void d2_DestroyForm(int);
void d2_SetElementValue(int, ...);
#include "Develop/Units/d2.v1/d2_gui.h"
#if defined(REBREW_GOLDDE) /* German twins GOLDDE 0x5a5c60: paired native operands (D18) */
#define ADDR_14A9180 0x144e0e0
#else
#define ADDR_14A9180 0x14a9180
#endif
/* ADDRESS: GOLDTL 0x005c3820 */
/* ADDRESS: GOLDDE 0x005a5c60 */
void d2_ShowTechTreeEffects(unsigned char* building, unsigned char* a1)
{
	int table[37] = {1, 2, 0xb, 0xc, 9, 5, 6, 3, 4, 0xa, 0xd, 0xe, 0xf, 0x10, 0x11, 7, 8, 0};
	int elems[37];
	int wins[37];
	char buf[1024];
	int id;
	int entry;
	int count;
	int window;
	int elem;
	int found;
	int step;
	volatile int height;
	int i;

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
	entry = table[0];
	count = 0;
	entry = table[0];
	if (entry != 0) {
		int* p;
		int e;
		p = table;
		e = entry;
		for (; e != 0; p++) {
			if (gm_SumBuildingComponentValues(building[0], e) != 0) {
				count++;
			}
			e = p[1];
		}
	}
	step = (10.0f / count * 24.0f);
	height = (*(int*) (d2_CurrentWindow + 0x10) - step * count) / 2 + 0xe;
	{
		int idx;
		int lbl;
		int e;
		int g;
		int t;
		if (entry != 0) {
			e = entry;
			idx = 0;
			for (; e != 0; idx++) {
				if (gm_SumBuildingComponentValues(building[0], e) != 0) {
					lbl = d2_AddElementToWindow(0, height, 2, d2_CurrentWindowId);
					wins[idx] = lbl;
					((D2_CONTROL_TL*) (d2_Controls))[lbl].flags_1d0 = 3;
					((D2_CONTROL_TL*) (d2_Controls))[lbl].font = 0x55;
					io_FormatTextBuffer(buf, "%s:", *(unsigned int*) (e * 8 + ADDR_14A9180));
					d2_SetControlText(lbl, buf);
					((D2_CONTROL_TL*) (d2_Controls))[lbl].value_05c = 1;
					if (e == 3) {
						t = 6;
					}
					else if (e == 0x24) {
						t = 4;
					}
					else {
						t = gm_SumBuildingComponentValues(building[0], e);
					}
					g = d2_AddWindowValueGauge(0x140, height, 0x82, 0, t, 0x6f, 0x56, d2_CurrentWindowId);
					elems[idx] = g;
					d2_SetElementValue(g, 0, t, 0, 0);
					height += step;
				}
				else {
					wins[idx] = -1;
				}
				e = table[idx + 1];
			}
		}
	}
	d2_DialogButtonAction = -1;
	for (;;) {
		found = (int) gm_SearchTable67(id);
		if ((a1[0x5b] & 4) != 0 || found == 0) {
			d2_DialogCloseRequested = 1;
		}
		if (io_RightButtonReleased != 0 || (d2_DialogButtonAction != -1 && d2_CurrentElementId == elem)) {
			d2_DialogCloseRequested = 1;
		}
		if (d2_DialogButtonAction != -1) {
			int e;
			int idx;
			for (idx = 0, e = entry; e != 0; idx++) {
				if (-1 != wins[idx] && d2_CurrentElementId == wins[idx]) {
					io_FormatTextBuffer(buf, "$Z$[%s$]$N%s", e * 2 + 0xf98, e * 2 + 0xf99);
					d2_SetGroupVisibility(window, 0);
					d2_ShowModalMessageBox(buf, 0x10);
					d2_SetGroupVisibility(window, 1);
				}
				e = table[idx + 1];
			}
		}
		{
			int e;
			unsigned char* b;
			int idx;
			int v1;
			int v0;
			int t;
			for (idx = 0, e = entry; e != 0; idx++) {
				b = building;
				if (gm_SumBuildingComponentValues(b[0], e) != 0 && -1 != elems[idx]) {
					if (e == 3) {
						t = 6;
					}
					else if (e == 0x24) {
						t = 4;
					}
					else {
						t = gm_SumBuildingComponentValues(b[0], e);
					}
					gm_GetBuildingTechEffect(b, e, 0);
					v0 = gm_GetBuildingTechEffect(b, e, 0);
					v1 = gm_GetBuildingTechEffect(b, e, 1);
					d2_SetElementValue(elems[idx], 0, t, v1, v0);
				}
				e = table[idx + 1];
			}
		}
		if (main_RunFrameLoop((void*) d2_ShowTechTreeEffects, 0x677c7) == 0) {
			d2_DestroyForm(window);
			return;
		}
	}
}
