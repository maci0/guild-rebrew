#include "Develop/Units/d2.v1/d2_gui.h"
#include "Develop/Units/d2.v1/d2_gui_control.h"
#include "Develop/Units/d2.v1/d2_gui_window.h"
extern char* d2_CurrentWindow;
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d2.v1/client_dialog_state.h"
int d2_LoadForm(D2_COORD, D2_COORD, char*);
void d2_CenterDialogWindows(int);
void d2_SetForm(int, int);
int io_AppendText(char*, ...);
int d2_GetWindowListItem(int, int, int);
int d2_AddElementToWindow(D2_COORD, D2_COORD, int, int);
void d2_ShowCenteredText(int, int, int, int, int);
void d2_SetOverlayAnimation(int, int);
void d2_SetFormVisibility(int, int);
int main_RunFrameLoop(void*, int);
void d2_DestroyForm(int);
int d2_RunOfficeListDialog(int, char*, char*, int, void*);
int d2_ShowTabbedSelectionDialog(char*, char*, int, void*);

#include "Develop/Units/vfs/txt_text_ids.h"

/* ADDRESS: GOLDTL 0x005cd440 */
/* ADDRESS: GOLD 0x005c1280 */
/* ADDRESS: GOLDDE 0x005c1130 */
/* ADDRESS: GOLDDETL 0x005aeed0 */
int d2_OpenTargetPicker(char* query, int titleTextId, int unused, void* callback)
{
	int btn[9];
	int order[9];
	int dlg;
	int i;
	int id;
	int result;
	int e;

	order[0] = 0;
	order[1] = 8;
	order[2] = 6;
	order[3] = 4;
	order[4] = 5;
	order[5] = 1;
	order[6] = 2;
	order[7] = 3;
	order[8] = 7;
	dlg = d2_LoadForm(0, 0, "special\\amt1");
	d2_CenterDialogWindows(dlg);
	d2_SetForm(dlg, 2);
	if (titleTextId) {
		io_AppendText((char*) (titleTextId));
	}
	else {
		io_AppendText((char*) (0xa1));
	}
	d2_SetForm(dlg, 3);
	id = d2_GetWindowListItem(dlg, 3, io_AppendText((char*) (0x1687)));
	d2_SetForm(dlg, 1);
	btn[0] = d2_AddElementToWindow(0x45, 0x3c, 0x589, d2_CurrentWindowId);
	btn[1] = d2_AddElementToWindow(0x10f, 0x25, 0x599, d2_CurrentWindowId);
	btn[2] = d2_AddElementToWindow(0x10f, 0x93, 0x58d, d2_CurrentWindowId);
	btn[3] = d2_AddElementToWindow(0x69, 0xab, 0x590, d2_CurrentWindowId);
	btn[4] = d2_AddElementToWindow(0x1b5, 0xab, 0x58c, d2_CurrentWindowId);
	btn[5] = d2_AddElementToWindow(0x45, 0x125, 0x58a, d2_CurrentWindowId);
	btn[6] = d2_AddElementToWindow(0x10f, 0x125, 0x58f, d2_CurrentWindowId);
	btn[7] = d2_AddElementToWindow(0x1d9, 0x125, 0x58b, d2_CurrentWindowId);
	btn[8] = d2_AddElementToWindow(0x1d9, 0x3c, 0x58e, d2_CurrentWindowId);
	i = 0;
	do {
		if (i != 1 || *(int*) (query + 0x18) == 0) {
			e = btn[i];
			((D2_GUI_CONTROL*) d2_Controls)[e].value_05c = 1;
			((D2_GUI_CONTROL*) d2_Controls)[e].flags_1d0 = 3;
		}
		e = btn[i];
		((D2_GUI_CONTROL*) d2_Controls)[e].font = 0x55;
		d2_ShowCenteredText(
			*(int*) (((char*) &txt_TextEntries[4786]) + order[i] * 4),
			((D2_GUI_CONTROL*) d2_Controls)[e].x - ((D2_GUI_WINDOW*) d2_CurrentWindow)->x + 0x20,
			((D2_GUI_CONTROL*) d2_Controls)[e].y - ((D2_GUI_WINDOW*) d2_CurrentWindow)->y - 0x19,
			200,
			0x55
		);
		i++;
	} while (i < 9);
	result = 0;
	d2_SetOverlayAnimation(0, 0);
	d2_DialogButtonAction = -1;
	do {
		if (!amt_HasOccupiedOfficeType7()) {
			((D2_GUI_CONTROL*) d2_Controls)[btn[8]].value_05c = 0;
			((D2_GUI_CONTROL*) d2_Controls)[btn[8]].flags_1d0 = 0;
		}
		else {
			((D2_GUI_CONTROL*) d2_Controls)[btn[8]].value_05c = 1;
			((D2_GUI_CONTROL*) d2_Controls)[btn[8]].flags_1d0 = 3;
		}
		result = 0;
		if (io_RightButtonReleased) {
			d2_DialogCloseRequested = 1;
		}
		else if (d2_DialogButtonAction != -1) {
			for (i = 0; i < 9; i++) {
				if (btn[i] == d2_CurrentElementId) {
					if (i > -1 && i < 9) {
						d2_SetFormVisibility(dlg, 0);
						result = d2_RunOfficeListDialog(order[i], query, (char*) titleTextId, 0, callback);
						d2_SetFormVisibility(dlg, 1);
						goto check;
					}
					break;
				}
			}
			if (d2_CurrentElementId == id) {
				d2_SetFormVisibility(dlg, 0);
				result = d2_ShowTabbedSelectionDialog(query, (char*) titleTextId, -1, callback);
				d2_SetFormVisibility(dlg, 1);
			check:
				if (result && callback == 0 && (*(unsigned char*) (query + 0x14) & 4) == 0) {
					d2_DialogCloseRequested = 1;
				}
			}
		}
	} while (main_RunFrameLoop((void*) d2_OpenTargetPicker, 0x657c7) != 0);
	d2_DestroyForm(dlg);
	return result;
}
