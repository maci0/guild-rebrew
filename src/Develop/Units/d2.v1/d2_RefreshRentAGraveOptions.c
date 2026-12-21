#include "Develop/DieGildeAddOn/game/object_prototype.h"

/* SIZE 0x2f4 */
struct gadget {
	char pad0[0x38];
	int focus;
	int hot;
	char pad40[0x1c];
	int visible;
	char pad60[0x170];
	int mode;
	char pad1d4[0x11c];
	char* image;
};

/* SIZE 0x41 */
struct icon {
	char pad[0x41];
};

extern int d2_GraveSlotIconIds[4];
extern int d2_GraveSlotObjektIds[4];
extern char* lpObjektePROT;
#include "Develop/DieGildeAddOn/game/game_data.h"

void d2_SetForm(int, int);
int io_AppendText(char*, ...);
#if defined(REBREW_GOLD)
int d2_AddElementToWindow(short, short, int, int);
#else
int d2_AddElementToWindow(int, int, int, int);
#endif
void d2_SetElementEnabled(int, int);
#include "Develop/Units/d2.v1/d2_gui.h"
#ifdef REBREW_GOLD
typedef struct D2_CONTROL_TL {
	char pad00[0x28];
	int value_038;
	int value_03c;
	char pad30[0xc];
	int disabled;
	char pad40[0xc];
	int value_05c;
	char pad50[0x1c0 - 0x50];
	int flags_1d0;
	char pad1c4[0x2e8 - 0x1c4];
	void* associated_object;
} D2_CONTROL_TL;
#endif
/* ADDRESS: GOLDDETL 0x005721b0 */
/* ADDRESS: GOLDDE 0x00583c50 */
void d2_RefreshRentAGraveOptions(char* a, int dlg, int mode, int* ids, int* sel)
{
	char* s;
	int i;

	s = *(char**) (a + 0x65);
	d2_SetForm(dlg, mode);
	io_AppendText((char*) ((int) str_dollar_C));
	for (i = 0; i < 4; i++) {
		ids[i] = d2_AddElementToWindow(6 + i * 0x6c, 0, d2_GraveSlotIconIds[i], d2_CurrentWindowId);
		((D2_CONTROL_TL*) d2_Controls)[ids[i]].value_05c = 1;
		((D2_CONTROL_TL*) d2_Controls)[ids[i]].flags_1d0 = 3;
		((D2_CONTROL_TL*) d2_Controls)[ids[i]].associated_object =
			(char*) &((OBJECT_PROTOTYPE*) lpObjektePROT)[d2_GraveSlotObjektIds[i]];
	}
	d2_SetElementEnabled(ids[1], (unsigned char) s[0x19]);
	d2_SetElementEnabled(ids[2], (unsigned char) s[0x1a]);
	d2_SetElementEnabled(ids[3], (unsigned char) s[0x1b]);
	if (*sel == 3 && s[0x1b] == 1) {
		((D2_CONTROL_TL*) d2_Controls)[ids[3]].value_03c = 1;
	}
	else if (*sel == 2 && s[0x1a] == 1) {
		((D2_CONTROL_TL*) d2_Controls)[ids[2]].value_03c = 1;
	}
	else if (*sel == 1 && s[0x19] == 1) {
		((D2_CONTROL_TL*) d2_Controls)[ids[1]].value_03c = 1;
	}
	else {
		((D2_CONTROL_TL*) d2_Controls)[ids[0]].value_03c = 1;
		*sel = 0;
	}
	((D2_CONTROL_TL*) d2_Controls)[ids[*sel]].value_038 = 1;
}

/* ADDRESS: GOLDDETL 0x00572440 */
/* ADDRESS: GOLDDE 0x00583ef0 */
int d2_UpdateRentGraveOptions(char* building, int unlockedCount, int unused, int* controlIds, int* selectedIndex)
{
	int r;
	int sel;
	int i;

	r = 0;
	sel = -1;
	for (i = 0; i < unlockedCount + 1; i++) {
		d2_SetElementEnabled(controlIds[i], 0);
		((D2_CONTROL_TL*) d2_Controls)[controlIds[i]].value_038 = 0;
	}
	for (i = unlockedCount + 1; i < 4; i++) {
		if (gv_CheckSlotActive(*(void**) (building + 0x65), i)) {
			r = 1;
			d2_SetElementEnabled(controlIds[i], 1);
			if (sel == -1) {
				sel = i;
			}
		}
		else {
			d2_SetElementEnabled(controlIds[i], 0);
			((D2_CONTROL_TL*) d2_Controls)[controlIds[i]].value_038 = 0;
		}
	}
	if (((D2_CONTROL_TL*) d2_Controls)[controlIds[*selectedIndex]].disabled != 0 && sel != -1) {
		*selectedIndex = sel;
		((D2_CONTROL_TL*) d2_Controls)[controlIds[sel]].value_038 = 1;
	}
	return r;
}

#include "Develop/Units/d2.v1/client_dialog_state.h"
extern char str_Locations_Friedhof_RentAGrave[];
extern char str_pct_ia_brackets_s[];

int d2_LoadForm(int, int, char*);
void d2_SetOverlayAnimation(int, int);
void d2_CenterDialogWindows(int);
void d2_InitWindowBounds(int);
int d2_RunFriedhofDialog(char* entity, int a2, int a3, int choice);
int d2_GetWindowListItem(int, int, int);
void d2_SetFormVisibility(int k, int flag);
int main_RunFrameLoop(void*, int);
void d2_DestroyForm(int);

/* ADDRESS: GOLDTL 0x0058cae0 */
/* ADDRESS: GOLD 0x00584520 */
/* ADDRESS: GOLDDETL 0x005727a0 */
/* ADDRESS: GOLDDE 0x00584260 */
int d2_RunRentGraveDialog(char* p, int a1, int a2)
{
	int sel;
	int res;
	int ids[4];
	int d;
	int back;
	int i;

	sel = 0;
	res = 0;
	d = d2_LoadForm(0, 0, str_Locations_Friedhof_RentAGrave);
	d2_SetOverlayAnimation(0, 0);
	d2_CenterDialogWindows(d);
	d2_SetForm(d, 0);
	d2_InitWindowBounds(d2_CurrentWindowId);
	d2_SetForm(d, 1);
	io_AppendText((char*) (0x4113), 0x4112);
	d2_RefreshRentAGraveOptions(p, d, 2, ids, &sel);
	d2_SetForm(d, 3);
	back = d2_GetWindowListItem(d, 3, io_AppendText(str_pct_ia_brackets_s, 0x4119));
	d2_SetElementEnabled(back, d2_UpdateRentGraveOptions(p, a1, a2, ids, &sel));
	d2_DialogButtonAction = -1;
	do {
		if (io_RightButtonReleased != 0) {
			d2_DialogCloseRequested = 1;
		}
		else if (d2_DialogButtonAction != -1) {
			if (d2_CurrentElementId == back) {
				d2_SetFormVisibility(d, 0);
				if (d2_RunFriedhofDialog(p, a1, a2, sel) == 1) {
					res = 1;
					d2_DialogCloseRequested = 1;
				}
				d2_SetFormVisibility(d, 1);
			}
			else {
				for (i = 0; i < 4; i++) {
					if (d2_CurrentElementId == ids[i] && i != sel) {
						goto found;
					}
				}
				continue;
			found:
				sel = i;
				d2_RefreshRentAGraveOptions(p, d, 2, ids, &sel);
				d2_SetElementEnabled(back, d2_UpdateRentGraveOptions(p, a1, a2, ids, &sel));
			}
		}
	} while (main_RunFrameLoop(d2_RunRentGraveDialog, 0x677c7) != 0);
	d2_DestroyForm(d);
	return res;
}

/* ADDRESS: GOLDTL 0x0058d020 */
/* ADDRESS: GOLDDETL 0x00572ce0 */
/* ADDRESS: GOLDDE 0x005847a0 */
void d2_OpenRentAGraveDialog(unsigned char* a0Arg)
{
	char* a0;
	int sel;
	int selected;
	int ids[4];
	int dlg;
	int task;
	int i;

	a0 = (char*) a0Arg;

	sel = 0;
	dlg = d2_LoadForm(0, 0, "Locations\\Friedhof\\RentAGrave");
	d2_SetOverlayAnimation(0, 0);
	d2_CenterDialogWindows(dlg);
	d2_SetForm(dlg, 0);
	d2_InitWindowBounds(d2_CurrentWindowId);
	d2_SetForm(dlg, 1);
	io_AppendText((char*) (0x410a), 0x4108);
	d2_RefreshRentAGraveOptions(a0, dlg, 2, ids, &sel);
	d2_SetForm(dlg, 3);
	task = d2_GetWindowListItem(dlg, 3, io_AppendText("%ia[%s]", 0x4117));
	selected = sel;
	d2_DialogButtonAction = -1;
	do {
		if (io_RightButtonReleased != 0) {
			d2_DialogCloseRequested = 1;
		}
		else if (d2_DialogButtonAction != -1) {
			if (d2_CurrentElementId == task) {
				d2_SetFormVisibility(dlg, 0);
				if (d2_ConfirmRentAGrave(a0, selected) == 1) {
					d2_DialogCloseRequested = 1;
				}
				d2_SetFormVisibility(dlg, 1);
			}
			else {
				for (i = 0; i < 4; i++) {
					if (d2_CurrentElementId == ids[i] && i != selected) {
						sel = i;
						d2_RefreshRentAGraveOptions(a0, dlg, 2, ids, &sel);
						selected = sel;
						break;
					}
				}
			}
		}
	} while (main_RunFrameLoop((void*) d2_OpenRentAGraveDialog, 0x677c7) != 0);
	d2_DestroyForm(dlg);
}
