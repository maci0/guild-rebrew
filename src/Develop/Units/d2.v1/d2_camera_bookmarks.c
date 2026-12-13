#include <string.h>
#pragma intrinsic(memset)


/* ADDRESS: GOLDTL 0x00591c30 */
/* ADDRESS: GOLDDE 0x005778e0 */
void d2_ClearBookmarkSlot(char* p)
{
	*(int*) (p + 4) = -1;
	*(int*) (p + 8) = -1;
}

typedef struct {
	char c;
	char pad[3];
	int a;
	int b;
} Ent591c;
/* SIZE 0xc */

#include "Develop/client_types.h"
extern Slot_779d00 main_CameraBookmarks[];


/* ADDRESS: GOLDTL 0x00591c40 */
/* ADDRESS: GOLDDE 0x005778f0 */
void d2_ResetBookmarkSlots(void)
{
	int i;

	memset(((Ent591c*)main_CameraBookmarks), 0, sizeof(Ent591c[11]));
	for (i = 0; i < 11; i++) {
		((Ent591c*)main_CameraBookmarks)[i].c = (i + 0x3b);
		if (i == 10) {
			((Ent591c*)main_CameraBookmarks)[10].c = 0x57;
		}
		d2_ClearBookmarkSlot((char*) &((Ent591c*)main_CameraBookmarks)[i]);
	}
}

#include "Develop/DieGildeAddOn/game/building_record.h"
typedef struct DialogItem {
	char pad0[0x18];
	int f18;
	char pad1c[0x58];
	int f5c;
	char pad60[0x84 - 0x60];
	int f84;
	char pad88[0x1a4 - 0x88];
	int f1a4;
} DialogItem;
#include "Develop/DieGildeAddOn/game/client_data.h"
#include "Develop/Units/d2.v1/client_dialog_state.h"
void d2_PruneBookmarkSlots(void);
int d2_LoadForm(int, int, char*);
void d2_CenterDialogWindows(int);
int d2_SetForm(int, int);
void d2_InitWindowBounds(int);
void d2_SetOverlayAnimation(int, int);
int io_AppendText(char*, ...);
int d2_GetFormWindow(int, int);
int d2_CreateWindowScrollbar(int, int, int, int, int, int*, int*, int*);
void d2_CreateButtonRow(int, int, int*, int, int, int);
void d2_ResetSelectionAndInput(void);
void d2_ClearRadioGroup(int);
int d2_ClearWindowChildren(int, int);
int d2_CreateRadioGroup(int, ...);
int d2_AddElementToWindow(int, int, int, int);
void d2_AddToRadioGroup(int, int);
void* gm_SearchTable67(int);
void* gm_FindRecordById(int);
int io_FormatTextBuffer(char*, int, ...);
#if !defined(REBREW_GOLD)
int d2_ShowTxt(int, int, char*, int);
#endif
void d2_SelectRadioGroup(int, int);
void d2_SaveBookmarkSlot(int);
void d2_UpdateRadioGroup(int);
void d2_SetElementEnabled(int, int);
void d2_FocusBookmarkSlot(void);
int main_RunFrameLoop(int, int); void d2_DestroyForm(int);
#include "Develop/Units/d2.v1/d2_gui.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#if defined(REBREW_GOLDDE) /* German twin GOLDDE 0x577b50: addresses read from its body (D18) */
#define ADDR_779D04 0x722084
#elif defined(REBREW_GOLD)
#define ADDR_779D04 0x6f5ec4
#else
#define ADDR_779D04 0x779d04
#endif
#if defined(REBREW_GOLD)
extern char io_LastKeyScancode;
#define D2_CTRL_ARR ((D2_CONTROL_GOLD*) d2_Controls)
#define ADDR_6A9B54 0x62aa38
#define ADDR_6A9B48 0x62aa2c
#define ADDR_6A9B44 0x62aa28
#define ADDR_14AD4CC 0x144236c
#define ADDR_14AD4C8 0x1442368
#define ADDR_14AD494 0x1442334
#define ADDR_779D08 0x6f5ec8
#define ADDR_779D8C 0x6f5f4c
#define ADDR_67D370 0x5fe710
#elif defined(REBREW_GOLDDE) /* German twins GOLDDE 0x577b50, paired with GOLDTL operands (D18) */
#define D2_CTRL_ARR ((D2_CONTROL_TL*) (*(int*) &d2_Controls))
#define ADDR_6A9B54 0x653cf8
#define ADDR_6A9B48 0x653cec
#define ADDR_6A9B44 0x653ce8
#define ADDR_14AD4CC 0x145242c
#define ADDR_14AD4C8 0x1452428
#define ADDR_14AD494 0x14523f4
#define ADDR_779D08 0x722088
#define ADDR_779D8C 0x72210c
#define ADDR_67D370 0x627b78
#else
#define D2_CTRL_ARR ((D2_CONTROL_TL*) (*(int*) &d2_Controls))
#define ADDR_6A9B54 0x6a9b54
#define ADDR_6A9B48 0x6a9b48
#define ADDR_6A9B44 0x6a9b44
#define ADDR_14AD4CC 0x14ad4cc
#define ADDR_14AD4C8 0x14ad4c8
#define ADDR_14AD494 0x14ad494
#define ADDR_779D08 0x779d08
#define ADDR_779D8C 0x779d8c
#define ADDR_67D370 0x67d370
#endif
/* ADDRESS: GOLDTL 0x00591ea0 */
/* ADDRESS: GOLDDE 0x00577b50 */
void d2_RunGebHotkeysDialog(void)
{
	int clicks[2];
	int v3;
	int win;
	int old_sel;
	int last_win;
	int redraw;
	int item;
	int y;
	int yy;
	int i;
	int slot;
	BUILDING_RECORD* ent;
	unsigned short* res;
	int* row;
	int b1;
	int b2;
	int b3;
	char buf[0x100];

	last_win = -1;
	old_sel = -1;
	redraw = 1;
	d2_PruneBookmarkSlots();
	win = d2_LoadForm(0, 0, (char*) ADDR_6A9B54);
	item = win;
	d2_CenterDialogWindows(win);
	d2_SetForm(win, 0);
	d2_InitWindowBounds(*&d2_CurrentWindowId);
	d2_SetOverlayAnimation(0, 0);
	d2_SetForm(win, 2);
	io_AppendText((char*) (0x205b));
	d2_SetForm(win, 0);
	d2_CreateWindowScrollbar(0x214, 0x168, *&d2_CurrentWindowId, d2_GetFormWindow(win, redraw), 0x38, &b1, &b2, &b3);
	d2_SetForm(win, 3);
	d2_CreateButtonRow(*&d2_CurrentWindowId, 0, clicks, 2, *(int*) ADDR_14AD4CC, *(int*) ADDR_14AD4C8);
	d2_ResetSelectionAndInput();
	y = -0x8c;
	do {
		if (redraw) {
			d2_SetForm(win, 1);
			if (last_win != -1) {
				old_sel = *(int*) ((char*) d2_RadioGroupItems + y);
				d2_ClearRadioGroup(last_win);
			}
			d2_ClearWindowChildren(*&d2_CurrentWindowId, 1);
			last_win = d2_CreateRadioGroup(0);
			slot = last_win * 0x8c;
			y = slot;
			*(int*) ((char*) d2_RadioGroups + y) = 1;
			i = 0;
			do {
				ent = 0;
				res = 0;
				item = d2_AddElementToWindow(0x10, (i * 0x38 + 9) - 5, i + 0x769, *&d2_CurrentWindowId);
				d2_AddToRadioGroup(last_win, item);
				if (((int*) ADDR_779D08)[i * 3 - 1] != -1) {
					ent = gm_SearchTable67(((int*) ADDR_779D08)[i * 3 - 1]);
				}
				if (((int*) ADDR_779D08)[i * 3] != -1) {
					res = gm_FindRecordById(((int*) ADDR_779D08)[i * 3]);
				}
				if (ent != 0) {
					d2_AddElementToWindow(0x60, (i * 0x38 + 9) - 9, ent->type.u8 + 0x427, *&d2_CurrentWindowId);
					v3 = ent->slot_index.u16;
					io_FormatTextBuffer(buf, ADDR_6A9B48, v3, ent);
					v3 = d2_ShowTxt(0x9c, i * 0x38 + 9, buf, *&d2_CurrentWindowId);
					D2_CTRL_ARR[v3].width = 0x80;
					D2_CTRL_ARR[v3].font = 0x54;
				}
				else {
					v3 = d2_ShowTxt(0x60, i * 0x38 + 9, *(char**) ADDR_14AD494, *&d2_CurrentWindowId);
					D2_CTRL_ARR[v3].font = 0x53;
				}
				if (res != 0 && *res != 0xfd) {
					d2_AddElementToWindow(0x128, (i * 0x38 + 9) - 9, *res + 0xdf, *&d2_CurrentWindowId);
					io_FormatTextBuffer(buf, ADDR_6A9B44, (int) *res * 2 + 0x9a8);
					v3 = d2_ShowTxt(0x164, (i * 0x38 + 9) + 9, buf, *&d2_CurrentWindowId);
					D2_CTRL_ARR[v3].width = 0x80;
					D2_CTRL_ARR[v3].font = 0x54;
				}
			} while (++i < 11);
			d2_SelectRadioGroup(last_win, old_sel);
			redraw = 0;
		}
		if (io_RightButtonReleased != 0 || *&io_LastKeyScancode == 'X' || *&io_LastKeyScancode == 1) {
			d2_DialogCloseRequested = 1;
		}
		if (*&d2_DialogButtonAction != -1) {
			if (d2_CurrentElementId == clicks[1]) {
				if (*(int*) ((char*) d2_RadioGroupItems + y) != -1) {
					d2_ClearBookmarkSlot((char*) &main_CameraBookmarks[*(int*) ((char*) d2_RadioGroupItems + y)]);
					redraw = 1;
				}
			}
			if (d2_CurrentElementId == clicks[0]) {
				if (*(int*) ((char*) d2_RadioGroupItems + y) != -1) {
					d2_SaveBookmarkSlot(*(int*) ((char*) d2_RadioGroupItems + y));
					redraw = 1;
				}
			}
		}
		d2_UpdateRadioGroup(last_win);
		item = *(int*) ((char*) d2_RadioGroupItems + y);
		if (item != -1 && *(int*) (item * 0xc + ADDR_779D04) != -1) {
			d2_SetElementEnabled(clicks[1], 1);
		}
		else {
			d2_SetElementEnabled(clicks[1], 0);
		}
		if (*(int*) ((char*) d2_RadioGroupItems + y) == -1) {
			d2_SetElementEnabled(clicks[0], 0);
		}
		else {
			d2_SetElementEnabled(clicks[0], 1);
		}
		d2_FocusBookmarkSlot();
	} while (main_RunFrameLoop((int) d2_RunGebHotkeysDialog, 0x657c7));
	d2_ClearRadioGroup(last_win);
	d2_DestroyForm(win);
}
