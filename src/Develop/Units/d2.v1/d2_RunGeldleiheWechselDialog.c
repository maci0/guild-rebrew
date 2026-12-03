#include <string.h>
#include "Develop/DieGildeAddOn/game/building_record.h"

typedef struct {
	int sel;
	int pad4[2];
	int id;
	int idx;
	int ent;
	int count;
} ListRow;
/* SIZE 0x1c */

extern char gm_TownTable[];
extern char g_6aac84[];
extern char* d2_Controls;
extern int g_10162e8;
extern int g_10162ec;
extern int g_10162f0;
extern int g_10162f4;
#include "Develop/DieGildeAddOn/game/game_data.h"
extern int d2_DialogButtonAction;
#include "Develop/Units/d2.v1/client_dialog_state.h"
extern char* d2_CurrentWindow;
extern int d2_CurrentWindowId;
extern int g_14ab738;
extern int g_14b5278;
extern char str_empty[];

int __cdecl d2_LoadForm(int, int, char*);
void __cdecl d2_CenterDialogWindows(int);
void __cdecl d2_SetForm(int, int);
int __cdecl d2_GetWindowListItem(int, int, int);
int __cdecl io_AppendText(char*, ...);
int __cdecl main_RunFrameLoop(void*, int);
int __cdecl d2_DrawPanelFrame(int, int, int);
int __cdecl d2_EqualizeWindowButtonWidths(int, int, void*, int);
void __cdecl d2_CreateButtonRow(int, int, int*, int, ...);
int __cdecl gm_SumContainerCredits(int);
void __cdecl d2_PopulateGeldleiheRows(void*, int, int, int);
void __cdecl d2_SetElementEnabled(int, int);
void __cdecl d2_DestroyForm(int);
void __cdecl d3_EndCameraAndUiMode(void);
int __cdecl he_StartHandlungSearch(int, int, int);
int __cdecl he_fn_Handlung(void);
void __cdecl ResetDisplayCounters(void);
int __cdecl d2_PopulateInventoryGrid(int, ListRow*, int, int, char);
int __cdecl d2_FindSelectedListRow(ListRow*);
int __cdecl d2_ConfirmExchangeGoods(char*, int, int, unsigned char);
void __cdecl d2_ClearSelectedControl(void);
void __cdecl d2_CreateGuiWindow(int, int, int, int);
int __cdecl d2_CountActiveListRows(ListRow*);
void __cdecl d2_SetSlotVisibility(int, int);
void __cdecl d2_SetLabelText(int, void*);
void __cdecl d2_ScrollWindow(int, int, int);
void __cdecl d2_RunWechselGebuehrenDialog(char*);
void __cdecl d2_ShowMoneyExchangeDialog(char*);
#include "Develop/Units/d2.v1/d2_gui.h"
#if defined(REBREW_GOLD)
#include "Develop/Units/d2.v1/gold_window.h"
void __cdecl d2_DrawWindowFrame(int, int, int);
int __cdecl d2_ShowTxt(short, short, char*, int);
void __cdecl d2_ApplyElementEnabled(int, int);
void __cdecl d2_ResetSelectedControl(void);
void __cdecl d2_SetElementValue(int, ...);
int __cdecl gm_SumContainerGold(int);
void __cdecl d2_BuildItemList(void*, int, int, int);
void __cdecl d2_SetElementEnabledVisibility(int, int);
#define gm_SumContainerCredits gm_SumContainerGold
#define d2_PopulateGeldleiheRows d2_BuildItemList
#define d2_SetElementEnabled d2_SetElementEnabledVisibility
#define WECHSEL_FORM ((char*)0x62bb44)
#define WECHSEL_EMPTY ((char*)0x631090)
#define WECHSEL_BUTTON1 (*(int*)0x14405d8)
#define WECHSEL_BUTTON2 (*(int*)0x144a118)
#define WECHSEL_ACCEPT 0
#define WECHSEL_FRAME d2_DrawWindowFrame
#define WECHSEL_TEXT d2_ShowTxt
#define WECHSEL_VISIBLE d2_ApplyElementEnabled
#define WECHSEL_CLEAR d2_ResetSelectedControl
#define WECHSEL_VALUE d2_SetElementValue
#define WECHSEL_X(id) ((*(D2_CONTROL_GOLD**)0xf8f080)[id].x)
#define WECHSEL_Y(id) ((*(D2_CONTROL_GOLD**)0xf8f080)[id].y)
#define WECHSEL_HEIGHT(id) ((*(D2_CONTROL_GOLD**)0xf8f080)[id].height)
#define WECHSEL_FONT(id) ((*(D2_CONTROL_GOLD**)0xf8f080)[id].font)
#define WECHSEL_WINDOW_X (((GOLD_GUI_WINDOW*)d2_CurrentWindow)->x)
#define WECHSEL_WINDOW_Y (((GOLD_GUI_WINDOW*)d2_CurrentWindow)->y)
#define WECHSEL_MARGIN(n) (((GOLD_GUI_WINDOW*)0xf8f120)[i].margin[n])
#define WECHSEL_SELF ((void*)0x59d730)
#else
#define WECHSEL_FORM g_6aac84
#define WECHSEL_EMPTY str_empty
#define WECHSEL_BUTTON1 g_14ab738
#define WECHSEL_BUTTON2 g_14b5278
#define WECHSEL_ACCEPT 2
#define WECHSEL_FRAME d2_DrawPanelFrame
#define WECHSEL_TEXT d2_EqualizeWindowButtonWidths
#define WECHSEL_VISIBLE d2_SetSlotVisibility
#define WECHSEL_CLEAR d2_ClearSelectedControl
#define WECHSEL_VALUE d2_CreateGuiWindow
#define WECHSEL_X(id) (((D2_CONTROL_TL*)d2_Controls)[id].x)
#define WECHSEL_Y(id) (((D2_CONTROL_TL*)d2_Controls)[id].y)
#define WECHSEL_HEIGHT(id) (((D2_CONTROL_TL*)d2_Controls)[id].height)
#define WECHSEL_FONT(id) (((D2_CONTROL_TL*)d2_Controls)[id].font)
#define WECHSEL_WINDOW_X (*(int*)(d2_CurrentWindow + 4))
#define WECHSEL_WINDOW_Y (*(int*)(d2_CurrentWindow + 8))
#define WECHSEL_MARGIN(n) (*(int*)(0x10162e8 + i * 0x3cc + (n) * 4))
#define WECHSEL_SELF ((void*)0x5a6880)
#endif
/* ADDRESS: GOLD 0x0059d730 */
/* ADDRESS: GOLDTL 0x005a6880 */
/* ADDRESS: GOLDDE 0x0058b590 */
void __cdecl d2_RunGeldleiheWechselDialog(char* obj)
{
	ListRow list1[16];
	ListRow list2[16];
	int i;
	int h;
	int w1;
	int w2;
	int w3;
	int w4;
	int w0;
	int sel1;
	int sel2;
	int cur;
	int selected = -1;
	int cx;
	int cy;
	int cb;
	int d270;
	int label2;
	int buttons[2];
	char text[0x20];

	for (i = 0; i < 16; i++) {
		list2[i].sel = -1;
		list2[i].id = 0;
		list1[i].sel = -1;
		list1[i].id = 0;
	}
	for (i = 0; i < 4; i++) {
		if (gm_TownTable[i * 0x2f4] != 0) {
			list1[i].id = *(unsigned short*) (gm_TownTable + i * 0x2f4 + 0x54);
			*(unsigned char*)&list1[i].idx = i;
		}
	}
	h = d2_LoadForm(0, 0, WECHSEL_FORM);
	d2_CenterDialogWindows(h);
	d2_SetForm(h, 0);
	WECHSEL_FRAME(d2_CurrentWindowId, 0x73b, 0x73f);
	w2 = d2_GetWindowListItem(h, 0, 2);
	w3 = d2_GetWindowListItem(h, 0, 3);
	w1 = d2_GetWindowListItem(h, 0, 1);
	w0 = d2_GetWindowListItem(h, 0, 0);
	w4 = d2_GetWindowListItem(h, 0, 4);
	d2_SetForm(h, 0);
	cx = WECHSEL_X(w1) - WECHSEL_WINDOW_X + 2;
	cy = WECHSEL_HEIGHT(w1) -
	     WECHSEL_WINDOW_Y + WECHSEL_Y(w1) +
	     2;
	cb = WECHSEL_TEXT(cx, cy, WECHSEL_EMPTY, d2_CurrentWindowId);
	cx = WECHSEL_X(w2) - WECHSEL_WINDOW_X + 2;
	cy = WECHSEL_HEIGHT(w2) -
	     WECHSEL_WINDOW_Y + WECHSEL_Y(w2) +
	     2;
	label2 = WECHSEL_TEXT(cx, cy, WECHSEL_EMPTY, d2_CurrentWindowId);
	WECHSEL_FONT(cb) = 0x54;
	WECHSEL_FONT(label2) = 0x54;
	d2_SetForm(h, 0);
	i = d2_CurrentWindowId;
	WECHSEL_MARGIN(0) = 0xe;
	WECHSEL_MARGIN(1) = 0x18;
	WECHSEL_MARGIN(2) = 0xe;
	WECHSEL_MARGIN(3) = 0xe;
	d2_SetForm(h, 1);
	io_AppendText((char*) (0x1900));
	d2_SetForm(h, 3);
	d2_CreateButtonRow(d2_CurrentWindowId, 0, buttons, 2, WECHSEL_BUTTON1, WECHSEL_BUTTON2);

	d270 = gm_SumContainerCredits(((BUILDING_RECORD*)obj)->f_5d.s32);
	if (d270 <= 0) {
		d2_SetForm(h, 5);
		io_AppendText((char*) (0x190a), obj);
	}
	d2_PopulateGeldleiheRows(list1, h, 4, 0);
	for (i = 0; i < 16; i++) {
		if (list1[i].sel != -1)
			d2_SetElementEnabled(list1[i].sel, 0);
	}
	while (main_RunFrameLoop(WECHSEL_SELF, 0x677c7) != 0) {
		cur = he_StartHandlungSearch(1, 0, 0x27);
		if (cur != 0) {
			while (cur != 0 && *(int*) (cur + 0xac) != ((BUILDING_RECORD*)obj)->entity_id.s32)
				cur = he_fn_Handlung();
		}
		d2_SetForm(h, 2);
		io_AppendText(str_dollar_C);
		io_AppendText((char*) (0x1902), ((BUILDING_RECORD*)obj)->f_69.s32);
		if (cur == 0)
			io_AppendText((char*) (0x1903));
		else
			io_AppendText((char*) (0x1901), gm_TownTable + (unsigned char) ((char*) cur)[0xb0] * 0x2f4);
		if (io_RightButtonReleased != 0)
			d2_DialogCloseRequested = 1;
		ResetDisplayCounters();
		if (cur == 0) {
			selected = d2_PopulateInventoryGrid(((BUILDING_RECORD*)obj)->f_5d.s32, list2, h, 5, 1);
		}
		sel2 = d2_FindSelectedListRow(list1);
		if (cur == 0 && sel2 != -1 && selected != -1) {
			ResetDisplayCounters();
			if (d2_ConfirmExchangeGoods(obj, list2[selected].id, list2[selected].idx,
			             *(unsigned char*)&list1[sel2].idx)) {
				WECHSEL_CLEAR();
				for (i = 0; i < 16; i++) {
					if (list2[i].sel != -1)
						WECHSEL_VALUE(list2[i].sel, 0, 0, 0);
				}
			}
		}
		for (i = 0; i < 16; i++) {
			if (list1[i].sel != -1)
				d2_SetElementEnabled(list1[i].sel,
				             selected != -1 ? 1 : 0);
		}
		sel1 = d2_CountActiveListRows(list2);
		sel2 = d2_CountActiveListRows(list1);
		if (sel1 <= 4) {
			WECHSEL_VISIBLE(w1, 0);
			WECHSEL_VISIBLE(w0, 0);
			WECHSEL_VISIBLE(cb, 0);
		} else {
			WECHSEL_VISIBLE(w1, 1);
			WECHSEL_VISIBLE(w0, 1);
			WECHSEL_VISIBLE(cb, 1);
			itoa(sel1, text, 0xa);
			d2_SetLabelText(cb, text);
		}
		if (sel2 <= 4) {
			WECHSEL_VISIBLE(w2, 0);
			WECHSEL_VISIBLE(w3, 0);
			WECHSEL_VISIBLE(label2, 0);
		} else {
			WECHSEL_VISIBLE(w2, 1);
			WECHSEL_VISIBLE(w3, 1);
			WECHSEL_VISIBLE(label2, 1);
			itoa(sel2, text, 0xa);
			d2_SetLabelText(label2, text);
		}
		if (d2_DialogButtonAction == 3 || d2_DialogButtonAction == 4) {
			cur = d2_CurrentElementId;
			if (cur == w2) {
				d2_SetForm(h, 4);
				d2_ScrollWindow(0, -0x4c, d2_CurrentWindowId);
			} else if (cur == w3) {
				d2_SetForm(h, 4);
				d2_ScrollWindow(0, 0x4c, d2_CurrentWindowId);
			} else if (cur == w1) {
				d2_SetForm(h, 5);
				d2_ScrollWindow(0, -0x4c, d2_CurrentWindowId);
			} else if (cur == w0) {
				d2_SetForm(h, 5);
				d2_ScrollWindow(0, 0x4c, d2_CurrentWindowId);
			}
		}
		if (d2_DialogButtonAction == WECHSEL_ACCEPT) {
			cur = d2_CurrentElementId;
			if (cur == buttons[0])
				d2_RunWechselGebuehrenDialog(obj);
			else if (cur == buttons[1])
				d2_ShowMoneyExchangeDialog(obj);
		}
	}
	ResetDisplayCounters();
	d2_DestroyForm(h);
	d3_EndCameraAndUiMode();
}
