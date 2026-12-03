// SIZE 0x2f4
typedef struct {
	char pad0[0x18];
	int x18;
	char pad1c[0x40];
	int x5c;
	char pad60[0xc];
	int x6c;
	char pad70[0x280];
	int x2f0;
} Ctl;
#include "Develop/DieGildeAddOn/game/object_prototype.h"
// SIZE 0x3cc
typedef struct {
	char pad0[0xc];
	int xc;
	char pad10[0x3cc - 0x10];
} Screen;

extern volatile int gm_GameTicks;
extern int d2_CurrentWindowId;
extern char* d2_CurrentWindow;
extern int d2_DialogButtonAction;
extern int io_RightButtonReleased;
extern int d2_CurrentElementId;
#include "Develop/Units/d2.v1/client_dialog_state.h"
extern int g_14b546c;
extern int g_14b5470;
extern int g_14b59e0;
extern char* lpObjektePROT;
extern float flt_100_0;
extern float g_66413c;

#include "Develop/client_types.h"
#include "Develop/Units/d2.v1/d2_window_view.h"
extern List8c_102cbc8 d2_RadioGroupItems[];

int __cdecl d2_LoadForm(int, int, char*);
void __cdecl d2_SetOverlayAnimation(int, int);
void __cdecl d2_CenterDialogWindows(int);
int __cdecl d2_SetForm(int, int);
void __cdecl d2_InitWindowBounds(int);
int __cdecl io_AppendText(char*, ...);
void __cdecl d2_CreateButtonRow(int, int, int*, int, ...);
int __cdecl d2_CreateRadioGroup(int, ...);
void __cdecl d2_AddToRadioGroup(int, int);
void __cdecl d2_ClearRadioGroup(int);
void __cdecl d2_UpdateRadioGroup(int);
int __cdecl d2_AddElementToWindow(int, int, int, int);
int __cdecl d2_AddWindowValueGauge(int, int, int, int, int, int, int, int);
void __cdecl d2_SetElementEnabled(int, int);
void __cdecl d2_SetElementFont(int, int);
void __cdecl io_FormatTextBuffer(char*, char*, ...);
void __cdecl d2_DrawSegmentedBar(int, int, int, int);
int __cdecl main_RunFrameLoop(void*, int);
void __cdecl d2_DestroyForm(int);
void* __cdecl ahm_GetWorkshopOwner(unsigned char*);
int __cdecl he_GetActionProgress(char*, int*, float*, int);
int __cdecl he_SendEvent096(char*, int*, int);
int __cdecl d2_SendAlchemyResearch(char*, int*);
void __cdecl d2_ShowModalMessageBox(int, int);
void __cdecl d3_EndCameraAndUiMode(void);

#include "Develop/Units/d2.v1/d2_gui.h"
#ifdef REBREW_GOLD
typedef struct D2_CONTROL_TL {
	char pad00[0x14];
	short width;
	char pad16[0x4c - 0x16];
	int value_05c;
	char pad50[0x5c - 0x50];
	int value_06c;
	char pad60[0x2e8 - 0x60];
	void *associated_object;
} D2_CONTROL_TL;
typedef struct D2_WIN {
	char pad00[0x08];
	short width;
	char pad0a[0x3c4 - 0x0a];
} D2_WIN;
#define d2_Controls g_00f8f080
#endif
#include "Develop/DieGildeAddOn/game/spiel.h"

#if defined(REBREW_GOLDDE) /* German twin GOLDDE 0x56acf0: addresses read from its body (D18) */
#define ADDR_6811B0 0x62b800
#else
#define ADDR_6811B0 0x6811b0
#endif
/* ADDRESS: GOLDTL 0x00585030 */
/* ADDRESS: GOLDDE 0x0056acf0 */
void __cdecl d2_ShowAlchemyFormulaBook(int alchemyObjectArg)
{
	char* e;
	char* data;
	int* src; int* records;
	int* ids;
	int items[6];
	int two[2];
	int btn0;
	int btn1;
	char buf[0x100];
	char buf2[0x100];
	int owner;
	float frac;
	int win;
	int wnd;
	int list;
	int sel;
	int prev;
	int stamp;
	int count;
	int i;
	int x;
	int y;
	int item;
	int dlg;

	e = (char*) alchemyObjectArg;
	data = ahm_GetWorkshopOwner((unsigned char*) alchemyObjectArg);
	records = *(int**) (e + 0x65);
	prev = he_GetActionProgress(e, &owner, &frac, 0);
	stamp = gm_GameTicks;
	d2_DialogButtonAction = -1;
	win = d2_LoadForm(0, 0, "Locations\\Domizil\\Alchemistry2");
	d2_SetOverlayAnimation(0, 0);
	d2_CenterDialogWindows(win);
	d2_SetForm(win, 0);
	d2_InitWindowBounds(d2_CurrentWindowId);
	d2_SetForm(win, 2);
	wnd = d2_CurrentWindowId;
	d2_SetForm(win, 1);
	io_AppendText((char*) (0x404f));
	if (data == 0) {
		d2_SetForm(win, 2);
		io_AppendText((char*) (0x4051), 0x182);
		do {
			if (io_RightButtonReleased != 0) {
				d2_DialogCloseRequested = 1;
			}
		} while (main_RunFrameLoop((void*) d2_ShowAlchemyFormulaBook, 0x677c7) != 0);
		d2_DestroyForm(win);
		return;
	}
	d2_SetForm(win, 3);
	d2_CreateButtonRow(d2_CurrentWindowId, 0, two, 2, g_14b546c, g_14b5470);
	btn0 = two[0];
	btn1 = two[1];
	d2_SetForm(win, 2);
	io_AppendText((char*) (ADDR_6811B0));
	list = d2_CreateRadioGroup(0);
	count = 0;
	ids = items;
	src = records + 3;
	for (i = 6; i != 0; i--, src += 2) {
		if (src[0] == 0) {
			continue;
		}
		x = (count & 1) * 0xf0 + 10;
		y = (count / 2) * 0x50 + 10;
		item = d2_AddElementToWindow(x, y, src[0] + 0xdf, wnd);
		*ids = item;
		((D2_CONTROL_TL*) d2_Controls)[item].value_05c = 1;
		*(int*) (&((D2_CONTROL_TL*) d2_Controls)[item].associated_object) = (int) ((char *)&((OBJECT_PROTOTYPE *)lpObjektePROT)[src[0]]);
		d2_AddToRadioGroup(list, item);
		io_FormatTextBuffer(buf, (char*) 0x679060, src[0] * 2 + 0x9a8);
		item = d2_ShowTxt(x + 0x3c, y + 5, buf, wnd);
		((D2_CONTROL_TL*) d2_Controls)[item].width = ((D2_WIN*)d2_Windows)[wnd].width / 2 - 10;
		d2_SetElementFont(item, 0x54);
		d2_DrawSegmentedBar(x + 0x3c, y + 0x19, (int) (*(float*) (src + 1) * g_66413c), 0x4df);
		count++;
		ids++;
	}
	do {
		sel = he_GetActionProgress(e, &owner, &frac, 0);
		d2_SetForm(win, 4);
		io_AppendText((char*) (ADDR_6811B0));
		if (sel != 0) {
			dlg = d2_AddWindowValueGauge((((Screen*) d2_CurrentWindow)->xc - 0x12c) / 2, 0x12, 0x12c, 0, 0x64, 0x75, 0x42, d2_CurrentWindowId);
			if (sel == 1) {
				io_FormatTextBuffer(buf, (char*) 0x404b);
			} else if (sel == 2) {
				io_FormatTextBuffer(buf, (char*) 0x404c, owner * 2 + 0x9a8);
			} else if (sel == 3) {
				io_FormatTextBuffer(buf, (char*) 0x404d, owner + 0x4172);
			}
			item = d2_ShowTxt(0, 0, buf, d2_CurrentWindowId);
			((D2_CONTROL_TL*) d2_Controls)[item].width = ((Screen*) d2_CurrentWindow)->xc;
			((D2_CONTROL_TL*) d2_Controls)[item].value_06c = 1;
			d2_SetElementFont(item, 0x54);
			d2_SetElementValue(dlg, 0, 0x64, (int) (frac * flt_100_0));
		}
		d2_SetElementEnabled(btn1, d2_RadioGroupItems[list].n != -1 && count != 0 && sel == 0);
		d2_SetElementEnabled(btn0, sel == 0);
		if (sel != prev || gm_GameTicks > (unsigned int) (stamp + 0x32)) {
			stamp = gm_GameTicks;
			prev = sel;
			owner = d2_RadioGroupItems[list].n;
			d2_ClearRadioGroup(list);
			d2_SetForm(win, 2);
			io_AppendText((char*) (ADDR_6811B0));
			list = d2_CreateRadioGroup(0);
			count = 0;
			ids = items;
			src = records + 3;
			for (i = 6; i != 0; i--, src += 2) {
				if (src[0] == 0) {
					continue;
				}
				x = (count & 1) * 0xf0 + 10;
				y = (count / 2) * 0x50 + 10;
				item = d2_AddElementToWindow(x, y, src[0] + 0xdf, wnd);
				*ids = item;
				((D2_CONTROL_TL*) d2_Controls)[item].value_05c = 1;
				*(int*) (&((D2_CONTROL_TL*) d2_Controls)[item].associated_object) = (int) ((char *)&((OBJECT_PROTOTYPE *)lpObjektePROT)[src[0]]);
				d2_AddToRadioGroup(list, item);
				io_FormatTextBuffer(buf2, (char*) 0x679060, src[0] * 2 + 0x9a8);
				item = d2_ShowTxt(x + 0x3c, y + 5, buf2, wnd);
				((D2_CONTROL_TL*) d2_Controls)[item].width = ((D2_WIN*)d2_Windows)[wnd].width / 2 - 10;
				d2_SetElementFont(item, 0x54);
				d2_DrawSegmentedBar(x + 0x3c, y + 0x19, (int) (*(float*) (src + 1) * g_66413c), 0x4df);
				count++;
				ids++;
			}
			d2_RadioGroupItems[list].n = owner;
			d2_UpdateRadioGroup(list);
		}
		if (io_RightButtonReleased != 0) {
			d2_DialogCloseRequested = 1;
		} else if (d2_DialogButtonAction != -1) {
			if (d2_CurrentElementId == btn1) {
				for (i = 0; i < 6; i++) {
					if (d2_RadioGroupItems[list].n != i) {
						continue;
					}
					if (ahm_PickRandomUnknownRecipe((int) data) != 0) {
						he_SendEvent096(e, records, i);
					} else {
						d2_ShowModalMessageBox(g_14b59e0, 0);
					}
				}
			} else if (d2_CurrentElementId == btn0) {
				d2_SendAlchemyResearch(e, records);
			}
		}
	} while (main_RunFrameLoop((void*) d2_ShowAlchemyFormulaBook, 0x677c7) != 0);
	d2_ClearRadioGroup(list);
	d2_DestroyForm(win);
	d3_EndCameraAndUiMode();
}
