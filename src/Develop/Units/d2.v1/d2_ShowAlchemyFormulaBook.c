/* SIZE 0x2f4 */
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
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/game/object_prototype.h"
#include "Develop/Units/d3/d3_object.h"
/* SIZE 0x3cc */
typedef struct {
	char pad0[0xc];
	int xc;
	char pad10[0x3cc - 0x10];
} Screen;

/* Workshop recipe slots: twelve header bytes, then six object/progress pairs. */
typedef struct {
	int object_id;
	float progress;
} AlchemyRecordEntry;
typedef struct {
	int header[3];
	AlchemyRecordEntry entries[6];
} AlchemyRecords;

extern char* d2_CurrentWindow;
#include "Develop/Units/d2.v1/client_dialog_state.h"
extern int g_14b546c;
extern int g_14b5470;
extern int g_14b59e0;
extern float flt_252_0;

#include "Develop/Units/d2.v1/d2_window_view.h"
#include "Develop/client_types.h"
extern List8c_102cbc8 d2_RadioGroupItems[];

int d2_LoadForm(int, int, char*);
void d2_SetOverlayAnimation(int, int);
void d2_CenterDialogWindows(int);
int d2_SetForm(int, int);
void d2_InitWindowBounds(int);
int io_AppendText(char*, ...);
void d2_CreateButtonRow(int, int, int*, int, ...);
int d2_CreateRadioGroup(int, ...);
void d2_AddToRadioGroup(int, int);
void d2_ClearRadioGroup(int);
void d2_UpdateRadioGroup(int);
int d2_AddElementToWindow(int, int, int, int);
int d2_AddWindowValueGauge(int x, int y, int barLength, int value, int maxValue, int resourceId, int flags, int win);
void d2_SetElementEnabled(int, int);
void d2_SetElementFont(int, int);
void io_FormatTextBuffer(char*, char*, ...);
void d2_DrawSegmentedBar(int, int, int, int);
int main_RunFrameLoop(void*, int);
void d2_DestroyForm(int);
void* ahm_GetWorkshopOwner(unsigned char*);
int d2_SendAlchemyResearch(char*, int*);
void d2_ShowModalMessageBox(int, int);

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
	void* associated_object;
} D2_CONTROL_TL;
typedef struct D2_WIN {
	char pad00[0x08];
	short width;
	char pad0a[0x3c4 - 0x0a];
} D2_WIN;
#define WINDOW_WIDTH(windows, index) (((D2_WIN*) (windows))[(index)].width)
#else
#define WINDOW_WIDTH(windows, index) (((Screen*) (windows))[(index)].xc)
#endif
#include "Develop/DieGildeAddOn/game/spiel.h"
/* Absolute-address store: it may alias d2_DialogButtonAction, so the dialog loop
 * reloads that global as native does instead of caching it in a register. */
#if defined(REBREW_GOLD)
/* Gold: the plain global from client_dialog_state.h. */
#elif defined(REBREW_GOLDDETL)
#define d2_DialogCloseRequested (*(int*) 0x0071d770)
#else
#define d2_DialogCloseRequested (*(int*) 0x00774654)
#endif
/* ADDRESS: GOLD 0x0057c950 */
/* ADDRESS: GOLDTL 0x00585030 */
/* ADDRESS: GOLDDETL 0x0056acf0 */
/* ADDRESS: GOLDDE 0x0057c690 */
void d2_ShowAlchemyFormulaBook(int alchemyObjectArg)
{
	char* e;
	char* data;
	AlchemyRecords* records;
	/* 0: form, 1: window, 2 and 3: buttons, 4: radio group, 5..10: recipes */
	int ids[11];
	int two[2];
	int owner;
	char buf[2][0x100];
	AlchemyRecordEntry* src;
	int stamp;
	int prev;
	int sel;
	float frac;
	int count;
	int i;
	int dlg;
	int txt;
	int id;
	int* p;

	e = (char*) alchemyObjectArg;
	data = ahm_GetWorkshopOwner((unsigned char*) alchemyObjectArg);
	records = *(AlchemyRecords**) (e + 0x65);
	prev = he_GetActionProgress(e, &owner, &frac, 0);
	stamp = gm_GameTicks;
	d2_DialogButtonAction = -1;
	ids[0] =d2_LoadForm(0, 0, "Locations\\Domizil\\Alchemistry2");
	d2_SetOverlayAnimation(0, 0);
	d2_CenterDialogWindows(ids[0]);
	d2_SetForm(ids[0],0);
	d2_InitWindowBounds(d2_CurrentWindowId);
	d2_SetForm(ids[0],2);
	ids[1] = d2_CurrentWindowId;
	d2_SetForm(ids[0],1);
	io_AppendText((char*) (0x404f));
	if (data == 0) {
		d2_SetForm(ids[0],2);
		io_AppendText((char*) (0x4051), 0x182);
		do {
			if (io_RightButtonReleased != 0) {
				d2_DialogCloseRequested = 1;
			}
		} while (main_RunFrameLoop((void*) d2_ShowAlchemyFormulaBook, 0x677c7) != 0);
		d2_DestroyForm(ids[0]);
		return;
	}
	d2_SetForm(ids[0],3);
	d2_CreateButtonRow(d2_CurrentWindowId, 0, two, 2, g_14b546c, g_14b5470);
	ids[2] = two[0];
	ids[3] = two[1];
	d2_SetForm(ids[0],2);
	io_AppendText(str_dollar_C);
	ids[4] =d2_CreateRadioGroup(0);
	count = 0;
	src = records->entries;
	p = &ids[5];
	for (i = 0; i < 6; i++, src++) {
		if (src->object_id != 0) {
			int x;
			int y;

			x = (count & 1) * 0xf0 + 10;
			y =(count / 2) * 0x50 + 10;
			id = d2_AddElementToWindow(x, y, src->object_id + 0xdf, ids[1]);
			*p = id;
			((D2_CONTROL_TL*) d2_Controls)[id].value_05c = 1;
			((D2_CONTROL_TL*) d2_Controls)[id].associated_object =
				&((OBJECT_PROTOTYPE*) lpObjektePROT)[src->object_id];
			d2_AddToRadioGroup(ids[4], id);
			io_FormatTextBuffer(buf[0],str_fmt_s, src->object_id * 2 + 0x9a8);
			id = d2_ShowTxt(x + 0x3c, y + 5, buf[0],ids[1]);
			((D2_CONTROL_TL*) d2_Controls)[id].width = WINDOW_WIDTH(d2_Windows, ids[1]) / 2 - 10;
			d2_SetElementFont(id, 0x54);
			d2_DrawSegmentedBar(x + 0x3c, y + 0x19, src->progress * 252.0f, 0x4df);
			count++;
			p++;
		}
	}
	do {
		sel = he_GetActionProgress(e, &owner, &frac, 0);
		d2_SetForm(ids[0],4);
		io_AppendText(str_dollar_C);
		if (sel != 0) {
			dlg = d2_AddWindowValueGauge(
				(WINDOW_WIDTH(d2_CurrentWindow, 0) - 0x12c) / 2,
				0x12,
				0x12c,
				0,
				0x64,
				0x75,
				0x42,
				d2_CurrentWindowId
			);
			if (sel == 1) {
				io_FormatTextBuffer(buf[0],(char*) 0x404b);
			}
			else if (sel == 2) {
				io_FormatTextBuffer(buf[0],(char*) 0x404c, owner * 2 + 0x9a8);
			}
			else if (sel == 3) {
				io_FormatTextBuffer(buf[0],(char*) 0x404d, owner + 0x4172);
			}
			txt = d2_ShowTxt(0, 0, buf[0],d2_CurrentWindowId);
			((D2_CONTROL_TL*) d2_Controls)[txt].width = WINDOW_WIDTH(d2_CurrentWindow, 0);
			((D2_CONTROL_TL*) d2_Controls)[txt].value_06c = 1;
			d2_SetElementFont(txt, 0x54);
			d2_SetElementValue(dlg, 0, 0x64, (int) (frac * 100.0f));
		}
		p = &d2_RadioGroupItems[ids[4]].n;
		d2_SetElementEnabled(ids[3], d2_RadioGroupItems[ids[4]].n != -1 && count != 0 && sel == 0);
		d2_SetElementEnabled(ids[2], sel == 0);
		if (sel != prev || gm_GameTicks > (unsigned int) (stamp + 0x32)) {
			two[0] = *p;
			stamp = gm_GameTicks;
			prev = sel;
			d2_ClearRadioGroup(ids[4]);
			d2_SetForm(ids[0],2);
			io_AppendText(str_dollar_C);
			ids[4] =d2_CreateRadioGroup(0);
			count = 0;
			src = records->entries;
			p = &ids[5];
			for (i = 0; i < 6; i++, src++) {
				if (src->object_id != 0) {
					int x;
					int y;
					int id;

					x = (count & 1) * 0xf0 + 10;
					y =(count / 2) * 0x50 + 10;
					id = d2_AddElementToWindow(x, y, src->object_id + 0xdf, ids[1]);
					*p = id;
					((D2_CONTROL_TL*) d2_Controls)[id].value_05c = 1;
					((D2_CONTROL_TL*) d2_Controls)[id].associated_object =
						&((OBJECT_PROTOTYPE*) lpObjektePROT)[src->object_id];
					d2_AddToRadioGroup(ids[4], id);
					io_FormatTextBuffer(buf[1], str_fmt_s, src->object_id * 2 + 0x9a8);
					id = d2_ShowTxt(x + 0x3c, y + 5, buf[1], ids[1]);
					((D2_CONTROL_TL*) d2_Controls)[id].width = WINDOW_WIDTH(d2_Windows, ids[1]) / 2 - 10;
					d2_SetElementFont(id, 0x54);
					d2_DrawSegmentedBar(x + 0x3c, y + 0x19, src->progress * 252.0f, 0x4df);
					count++;
					p++;
				}
			}
			d2_RadioGroupItems[ids[4]].n = two[0];
			p = &d2_RadioGroupItems[ids[4]].n;
			d2_UpdateRadioGroup(ids[4]);
		}
		if (io_RightButtonReleased != 0) {
			d2_DialogCloseRequested = 1;
		}
		else if (d2_DialogButtonAction != -1) {
			if (d2_CurrentElementId == ids[3]) {
				for (i = 0; i < 6; i++) {
					if (*p != i) {
						continue;
					}
					if (ahm_PickRandomUnknownRecipe((int) data) != 0) {
						he_SendEvent096(e, (int*) records, i);
					}
					else {
						d2_ShowModalMessageBox(g_14b59e0, 0);
					}
				}
			}
			else if (d2_CurrentElementId == ids[2]) {
				d2_SendAlchemyResearch(e, (int*) records);
			}
		}
	} while (main_RunFrameLoop((void*) d2_ShowAlchemyFormulaBook, 0x677c7) != 0);
	d2_ClearRadioGroup(ids[4]);
	d2_DestroyForm(ids[0]);
	d3_EndCameraAndUiMode();
}
#undef d2_DialogCloseRequested
