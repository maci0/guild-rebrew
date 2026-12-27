/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Units/units_storage.h"
#include "Units/d2.v1/d2_storage.h"
#include "DieGildeAddOn/windows/windows_storage.h"
#include "DieGildeAddOn/game/game_storage.h"
#include "DieGildeAddOn/ai/ai_storage.h"
#include "Develop/Units/d2.v1/d2_gui.h"
#include "Develop/Units/d2.v1/d2_gui_control.h"
#include "Develop/Units/d2.v1/d2_window_view.h"
#include "Develop/DieGildeAddOn/game/game_player.h"
#include "Develop/DieGildeAddOn/game/entity_record.h"
#include "Develop/DieGildeAddOn/game/game_law.h"
#include "Develop/DieGildeAddOn/game/game_law_record.h"
#include "Develop/Units/d2.v1/d2_win.h"
#include "Develop/client_types.h"
#include "Develop/DieGildeAddOn/game/building_record.h"
#include "Develop/Units/d2.v1/client_dialog_state.h"
#include "Develop/DieGildeAddOn/game/spiel.h"
#include "Develop/DieGildeAddOn/game/he_action_record.h"
#include <string.h>
#include "Develop/DieGildeAddOn/game/game_timestamp.h"
#include "Develop/DieGildeAddOn/loadsave/dynamic_entity_save.h"
#include "Develop/Units/d2.v1/d2_window.h"
#include "Develop/Units/vfs/txt_text_ids.h"
#include "Develop/DieGildeAddOn/game/aemter.h"
#include "Develop/DieGildeAddOn/game/client_data.h"
#include "Develop/Units/d2.v1/d2_gui_window.h"
#include "Develop/Units/d3/d3_object.h"
#include "Develop/DieGildeAddOn/game/building_prototype.h"
#include "Develop/Units/m_alloc/m_alloc.h"
#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/DieGildeAddOn/command/cm_change_player_identity_cmd.h"
#include "Develop/DieGildeAddOn/game/object_prototype.h"
#include "Develop/DieGildeAddOn/command/command.h"
#include "Develop/DieGildeAddOn/game/he_message_header.h"
#include "Develop/Units/d2.v1/client_dialog_helpers.h"
#include <stdlib.h>
#include "Develop/DieGildeAddOn/game/client_actions.h"
#include <stdio.h>
/* clang-format on */

const int d2_DialogsRdataConst = 8;
unsigned short d2_CityStatsSeriesMask = 0;
unsigned int d2_SelectionDialogActiveTab = 0;
int d2_ProdSettingsFocusMode = 0;

/* --- d2_ClampAmountToRange.c --- */
#define MIN(a, b) ((a) < (b) ? (a) : (b))
#define MAX(a, b) ((a) > (b) ? (a) : (b))

/* ADDRESS: GOLDDETL 0x005aae90 */
/* ADDRESS: GOLDDE 0x005bd060 */
int d2_ClampAmountToRange(int lo, int v, int n, int* out)
{
	int hi;

	if (lo < 1 || n < 1) {
		return 0;
	}
	hi = n * 10000 + lo;
	*out = MAX(MIN(v, hi), lo);
	return 1;
}

/* --- d2_ShowCenteredText.c --- */

/* Offset of the paint box of a window. */
#ifdef REBREW_GOLD
#define WINDOW_PAINT_BOX 0x28
#else
#define WINDOW_PAINT_BOX 0x38
#endif

extern int d2_LastTextWidth;
extern int d2_LastTextHeight;
extern int d2_LastTextMinX;
extern int d2_LastTextMinY;

void d2_SelectFont(int font);
void d2_DrawWordWrappedText(int x, int y, int width, int height, int unused, int text, int flags);
void d2_ClearPaintboxRect(int x, int y, int width, int height);
void d2_SetElementFont(int id, int font);

/* ADDRESS: GOLD 0x005bd210 */
/* ADDRESS: GOLDDETL 0x005aaef0 */
/* ADDRESS: GOLDDE 0x005bd0c0 */
void d2_ShowCenteredText(int text, int x, int y, int width, int font)
{
	int id;

	d2_SelectFont(font);
#ifdef REBREW_GOLD
	if (*(int*) ((char*) &((GOLD_GUI_WINDOW*) d2_FramePool.d2_Windows)[d2_CurrentWindowId] + WINDOW_PAINT_BOX) != 0) {
#else
	if (*(int*) ((char*) &((Win_1015f40*) d2_FramePool.d2_Windows)[d2_CurrentWindowId] + WINDOW_PAINT_BOX) != 0) {
#endif
		d2_DrawWordWrappedText(x - width / 2, y, width, 0x140, 0, text, 8);
		d2_ClearPaintboxRect(d2_LastTextMinX, d2_LastTextMinY, d2_LastTextWidth, d2_LastTextHeight);
	}
	id = d2_ShowTxt(x - width / 2, y, (char*) text, d2_CurrentWindowId);
	((D2_GUI_CONTROL*) d2_GuiElementTable)[id].value_06c = 1;
	((D2_GUI_CONTROL*) d2_GuiElementTable)[id].width = width;
	d2_SetElementFont(id, font);
}

/* --- d2_CreateRightAlignedText.c --- */

/* ADDRESS: GOLD 0x005bd2e0 */
/* ADDRESS: GOLDDETL 0x005aafc0 */
/* ADDRESS: GOLDDE 0x005bd190 */
void d2_CreateRightAlignedText(int text, int right, int y, int width, int font)
{
	int control;

	control = d2_ShowTxt(right - width, y, (char*) text, d2_CurrentWindowId);
	((D2_GUI_CONTROL*) d2_GuiElementTable)[control].value_070 = 1;
	((D2_GUI_CONTROL*) d2_GuiElementTable)[control].width = (D2_COORD) width;
	d2_SetElementFont(control, font);
}

/* --- d2_ShowWrappedText.c --- */

/* SIZE 0x2f4 */
typedef struct {
	char pad0[0x18];
	int f18;
	char pad1[0x54];
	int f70;
	char pad2[0x280];
} Obj;

/* ADDRESS: GOLDDETL 0x005ab020 */
/* ADDRESS: GOLD 0x005bd340 */
/* ADDRESS: GOLDDE 0x005bd1f0 */
void d2_ShowWrappedText(int text, int x, int y, int d, int e)
{
	int idx;

	idx = d2_ShowTxt(x, y, (char*) text, *(int*) &d2_CurrentWindowId);
#if defined(REBREW_GOLD)
	((D2_CONTROL_GOLD*) d2_GuiElementTable)[idx].right_aligned = 0;
	((D2_CONTROL_GOLD*) d2_GuiElementTable)[idx].width = d;
#else
	((D2_CONTROL_TL*) d2_GuiElementTable)[idx].value_070 = 0;
	((D2_CONTROL_TL*) d2_GuiElementTable)[idx].width = d;
#endif
	d2_SetElementFont(idx, e);
}

/* --- d2_DrawLawCandidateStatus.c --- */

#if defined(REBREW_GOLD)
int d2_AddElementToWindow(short, short, int, int);
#else
int d2_AddElementToWindow(int, int, int, int);
#endif

/* ADDRESS: GOLD 0x005bd3a0 */
/* ADDRESS: GOLDDETL 0x005ab080 */
/* ADDRESS: GOLDDE 0x005bd250 */
void d2_DrawLawCandidateStatus(int* o)
{
	GM_LAW_ENTRY info;
	int i;

	if (o[0] != -1) {
		if (gm_GetLawEntry(o[5], &info) != 0 && info.value != 0 && info.severity != 0) {
			d2_SetForm(o[0], o[1]);
			for (i = 0; i < info.severity; i++) {
				d2_AddElementToWindow(5 + i * 16, 5, 0x526, d2_CurrentWindowId);
			}
		}
		if (o[4] <= 4) {
			d2_SetForm(o[0], o[2]);
			io_AppendText("$C$Z%s", o[4] + 0x16b7);
			d2_SetForm(o[0], o[3]);
			d2_DrawSkillBar(
				0,
				6,
				(char*) &((ENTITY_RECORD*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[gm_LocalPlayerSlot],
				o[4],
				0x4df
			);
		}
	}
}

/* --- d2_PopulateKreditCards.c --- */

/* SIZE 0x3cc */

typedef struct {
	int text;
	int icon;
	char* obj;
} DLG_5_Row;
/* SIZE 0xc */

#if defined(REBREW_GOLD)
typedef struct {
	char pad0[8];
	short width;
} DLG_5_Screen;
#else
typedef struct {
	int x0;
	char pad4[8];
	int width;
} DLG_5_Screen;
#endif

extern char* d2_CurrentWindow;
#ifndef REBREW_GOLD
#endif

#if defined(REBREW_GOLD)
int d2_CreateChildWindow(short, short, short, short, unsigned int, int);
#else
int d2_CreateChildWindow(int, int, int, int, int, int);
#endif
void* gm_SearchTable67(int);

/* ADDRESS: GOLDDETL 0x005ab170 */
/* ADDRESS: GOLDDE 0x005bd330 */
void d2_PopulateKreditCards(unsigned short* who, int max, DLG_5_Row* rows, int dlg, int n)
{
	char* list[9];
	int w;
	int i;
	int cnt;
	void* t;

	if (max >= 9) {
		max = 9;
	}
	cnt = he_GetActiveKrediteByBorrower(*who, 0, list);
	w = *(short*) (d2_FileObjTable + 0x269d8);
	if (cnt >= max) {
		cnt = max;
	}
	for (i = 0; i < cnt; i++) {
		d2_SetForm(dlg, n);
		rows[i].icon = d2_AddElementToWindow(
			(((DLG_5_Screen*) d2_CurrentWindow)->width - w) >> 1,
			i * 0x80,
			0x75a,
			d2_CurrentWindowId
		);
		rows[i].text = d2_CreateChildWindow(
			(((DLG_5_Screen*) d2_CurrentWindow)->width - w) >> 1,
			i * 0x80 + 4,
			w,
			0x72,
			0x10,
			d2_CurrentWindowId
		);
		rows[i].obj = list[i];
#if defined(REBREW_GOLD)
		((GOLD_GUI_WINDOW*) d2_FramePool.d2_Windows)[rows[i].text].font = 0x56;
		((GOLD_GUI_WINDOW*) d2_FramePool.d2_Windows)[rows[i].text].text_margin[0] = 0x10;
#else
		*(int*) &((D2_WIN*) ((Win_1015f40*) d2_FramePool.d2_Windows))[rows[i].text].pad280[12] = 0x56;
		*(int*) &((D2_WIN*) ((Win_1015f40*) d2_FramePool.d2_Windows))[rows[i].text].pad14[4] = 0x10;
#endif
		t = gm_SearchTable67(*(int*) (rows[i].obj + 0xac));
		if (t != 0) {
			io_AppendText(
				(char*) (0x1f41),
				t,
				*(int*) (rows[i].obj + 0xb4),
				*(int*) (rows[i].obj + 0xc0),
				rows[i].obj + 0xc4
			);
		}
	}
}

/* --- d2_PopulateOwnerBuildingList.c --- */
void* memset(void*, int, unsigned int);
#pragma intrinsic(memset)

typedef struct {
	char pad0[0x5c];
	int x5c;
	char pad60[0x170];
	int x1d0;
	char pad1d4[0x11c];
	char* x2f0;
} DLG_6_Slot;
/* SIZE 0x2f4 */

char* gm_StartFilteredEntitySearch(int, int, int);
char* gm_AddObjekt(void);
char* gm_FindNextFilteredEntity(void);
int gm_CalculateGebaeudeValue(char*, int);

/* ADDRESS: GOLDDETL 0x005ab2b0 */
/* ADDRESS: GOLDDE 0x005bd470 */
int d2_PopulateOwnerBuildingList(unsigned short* who, int n, int* arr)
{
	int cnt;
	int flag;
	char buf[0x100];
	char* e;
	int v;
	int h;

	flag = 0;
	if (n > 0 && arr != 0) {
		flag = 1;
		memset(arr, 0xff, n * 4);
	}
	h = 0;
	cnt = 0;
	for (e = gm_StartFilteredEntitySearch(1, 4, *who); e != 0; e = gm_FindNextFilteredEntity()) {
		if (e[0x5a] & 1) {
			continue;
		}
		v = gm_CalculateGebaeudeValue(e, e[0x5c]);
		h = d2_AddElementToWindow(0x20, cnt * 0x40, (unsigned char) e[0] + 0x427, d2_CurrentWindowId);
		io_FormatTextBuffer(buf, (int) "%G", e);
		d2_ShowTxt(0x80, cnt * 0x40, buf, d2_CurrentWindowId);
		io_FormatTextBuffer(buf, (int) "%T", v);
		d2_ShowTxt(0x80, cnt * 0x40 + 0x1b, buf, d2_CurrentWindowId);
		if (flag == 1 && cnt < n) {
#if defined(REBREW_GOLD)
			((D2_CONTROL_GOLD*) d2_GuiElementTable)[h].value_04c = 1;
			((D2_CONTROL_GOLD*) d2_GuiElementTable)[h].flags_1c0 = 3;
			((D2_CONTROL_GOLD*) d2_GuiElementTable)[h].associated_object = e;
#else
			((D2_CONTROL_TL*) d2_GuiElementTable)[h].value_05c = 1;
			((D2_CONTROL_TL*) d2_GuiElementTable)[h].flags_1d0 = 3;
			((D2_CONTROL_TL*) d2_GuiElementTable)[h].associated_object = e;
#endif
			arr[cnt] = h;
		}
		cnt++;
	}
	return cnt;
}

#if !defined(REBREW_GOLD)
/* --- d2_ShowBuildingTurnSummary.c --- */
typedef struct {
	unsigned char x0;
	char pad1[0x222];
	unsigned char x223;
	char pad224[0x29];
} DLG_7_Shop;
/* SIZE 0x24d */

/* Preserve the original declaration order for native register allocation. */

void gm_CalcBuildingRoundBalance(unsigned char*, int, int*);
int gm_GetEntityMood(unsigned char*);

void d2_ShowBuildingTurnSummary(unsigned char* a)
{
	int st[21];
	DLG_7_Shop* t;
	int dlg;

	t = &((DLG_7_Shop*) gm_QueryBaseRegistry.lpGebaeudePROT)[a[0]];
	dlg = d2_LoadForm(0x3c, 0, "Runden\\Spielerrunde_Ende_geb");
	d2_CenterDialogWindows(dlg);
	d2_SetForm((int) dlg, 1);
	*(int*) (d2_CurrentWindow + 0x28c) = 0x56;
	gm_GetBuildingTypeCategory(a[0]);
	gm_CalcBuildingRoundBalance(a, gm_LocalPlayerSlot, st);
	if (a[5] != 0) {
		io_AppendText("$A$Z%1s >%s<$2A", a[0] * 14 + 0x48e, a + 5);
	}
	else {
		io_AppendText("$A$Z%1s$2A", a[0] * 14 + 0x48e);
	}
	io_AppendText((char*) (0xa3), gm_GetEntityMood(a));
	if (st[0] != 0) {
		io_AppendText((char*) (0xa4), st[0]);
	}
	if (st[2] != 0) {
		io_AppendText((char*) (0xa5), st[2]);
	}
	if (st[6] != 0) {
		io_AppendText((char*) (0xa6), t->x223 + 0x130, st[6]);
	}
	{
		int sum45;
		sum45 = st[4] + st[5];
		if (sum45 != 0) {
			io_AppendText((char*) (0xa7), sum45);
		}
	}
	if (st[8] != 0) {
		io_AppendText((char*) (0xa8), st[8]);
	}
	if (st[12] != 0) {
		io_AppendText((char*) (0xa9), st[12]);
	}
	if (st[15] != 0) {
		io_AppendText((char*) (0xaa), st[15]);
	}
	if (st[13] != 0) {
		io_AppendText((char*) (0xab), st[13]);
	}
	if (st[14] != 0) {
		io_AppendText((char*) (0xac), st[14]);
	}
	if (st[19] != 0) {
		io_AppendText((char*) (0xad), st[19]);
	}
	if (st[18] != 0) {
		if (t->x0 == 4 || t->x0 == 0x10 || t->x0 == 0x13) {
			io_AppendText((char*) (0xb3), st[18]);
		}
		else {
			io_AppendText((char*) (0xae), st[18]);
		}
	}
	if (st[1] != 0) {
		io_AppendText((char*) (0xaf), st[1]);
	}
	if (st[20] > 0) {
		io_AppendText((char*) (0xb0), st[20]);
	}
	else if (st[20] < 0) {
		io_AppendText((char*) (0xb1), st[20] + st[18]);
	}
	if (main_RunFrameLoop((int) d2_ShowBuildingTurnSummary, 0x677c7) != 0) {
		do {
			if ((*(int*) ((char*) &io_MouseTable.io_ActiveCursorX + 0x20)) != 0) {
				d2_DialogCloseRequested = 1;
			}
		} while (main_RunFrameLoop((int) d2_ShowBuildingTurnSummary, 0x677c7) != 0);
	}
	d2_DestroyForm(dlg);
}

/* --- d2_ShowGebaeudeList.c --- */

typedef struct {
	int out0;
	int out1;
	int out2;
	int ids[32];
	char tail[0x180];
} Rec_5c9850;

int d2_GetFormWindow(int, int);
void d2_CreateWindowScrollbar(int, int, int, int, int, int*, int*, int*);
/* ADDRESS: GOLDTL 0x005c9850 */
void d2_ShowGebaeudeList(void)
{
	Rec_5c9850 rec;
	char* table;
	int obj;
	int n;
	int j;

	table = (char*) &((ENTITY_RECORD*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[gm_LocalPlayerSlot];
	obj = d2_LoadForm(0, 0, "panel\\geb_liste");
	d2_CenterDialogWindows(obj);
	d2_SetForm(obj, 0);
	d2_InitWindowBounds(d2_CurrentWindowId);
	d2_SetForm(obj, 1);
	io_AppendText((char*) (0xb2));
	d2_SetForm(obj, 2);
	n = d2_PopulateOwnerBuildingList((unsigned short*) table, 0x80, rec.ids);
	d2_SetForm(obj, 0);
	d2_CreateWindowScrollbar(
		0x206,
		0x167,
		d2_CurrentWindowId,
		d2_GetFormWindow(obj, 2),
		0x100,
		&rec.out1,
		&rec.out0,
		&rec.out2
	);
	d2_MouseInputTables.d2_DialogButtonAction = -1;
	do {
		if ((*(int*) ((char*) &io_MouseTable.io_ActiveCursorX + 0x20)) != 0) {
			d2_DialogCloseRequested = 1;
		}
		else if (d2_MouseInputTables.d2_DialogButtonAction != -1) {
			for (j = 0; j < n; j++) {
				if (d2_CurrentElementId == rec.ids[j]) {
					d2_ShowBuildingTurnSummary((
						unsigned char*
					) *(int*) (&((D2_CONTROL_TL*) d2_GuiElementTable)[d2_CurrentElementId].associated_object));
				}
			}
		}
	} while (main_RunFrameLoop((int) d2_ShowGebaeudeList, 0x657c7) != 0);
	d2_DestroyForm(obj);
}
#endif

/* --- d2_DrawPersonCardGrid.c --- */
/* Item cell used by the gold-trade grid. */
typedef struct D2_PERSON_CARD_ITEM {
	int* obj;          /* +0x00 */
	int win;           /* +0x04 */
	int win2;          /* +0x08 */
	int pad0c;         /* +0x0c */
	int x;             /* +0x10 */
	int y;             /* +0x14 */
	int cw18;          /* +0x18 */
	int cw1c;          /* +0x1c */
	int cw20;          /* +0x20 */
	int cw24;          /* +0x24 */
	int cw28;          /* +0x28 */
	int pad2c[3];      /* +0x2c */
} D2_PERSON_CARD_ITEM; /* SIZE 0x38 */
float gm_CalcEntityFavor(unsigned int, unsigned int, unsigned int);
int gm_MatchesTargetFilter(unsigned short, unsigned short, unsigned char*, int);
/* ADDRESS: GOLDTL 0x005c99a0 */
/* ADDRESS: GOLDDETL 0x005ab430 */
/* ADDRESS: GOLDDE 0x005bd5e0 */
int d2_DrawPersonCardGrid(int window, int mode, int filter, int itemCount, D2_PERSON_CARD_ITEM* items, int owner)
{
	D2_PERSON_CARD_ITEM* item;
	int counts[3];
	int rows;
	int row;
	int col;
	int idx;
	int n;
	int ybase;
	int x;
	int y;
	int left;
	char buf[256];

	counts[0] = -1;
	counts[1] = -1;
	counts[2] = -1;
	rows = 0;
	ybase = 0;
	switch (itemCount) {
	case 1:
		rows = 1;
		ybase = 0x80;
		counts[0] = 1;
		break;
	case 2:
		rows = 1;
		ybase = 0x80;
		counts[0] = 2;
		break;
	case 3:
		rows = 1;
		ybase = 0x80;
		counts[0] = 3;
		break;
	case 4:
		rows = 2;
		ybase = 0x40;
		counts[0] = 2;
		counts[1] = 2;
		break;
	case 5:
		rows = 2;
		ybase = 0x40;
		counts[0] = 3;
		counts[1] = 2;
		break;
	case 6:
		rows = 2;
		ybase = 0x40;
		counts[0] = 3;
		counts[1] = 3;
		break;
	case 7:
		rows = 3;
		counts[0] = 3;
		counts[1] = 2;
		counts[2] = 2;
		break;
	case 8:
		rows = 3;
		counts[0] = 3;
		counts[1] = 2;
		counts[2] = 3;
		break;
	}
	idx = 0;
	for (row = 0; row < rows; row++) {
		n = counts[row];
		for (col = 0; col < n; col++, idx++) {
			if (idx >= itemCount) {
				break;
			}
			items[idx].y = row * 0x80 + ybase;
			if (n == 3) {
				items[idx].x = col * 0xca;
			}
			else if (n == 2) {
				items[idx].x = col * 0xca + 0x65;
			}
			else {
				items[idx].x = 0xca;
			}
		}
	}
	for (row = 0; row < itemCount; row++) {
		item = &items[row];
		x = item->x + 0x65;
		y = item->y + 0x23;
		left = x - (int) *(short*) (d2_FileObjTable + 0x1ebd8) / 2;
		item->win = d2_AddElementToWindow(left, y, 0x5da, d2_CurrentWindowId);
		if (item->obj != 0) {
			if (*(char*) ((int) item->obj + 2) == 6 || *(char*) ((int) item->obj + 2) == 7 ||
				*(char*) ((int) item->obj + 2) == 5) {
				d2_AddElementToWindow(left - 0x20, y, *(int*) ((int) item->obj + 0x54), d2_CurrentWindowId);
			}
			item->cw18 = d2_AddElementToWindow(
				x - (int) *(short*) (d2_FileObjTable + 0x50 + *(int*) ((int) item->obj + 0x18c) * 0x54) / 2 - 3,
				y + 1,
				*(int*) ((int) item->obj + 0x18c),
				d2_CurrentWindowId
			);
			d2_AddElementToWindow(left + 3, y + 3, item->cw1c, d2_CurrentWindowId);
			if (item->cw20 != 0) {
				d2_AddElementToWindow(
					left + 3,
					(int) *(short*) (d2_FileObjTable + 0x1ebda) - 0x13 + y,
					item->cw20,
					d2_CurrentWindowId
				);
			}
			if (item->cw24 != 0) {
				d2_AddElementToWindow(
					(int) *(short*) (d2_FileObjTable + 0x1ebd8) - 0x10 + (left),
					y + 3,
					item->cw24,
					d2_CurrentWindowId
				);
			}
			d2_AddElementToWindow(
				(int) *(short*) (d2_FileObjTable + 0x1ebd8) - 0x10 + (left),
				(int) *(short*) (d2_FileObjTable + 0x1ebda) - 0x13 + y,
				item->cw28,
				d2_CurrentWindowId
			);
			if (mode == 7) {
				io_FormatTextBuffer(
					buf,
					((int) "%s %1N7"),
					(*(char*) ((int) item->obj + 9) ? 0x11e : 0x114) +
						(unsigned int) *(unsigned char*) ((int) item->obj + 0xd),
					*(unsigned short*) item->obj
				);
				d2_ShowCenteredText((int) buf, x, item->y, 0xca, 0x56);
				io_FormatTextBuffer(
					buf,
					(int) &str_fmt_s,
					(*(char*) ((int) item->obj + 9) ? 0x27b : 0x253) +
						(unsigned int) *(unsigned char*) ((int) item->obj + 0x169)
				);
				d2_ShowCenteredText((int) buf, x, item->y + 0xf, 0xca, 0x56);
			}
			else {
				io_FormatTextBuffer(
					buf,
					((int) "%s %1N7"),
					(*(char*) ((int) item->obj + 9) ? 0x11e : 0x114) +
						(unsigned int) *(unsigned char*) ((int) item->obj + 0xd),
					*(unsigned short*) item->obj
				);
				d2_ShowCenteredText((int) buf, x, item->y, 0xca, 0x56);
				io_FormatTextBuffer(buf, (int) "%1N5", *(unsigned short*) item->obj);
				d2_ShowCenteredText((int) buf, x, item->y + 0xf, 0xca, 0x56);
			}
			if (item->obj != (int*) owner && *(char*) ((int) item->obj + 2) != 6) {
				item->win2 = d2_AddWindowValueGauge(
					x - 0x23,
					(int) *(short*) (d2_FileObjTable + 0x1ebda) + 5 + y,
					0x40,
					0,
					100,
					0x75,
					0x442,
					d2_CurrentWindowId
				);
				if (*(char*) ((int) item->obj + 2) == 7) {
					d2_SetElementValue(item->win2, 0, 100, 0, 1);
				}
				else {
					d2_SetElementValue(
						item->win2,
						0,
						100,
						(int) gm_CalcEntityFavor(*(unsigned short*) owner, *(unsigned short*) item->obj, 1)
					);
				}
				d2_SetElementEnabled(item->win2, 1);
#ifdef REBREW_GOLD
				((D2_CONTROL_GOLD*) d2_GuiElementTable)[item->win2].value_04c = 1;
#else
				((D2_CONTROL_TL*) (*(int*) &d2_GuiElementTable))[item->win2].value_05c = 1;
#endif
			}
			if (owner != 0 && *(char*) (owner + 2) == 6 && *(int*) ((int) item->obj + 0x210) == *(int*) (owner + 4)) {
				d2_AddElementToWindow(
					(int) *(short*) (d2_FileObjTable + 0x1ebd8) + (left),
					y,
					0x6d3,
					d2_CurrentWindowId
				);
			}
			if (filter == 0 || gm_MatchesTargetFilter(
								   *&gm_LocalPlayerSlot,
								   *(unsigned short*) item->obj,
								   (unsigned char*) filter,
								   0
							   ) != 0) {
#ifdef REBREW_GOLD
				((D2_CONTROL_GOLD*) d2_GuiElementTable)[item->win].value_04c = 1;
				((D2_CONTROL_GOLD*) d2_GuiElementTable)[item->win].flags_1c0 = 3;
				((D2_CONTROL_GOLD*) d2_GuiElementTable)[item->win].associated_object = (void*) item->obj;
#else
				((D2_CONTROL_TL*) (*(int*) &d2_GuiElementTable))[item->win].value_05c = 1;
				((D2_CONTROL_TL*) (*(int*) &d2_GuiElementTable))[item->win].flags_1d0 = 3;
				*(int*) &((D2_CONTROL_TL*) (*(int*) &d2_GuiElementTable))[item->win].associated_object =
					(int) item->obj;
#endif
			}
		}
	}
	return 0;
}

/* --- d2_DrawOfficeCandidateGrid.c --- */
#if defined(REBREW_GOLD)
/* Item cell used by the candidate grid. */
typedef struct D2_OFFICE_CARD_ITEM {
	int* obj;          /* +0x00 */
	int win;           /* +0x04 */
	int win2;          /* +0x08 */
	int text;          /* +0x0c */
	int x;             /* +0x10 */
	int y;             /* +0x14 */
	int cw18;          /* +0x18 */
	int cw1c;          /* +0x1c */
	int cw20;          /* +0x20 */
	int cw24;          /* +0x24 */
	int cw28;          /* +0x28 */
	int pad2c[3];      /* +0x2c */
} D2_OFFICE_CARD_ITEM; /* SIZE 0x38 */
float gm_CalcEntityFavor(unsigned int, unsigned int, unsigned int);
int gm_MatchesTargetFilter(unsigned short, unsigned short, unsigned char*, int);
/* ADDRESS: GOLD 0x005bdcb0 */
int d2_DrawOfficeCandidateGrid(
	int unused_window_id,
	int layout_mode,
	int target_filter_address,
	int candidate_count,
	void* itemsArg,
	unsigned short* reference_entity
)
{
	D2_OFFICE_CARD_ITEM* items = (D2_OFFICE_CARD_ITEM*) itemsArg;
	D2_OFFICE_CARD_ITEM* item;
	int valid_layout;
	int row;
	int x;
	int y;
	int left;
	int title;
	char buf[256];

	if (layout_mode != 1 && layout_mode != 2 && layout_mode != 3) {
		if (layout_mode != 4 && layout_mode != 5 && layout_mode != 6) {
			if (layout_mode == 8) {
				items[0].x = 0x12f;
				items[1].x = 0x65;
				items[2].x = 0xca;
				items[3].x = 0x12f;
				items[4].x = 0x65;
				items[0].y = 0;
				items[1].y = 0;
				items[2].y = 0x80;
				items[4].y = 0x100;
				items[3].y = 0x100;
				valid_layout = 1;
			}
			else {
				valid_layout = 0;
			}
		}
		else {
			items[0].x = 0xca;
			items[1].x = 0x65;
			items[2].x = 0x12f;
			items[3].x = 0;
			items[4].x = 0xca;
			items[5].x = 0x194;
			items[0].y = 0;
			items[1].y = 0x80;
			items[2].y = 0x80;
			items[4].y = 0x100;
			items[5].y = 0x100;
			items[3].y = 0x100;
			valid_layout = 1;
		}
	}
	else {
		items[0].x = 0xca;
		items[1].x = 0xca;
		items[2].x = 0x65;
		items[3].x = 0x12f;
		items[0].y = 0;
		items[1].y = 0x80;
		items[2].y = 0x100;
		items[3].y = 0x100;
		valid_layout = 1;
	}
	for (row = 0; row < candidate_count; row++) {
		if (!valid_layout) {
			break;
		}
		item = &items[row];
		x = item->x + 0x65;
		y = item->y + 0x23;
		left = x - (int) *(short*) (d2_FileObjTable + 0x1ebd8) / 2;
		item->win = d2_AddElementToWindow(left, y, 0x5da, d2_CurrentWindowId);
		item->win2 = -1;
		if (item->obj != 0) {
			if (*(char*) ((int) item->obj + 2) == 6 || *(char*) ((int) item->obj + 2) == 7 ||
				*(char*) ((int) item->obj + 2) == 5) {
				d2_AddElementToWindow(left - 0x20, y, *(int*) ((int) item->obj + 0x54), d2_CurrentWindowId);
			}
			item->cw18 = d2_AddElementToWindow(
				x - (int) *(short*) (d2_FileObjTable + 0x50 + *(int*) ((int) item->obj + 0x18c) * 0x54) / 2 - 3,
				y + 1,
				*(int*) ((int) item->obj + 0x18c),
				d2_CurrentWindowId
			);
			d2_AddElementToWindow(left + 3, y + 3, item->cw1c, d2_CurrentWindowId);
			if (item->cw20 != 0) {
				d2_AddElementToWindow(
					left + 3,
#if defined(REBREW_GOLD)
					(short) (*(short*) (d2_FileObjTable + 0x1ebda) + y) - 0x13,
#else
					(int) *(short*) (d2_FileObjTable + 0x1ebda) - 0x13 + y,
#endif
					item->cw20,
					d2_CurrentWindowId
				);
			}
			if (item->cw24 != 0) {
				d2_AddElementToWindow(
#if defined(REBREW_GOLD)
					(short) (*(short*) (d2_FileObjTable + 0x1ebd8) + left) - 0x10,
#else
					(int) *(short*) (d2_FileObjTable + 0x1ebd8) - 0x10 + (left),
#endif
					y + 3,
					item->cw24,
					d2_CurrentWindowId
				);
			}
			d2_AddElementToWindow(
#if defined(REBREW_GOLD)
				(short) (*(short*) (d2_FileObjTable + 0x1ebd8) + left) - 0x10,
				(short) (*(short*) (d2_FileObjTable + 0x1ebda) + y) - 0x13,
#else
				(int) *(short*) (d2_FileObjTable + 0x1ebd8) - 0x10 + (left),
				(int) *(short*) (d2_FileObjTable + 0x1ebda) - 0x13 + y,
#endif
				item->cw28,
				d2_CurrentWindowId
			);
			if (layout_mode != 8) {
				io_FormatTextBuffer(
					buf,
					(int) "%s %1N7",
					(*(char*) ((int) item->obj + 9) ? 0x11e : 0x114) +
						(unsigned int) *(unsigned char*) ((int) item->obj + 0xd),
					*(unsigned short*) item->obj
				);
				d2_ShowCenteredText((int) buf, x, item->y, 0xca, 0x56);
				io_FormatTextBuffer(buf, (int) "%1N5", *(unsigned short*) item->obj);
				d2_ShowCenteredText((int) buf, x, item->y + 0xf, 0xca, 0x56);
			}
			else {
				if (*(int*) ((int) item->obj + 0x1cc) & 0x1000) {
					title = 0x26;
				}
				else if (*(int*) ((int) item->obj + 0x1cc) & 0x2000) {
					title = 0x27;
				}
				else if (*(int*) ((int) item->obj + 0x1cc) & 0x800) {
					title = 0x25;
				}
				else if (*(int*) ((int) item->obj + 0x1cc) & 0x400) {
					title = 0x24;
				}
				else {
					title = (*(int*) ((int) item->obj + 0x1cc) & 0x200) ? 0x23 : 0;
				}
				io_FormatTextBuffer(buf, (int) "%1N7", *(unsigned short*) item->obj);
				d2_ShowCenteredText((int) buf, x, item->y, 0xca, 0x56);
				io_FormatTextBuffer(buf, (int) str_fmt_s, (*(char*) ((int) item->obj + 9) ? 0x27b : 0x253) + title);
				d2_ShowCenteredText((int) buf, x, item->y + 0xf, 0xca, 0x56);
			}
			if (item->obj != (int*) reference_entity && *(char*) ((int) item->obj + 2) != 6) {
				item->win2 = d2_AddWindowValueGauge(
					x - 0x23,
					(int) *(short*) (d2_FileObjTable + 0x1ebda) + 5 + y,
					0x40,
					0,
					100,
					0x75,
					0x442,
					d2_CurrentWindowId
				);
				if (*(char*) ((int) item->obj + 2) == 7) {
					d2_SetElementValue(item->win2, 0, 100, 0, 1);
				}
				else {
					d2_SetElementValue(
						item->win2,
						0,
						100,
						(int) gm_CalcEntityFavor(*reference_entity, *(unsigned short*) item->obj, 1)
					);
				}
				d2_SetElementEnabled(item->win2, 1);
#if defined(REBREW_GOLD)
				((D2_CONTROL_GOLD*) d2_GuiElementTable)[item->win2].value_04c = 1;
#else
				((D2_CONTROL_TL*) (*(int*) &d2_GuiElementTable))[item->win2].value_05c = 1;
#endif
			}
			if (reference_entity != 0 && *(char*) &reference_entity[1] == 6 &&
				*(int*) ((int) item->obj + 0x210) == *(int*) &reference_entity[2]) {
				d2_AddElementToWindow(
					(int) *(short*) (d2_FileObjTable + 0x1ebd8) + (left),
					y,
					0x6d3,
					d2_CurrentWindowId
				);
			}
			if (target_filter_address == 0 || gm_MatchesTargetFilter(
												  gm_LocalPlayerSlot,
												  *(unsigned short*) item->obj,
												  (unsigned char*) target_filter_address,
												  0
											  ) != 0) {
#if defined(REBREW_GOLD)
				((D2_CONTROL_GOLD*) d2_GuiElementTable)[item->win].value_04c = 1;
				((D2_CONTROL_GOLD*) d2_GuiElementTable)[item->win].flags_1c0 = 3;
				((D2_CONTROL_GOLD*) d2_GuiElementTable)[item->win].associated_object = (void*) item->obj;
#else
				((D2_CONTROL_TL*) (*(int*) &d2_GuiElementTable))[item->win].value_05c = 1;
				((D2_CONTROL_TL*) (*(int*) &d2_GuiElementTable))[item->win].flags_1d0 = 3;
				*(int*) &((D2_CONTROL_TL*) (*(int*) &d2_GuiElementTable))[item->win].associated_object =
					(int) item->obj;
#endif
			}
		}
		else {
			d2_AddElementToWindow(
				x - (int) *(short*) (d2_FileObjTable + 0x1a2ac) / 2 - 3,
				y + 1,
				0x4fb,
				d2_CurrentWindowId
			);
			io_FormatTextBuffer(buf, (int) str_fmt_s, item->text + 0x253);
			d2_ShowCenteredText((int) buf, x, item->y, 0xca, 0x56);
#if defined(REBREW_GOLD)
			((D2_CONTROL_GOLD*) d2_GuiElementTable)[item->win].value_04c = 1;
			((D2_CONTROL_GOLD*) d2_GuiElementTable)[item->win].associated_object = 0;
#else
			((D2_CONTROL_TL*) (*(int*) &d2_GuiElementTable))[item->win].value_05c = 1;
			*(int*) &((D2_CONTROL_TL*) (*(int*) &d2_GuiElementTable))[item->win].associated_object = 0;
#endif
			d2_SetElementEnabled(item->win, 0);
		}
	}
	return 0;
}
#else
/* Item cell used by the candidate grid. */
typedef struct D2_OFFICE_CARD_ITEM {
	int* obj;          /* +0x00 */
	int win;           /* +0x04 */
	int win2;          /* +0x08 */
	int text;          /* +0x0c */
	int x;             /* +0x10 */
	int y;             /* +0x14 */
	int cw18;          /* +0x18 */
	int cw1c;          /* +0x1c */
	int cw20;          /* +0x20 */
	int cw24;          /* +0x24 */
	int cw28;          /* +0x28 */
	int pad2c[3];      /* +0x2c */
} D2_OFFICE_CARD_ITEM; /* SIZE 0x38 */
float gm_CalcEntityFavor(unsigned int, unsigned int, unsigned int);
int gm_MatchesTargetFilter(unsigned short, unsigned short, unsigned char*, int);

/* ADDRESS: GOLDTL 0x005c9f10 */
/* ADDRESS: GOLDDETL 0x005ab9a0 */
/* ADDRESS: GOLDDE 0x005bdb60 */
int d2_DrawOfficeCandidateGrid(
	int unused_window_id,
	int layout_mode,
	int target_filter_address,
	int candidate_count,
	void* itemsArg,
	unsigned short* reference_entity
)
{
	D2_OFFICE_CARD_ITEM* items = (D2_OFFICE_CARD_ITEM*) itemsArg;
	D2_OFFICE_CARD_ITEM* item;
	int valid_layout;
	int row;
	int x;
	int y;
	int left;
	int title;
	char buf[256];

	if (layout_mode != 1 && layout_mode != 2 && layout_mode != 3) {
		if (layout_mode != 4 && layout_mode != 5 && layout_mode != 6) {
			if (layout_mode == 8) {
				items[0].x = 0x12f;
				items[1].x = 0x65;
				items[2].x = 0xca;
				items[3].x = 0x12f;
				items[4].x = 0x65;
				items[0].y = 0;
				items[1].y = 0;
				items[2].y = 0x80;
				items[4].y = 0x100;
				items[3].y = 0x100;
				valid_layout = 1;
			}
			else {
				valid_layout = 0;
			}
		}
		else {
			items[0].x = 0xca;
			items[1].x = 0x65;
			items[2].x = 0x12f;
			items[3].x = 0;
			items[4].x = 0xca;
			items[5].x = 0x194;
			items[0].y = 0;
			items[1].y = 0x80;
			items[2].y = 0x80;
			items[4].y = 0x100;
			items[5].y = 0x100;
			items[3].y = 0x100;
			valid_layout = 1;
		}
	}
	else {
		items[0].x = 0xca;
		items[1].x = 0xca;
		items[2].x = 0x65;
		items[3].x = 0x12f;
		items[0].y = 0;
		items[1].y = 0x80;
		items[2].y = 0x100;
		items[3].y = 0x100;
		valid_layout = 1;
	}
	for (row = 0; row < candidate_count; row++) {
		if (!valid_layout) {
			break;
		}
		item = &items[row];
		x = item->x + 0x65;
		y = item->y + 0x23;
		left = x - (int) *(short*) (d2_FileObjTable + 0x1ebd8) / 2;
		item->win = d2_AddElementToWindow(left, y, 0x5da, d2_CurrentWindowId);
		item->win2 = -1;
		if (item->obj != 0) {
			if (*(char*) ((int) item->obj + 2) == 6 || *(char*) ((int) item->obj + 2) == 7 ||
				*(char*) ((int) item->obj + 2) == 5) {
				d2_AddElementToWindow(left - 0x20, y, *(int*) ((int) item->obj + 0x54), d2_CurrentWindowId);
			}
			item->cw18 = d2_AddElementToWindow(
				x - (int) *(short*) (d2_FileObjTable + 0x50 + *(int*) ((int) item->obj + 0x18c) * 0x54) / 2 - 3,
				y + 1,
				*(int*) ((int) item->obj + 0x18c),
				d2_CurrentWindowId
			);
			d2_AddElementToWindow(left + 3, y + 3, item->cw1c, d2_CurrentWindowId);
			if (item->cw20 != 0) {
				d2_AddElementToWindow(
					left + 3,
					(int) *(short*) (d2_FileObjTable + 0x1ebda) - 0x13 + y,
					item->cw20,
					d2_CurrentWindowId
				);
			}
			if (item->cw24 != 0) {
				d2_AddElementToWindow(
					(int) *(short*) (d2_FileObjTable + 0x1ebd8) - 0x10 + (left),
					y + 3,
					item->cw24,
					d2_CurrentWindowId
				);
			}
			d2_AddElementToWindow(
				(int) *(short*) (d2_FileObjTable + 0x1ebd8) - 0x10 + (left),
				(int) *(short*) (d2_FileObjTable + 0x1ebda) - 0x13 + y,
				item->cw28,
				d2_CurrentWindowId
			);
			if (layout_mode != 8) {
				io_FormatTextBuffer(
					buf,
					(int) "%s %1N7",
					(*(char*) ((int) item->obj + 9) ? 0x11e : 0x114) +
						(unsigned int) *(unsigned char*) ((int) item->obj + 0xd),
					*(unsigned short*) item->obj
				);
				d2_ShowCenteredText((int) buf, x, item->y, 0xca, 0x56);
				io_FormatTextBuffer(buf, (int) "%1N5", *(unsigned short*) item->obj);
				d2_ShowCenteredText((int) buf, x, item->y + 0xf, 0xca, 0x56);
			}
			else {
				if (*(int*) ((int) item->obj + 0x1cc) & 0x1000) {
					title = 0x26;
				}
				else if (*(int*) ((int) item->obj + 0x1cc) & 0x2000) {
					title = 0x27;
				}
				else if (*(int*) ((int) item->obj + 0x1cc) & 0x800) {
					title = 0x25;
				}
				else if (*(int*) ((int) item->obj + 0x1cc) & 0x400) {
					title = 0x24;
				}
				else {
					title = (*(int*) ((int) item->obj + 0x1cc) & 0x200) ? 0x23 : 0;
				}
				io_FormatTextBuffer(buf, (int) "%1N7", *(unsigned short*) item->obj);
				d2_ShowCenteredText((int) buf, x, item->y, 0xca, 0x56);
				io_FormatTextBuffer(buf, (int) str_fmt_s, (*(char*) ((int) item->obj + 9) ? 0x27b : 0x253) + title);
				d2_ShowCenteredText((int) buf, x, item->y + 0xf, 0xca, 0x56);
			}
			if (item->obj != (int*) reference_entity && *(char*) ((int) item->obj + 2) != 6) {
				item->win2 = d2_AddWindowValueGauge(
					x - 0x23,
					(int) *(short*) (d2_FileObjTable + 0x1ebda) + 5 + y,
					0x40,
					0,
					100,
					0x75,
					0x442,
					d2_CurrentWindowId
				);
				if (*(char*) ((int) item->obj + 2) == 7) {
					d2_SetElementValue(item->win2, 0, 100, 0, 1);
				}
				else {
					d2_SetElementValue(
						item->win2,
						0,
						100,
						(int) gm_CalcEntityFavor(*reference_entity, *(unsigned short*) item->obj, 1)
					);
				}
				d2_SetElementEnabled(item->win2, 1);
#if defined(REBREW_GOLD)
				((D2_CONTROL_GOLD*) d2_GuiElementTable)[item->win2].value_04c = 1;
#else
				((D2_CONTROL_TL*) (*(int*) &d2_GuiElementTable))[item->win2].value_05c = 1;
#endif
			}
			if (reference_entity != 0 && *(char*) &reference_entity[1] == 6 &&
				*(int*) ((int) item->obj + 0x210) == *(int*) &reference_entity[2]) {
				d2_AddElementToWindow(
					(int) *(short*) (d2_FileObjTable + 0x1ebd8) + (left),
					y,
					0x6d3,
					d2_CurrentWindowId
				);
			}
			if (target_filter_address == 0 || gm_MatchesTargetFilter(
												  gm_LocalPlayerSlot,
												  *(unsigned short*) item->obj,
												  (unsigned char*) target_filter_address,
												  0
											  ) != 0) {
#if defined(REBREW_GOLD)
				((D2_CONTROL_GOLD*) d2_GuiElementTable)[item->win].value_04c = 1;
				((D2_CONTROL_GOLD*) d2_GuiElementTable)[item->win].flags_1c0 = 3;
				((D2_CONTROL_GOLD*) d2_GuiElementTable)[item->win].associated_object = (void*) item->obj;
#else
				((D2_CONTROL_TL*) (*(int*) &d2_GuiElementTable))[item->win].value_05c = 1;
				((D2_CONTROL_TL*) (*(int*) &d2_GuiElementTable))[item->win].flags_1d0 = 3;
				*(int*) &((D2_CONTROL_TL*) (*(int*) &d2_GuiElementTable))[item->win].associated_object =
					(int) item->obj;
#endif
			}
		}
		else {
			d2_AddElementToWindow(
				x - (int) *(short*) (d2_FileObjTable + 0x1a2ac) / 2 - 3,
				y + 1,
				0x4fb,
				d2_CurrentWindowId
			);
			io_FormatTextBuffer(buf, (int) str_fmt_s, item->text + 0x253);
			d2_ShowCenteredText((int) buf, x, item->y, 0xca, 0x56);
#if defined(REBREW_GOLD)
			((D2_CONTROL_GOLD*) d2_GuiElementTable)[item->win].value_04c = 1;
			((D2_CONTROL_GOLD*) d2_GuiElementTable)[item->win].associated_object = 0;
#else
			((D2_CONTROL_TL*) (*(int*) &d2_GuiElementTable))[item->win].value_05c = 1;
			*(int*) &((D2_CONTROL_TL*) (*(int*) &d2_GuiElementTable))[item->win].associated_object = 0;
#endif
			d2_SetElementEnabled(item->win, 0);
		}
	}
	return 0;
}
#endif

/* --- d2_BuildPersonStatusDesc.c --- */
typedef struct {
	char* e;
	char pad4[0x18];
	int x1c;
	int x20;
	int x24;
	int x28;
} DLG_11_Sel;
/* SIZE 0x2c */

HE_ACTION_RECORD* he_StartHandlungSearch(int, ...);
HE_ACTION_RECORD* he_fn_Handlung(void);
int CountMatchingStraftatEntries(int, unsigned short);
float gm_GetEntityHealth(char*);

/* ADDRESS: GOLDDETL 0x005abff0 */
/* ADDRESS: GOLDDE 0x005be1d0 */
int d2_BuildPersonStatusDesc(DLG_11_Sel* s)
{
	char* e;
	HE_ACTION_RECORD* p;
	float v;

	e = s->e;
	if (e == 0) {
		return 0;
	}
	s->x1c = e[0xc] != 0 ? 0x6c9 : 0x6ca;
	s->x20 = 0;
	if (((char*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[(*(unsigned short*) &gm_LocalPlayerSlot) * 540 + 9] !=
			e[9] &&
		(*(int*) (e + 0x1c8) & 0x800000)) {
		for (p = (void*) he_StartHandlungSearch(1, 0, 0x6f); p != 0; p = (void*) he_fn_Handlung()) {
			if (p->f_ac.s32 == *(int*) (((char*) spiel_ActorSlots.gm_EntitySlotTable) +
										(*(unsigned short*) &gm_LocalPlayerSlot) * 540 + 4) &&
				*(int*) (s->e + 4) == p->f_b0) {
				s->x20 = 0x6cc;
				break;
			}
		}
	}
	s->x24 = 0;
	if (CountMatchingStraftatEntries(*(int*) (s->e + 4), (*(unsigned short*) &gm_LocalPlayerSlot)) > 0) {
		s->x24 = 0x6cd;
	}
	else {
		for (p = (void*) he_StartHandlungSearch(1, 0, 0x18); p != 0; p = (void*) he_fn_Handlung()) {
			if (p->house == (*(unsigned short*) &gm_LocalPlayerSlot) && *(int*) (s->e + 4) == p->f_c4.s32) {
				s->x24 = 0x6ce;
				break;
			}
		}
	}
	s->x28 = 0;
	for (p = (void*) he_StartHandlungSearch(1, 0, 0x45); p != 0; p = (void*) he_fn_Handlung()) {
		if (p->f_ac.s32 == *(int*) (((char*) spiel_ActorSlots.gm_EntitySlotTable) +
									(*(unsigned short*) &gm_LocalPlayerSlot) * 540 + 4) &&
			*(int*) (s->e + 4) == p->f_b0) {
			s->x28 = 0x6cb;
			break;
		}
	}
	if (s->x28 == 0) {
		v = gm_GetEntityHealth(s->e);
		if (v < 100.0f) {
			s->x28 = 0x6d2;
			return 1;
		}
		if (v < 350.0f) {
			s->x28 = 0x6d1;
			return 1;
		}
		if (v < 650.0f) {
			s->x28 = 0x6d0;
			return 1;
		}
		s->x28 = 0x6cf;
	}
	return 1;
}

/* --- d2_DrawPersonCard.c --- */
int d2_AddElementToWindow(D2_COORD x, D2_COORD y, int id, int ctx);
int d2_AddWindowValueGauge(int x, int y, int w, int a, int b, int c, int d, int ctx);
/* ADDRESS: GOLDTL 0x005ca740 */
/* ADDRESS: GOLD 0x005be500 */
/* ADDRESS: GOLDDE 0x005be3b0 */
/* ADDRESS: GOLDDETL 0x005ac1d0 */
int d2_DrawPersonCard(int x, int y, int unusedFlags, int textFlags, int* cardRow, int showStatus)
{
	int card_top_y;
	int card_center_x;
	int portrait_resource_id;
	int favor_gauge_id;
	int second_line_text_flags;
	unsigned char kind;
	char buf[0x100];

	(void) unusedFlags;
	card_center_x = ((D2_BILD_GROESSE*) d2_FileObjTable)[0x5da].breite / 2 + x;
	card_top_y = y + 0x1c;
	cardRow[1] = d2_AddElementToWindow(x, card_top_y, 0x5da, d2_CurrentWindowId);
	cardRow[2] = -1;
	if (cardRow[0] != 0) {
		portrait_resource_id = *(int*) (cardRow[0] + 0x18c);
		cardRow[6] = d2_AddElementToWindow(
			card_center_x - ((D2_BILD_GROESSE*) d2_FileObjTable)[portrait_resource_id].breite / 2 - 3,
			y + 0x1d,
			portrait_resource_id,
			d2_CurrentWindowId
		);
		d2_AddElementToWindow(x + 3, y + 0x1f, cardRow[7], d2_CurrentWindowId);
		if (cardRow[8]) {
			d2_AddElementToWindow(
				x + 3,
				((D2_BILD_GROESSE*) d2_FileObjTable)[0x5da].hoehe + 9 + y,
				cardRow[8],
				d2_CurrentWindowId
			);
		}
		if (cardRow[9]) {
			d2_AddElementToWindow(
				((D2_BILD_GROESSE*) d2_FileObjTable)[0x5da].breite - 0x10 + x,
				y + 0x1f,
				cardRow[9],
				d2_CurrentWindowId
			);
		}
		d2_AddElementToWindow(
			((D2_BILD_GROESSE*) d2_FileObjTable)[0x5da].breite - 0x10 + x,
			((D2_BILD_GROESSE*) d2_FileObjTable)[0x5da].hoehe + 9 + y,
			cardRow[10],
			d2_CurrentWindowId
		);
		if (*(unsigned char*) (cardRow[0] + 0xd) != 0 && showStatus != 0) {
			io_FormatTextBuffer(
				buf,
				(int) "%s %1N7",
				((*(unsigned char*) (cardRow[0] + 9) != 0) ? 0x11e : 0x114) + *(unsigned char*) (cardRow[0] + 0xd),
				*(unsigned short*) cardRow[0]
			);
		}
		else {
			io_FormatTextBuffer(buf, (int) "%1N7", *(unsigned short*) cardRow[0]);
		}
		second_line_text_flags = textFlags;
		d2_ShowCenteredText((int) buf, card_center_x, cardRow[5], 0xca, textFlags);
		io_FormatTextBuffer(buf, (int) "%1N5", *(unsigned short*) cardRow[0]);
		d2_ShowCenteredText((int) buf, card_center_x, cardRow[5] + 0xe, 0xca, second_line_text_flags);
		if (*(unsigned char*) (cardRow[0] + 2) != 6) {
			favor_gauge_id = d2_AddWindowValueGauge(
				card_center_x - 0x23,
				((D2_BILD_GROESSE*) d2_FileObjTable)[0x5da].hoehe + 0x1e + y,
				0x40,
				0,
				100,
				0x75,
				0x442,
				d2_CurrentWindowId
			);
			cardRow[2] = favor_gauge_id;
			if (*(unsigned char*) (cardRow[0] + 2) == 7) {
				d2_SetElementValue(favor_gauge_id, 0, 100, 0, 1);
			}
			else {
				d2_SetElementValue(
					cardRow[2],
					0,
					100,
					(int) gm_CalcEntityFavor(*&gm_LocalPlayerSlot, *(unsigned short*) cardRow[0], 1)
				);
			}
			d2_SetElementEnabled(cardRow[2], 0);
		}
		if (cardRow[0xc]) {
			*(int*) ((int) ((char*) &((D2_GUI_CONTROL*) d2_GuiElementTable)[cardRow[1]].value_05c)) = 1;
			*(int*) ((int) ((char*) &((D2_GUI_CONTROL*) d2_GuiElementTable)[cardRow[1]].flags_1d0)) = 3;
			*(int*) ((int) ((char*) &((D2_GUI_CONTROL*) d2_GuiElementTable)[cardRow[1]].associated_object)) =
				cardRow[0];
		}
		kind = *(unsigned char*) (cardRow[0] + 2);
		if (kind != 5 && kind != 6 && kind != 7) {
			return 0;
		}
		d2_AddElementToWindow(x - 0x20, card_top_y, *(int*) (cardRow[0] + 0x54), d2_CurrentWindowId);
	}
	else {
		d2_AddElementToWindow(
			card_center_x - ((D2_BILD_GROESSE*) d2_FileObjTable)[0x4fb].breite / 2 - 3,
			y + 0x1d,
			0x4fb,
			d2_CurrentWindowId
		);
	}
	return 0;
}

/* --- d2_DrawPersonTile.c --- */
typedef struct {
	char pad0[0x50];
	short w;
	short h;
} D2_TILE_SPRITE_DEF;
/* SIZE 0x54 */

/* SIZE 0x21c */

/* SIZE 0x2f4 */
typedef struct {
	char pad0[0x5c];
	int f5c;
	char pad60[0x1d0 - 0x60];
	int f1d0;
	char pad1d4[0x2f0 - 0x1d4];
	char* owner;
} D2_TILE_CONTROL;

typedef struct {
	char* e;
	int tile;
	int bar;
	char padc[0xc];
	int icon;
	int f1c;
	int f20;
	int f24;
	int f28;
	char pad2c[4];
	int f30;
} D2_PERSON_TILE_SEL;

#if defined(REBREW_GOLD)
int d2_AddElementToWindow(short x, short y, int a3, int win);
#else
int d2_AddElementToWindow(int x, int y, int a3, int win);
#endif
int d2_AddWindowValueGauge(int x, int y, int barLength, int value, int maxValue, int resourceId, int flags, int win);
void d2_SetElementEnabled(int i, int flag);
float gm_CalcEntityFavor(unsigned int entityId, unsigned int targetId, unsigned int flags);

/* ADDRESS: GOLDTL 0x005caaa0 */
/* ADDRESS: GOLDDETL 0x005ac530 */
/* ADDRESS: GOLDDE 0x005be720 */
int d2_DrawPersonTile(int x, int y, int win, void* tile_selection)
{
	D2_PERSON_TILE_SEL* selection = tile_selection;
	int cx;
	int b;

	cx = x + ((D2_TILE_SPRITE_DEF*) d2_FileObjTable)[1498].w / 2;
	selection->tile = d2_AddElementToWindow(x, y, 0x5da, d2_CurrentWindowId);
	selection->bar = -1;
	if (selection->e != 0) {
		selection->icon = d2_AddElementToWindow(
			cx - ((D2_TILE_SPRITE_DEF*) d2_FileObjTable)[*(int*) (selection->e + 0x18c)].w / 2 - 3,
			y + 1,
			*(int*) (selection->e + 0x18c),
			d2_CurrentWindowId
		);
		d2_AddElementToWindow(x + 3, y + 3, selection->f1c, d2_CurrentWindowId);
		if (selection->f20 != 0) {
			d2_AddElementToWindow(
				x + 3,
				((D2_TILE_SPRITE_DEF*) d2_FileObjTable)[1498].h + y - 0x13,
				selection->f20,
				d2_CurrentWindowId
			);
		}
		if (selection->f24 != 0) {
			d2_AddElementToWindow(
				((D2_TILE_SPRITE_DEF*) d2_FileObjTable)[1498].w + x - 0x10,
				y + 3,
				selection->f24,
				d2_CurrentWindowId
			);
		}
		d2_AddElementToWindow(
			((D2_TILE_SPRITE_DEF*) d2_FileObjTable)[1498].w + x - 0x10,
			((D2_TILE_SPRITE_DEF*) d2_FileObjTable)[1498].h + y - 0x13,
			selection->f28,
			d2_CurrentWindowId
		);
		if (selection->e[2] != 6) {
			b = d2_AddWindowValueGauge(
				cx - 0x23,
				((D2_TILE_SPRITE_DEF*) d2_FileObjTable)[1498].h + y + 2,
				0x40,
				0,
				0x64,
				0x75,
				0x442,
				d2_CurrentWindowId
			);
			selection->bar = b;
			if (selection->e[2] == 7) {
				d2_SetElementValue(b, 0, 0x64, 0, 1);
			}
			else {
				d2_SetElementValue(
					selection->bar,
					0,
					0x64,
					(int) gm_CalcEntityFavor(gm_LocalPlayerSlot, *(unsigned short*) selection->e, 1)
				);
			}
			d2_SetElementEnabled(selection->bar, 0);
		}
		if (*(int*) (selection->e + 0x210) ==
			((ENTITY_RECORD*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[gm_LocalPlayerSlot].entity_id) {
			d2_AddElementToWindow(((D2_TILE_SPRITE_DEF*) d2_FileObjTable)[1498].w + x, y, 0x6d3, d2_CurrentWindowId);
		}
		if (selection->f30 != 0) {
#if defined(REBREW_GOLD)
			((D2_CONTROL_GOLD*) d2_GuiElementTable)[selection->tile].value_04c = 1;
			((D2_CONTROL_GOLD*) d2_GuiElementTable)[selection->tile].flags_1c0 = 3;
			((D2_CONTROL_GOLD*) d2_GuiElementTable)[selection->tile].associated_object = selection->e;
#else
			((D2_CONTROL_TL*) d2_GuiElementTable)[selection->tile].value_05c = 1;
			((D2_CONTROL_TL*) d2_GuiElementTable)[selection->tile].flags_1d0 = 3;
			((D2_CONTROL_TL*) d2_GuiElementTable)[selection->tile].associated_object = selection->e;
#endif
		}
		if (selection->e[2] == 5 || selection->e[2] == 6 || selection->e[2] == 7) {
			d2_AddElementToWindow(x - 0x20, y, *(int*) (selection->e + 0x54), d2_CurrentWindowId);
		}
	}
	else {
		d2_AddElementToWindow(
			cx - ((D2_TILE_SPRITE_DEF*) d2_FileObjTable)[1275].w / 2 - 3,
			y + 1,
			0x4fb,
			d2_CurrentWindowId
		);
	}
	return 0;
}

/* --- d2_OpenEntityPicker.c --- */

/* SIZE 0x50 */
typedef struct {
	int size;
	int flags;
	int w;
	int h;
	int caps;
	int rest[15];
} Desc;

/* ADDRESS: GOLDDETL 0x005ac800 */
/* ADDRESS: GOLDDE 0x005bea00 */
void d2_OpenEntityPicker(int unused, int title)
{
	Desc d;

	memset(&d, 0, sizeof(d));
	d.flags = 0x204;
	d.w = (*(int*) &gm_TargetPersonTypeMask);
	d.caps = 6;
	d.h = ((int*) &gm_TargetPersonTypeMask)[1];
	d2_ShowTabbedSelectionDialog(&d, title, 0, 0);
}

/* --- d2_RunOfficeListDialog.c --- */
/* SIZE 0x38 */
typedef struct D2_AMT_TARGET_ROW {
	char* ent;    /* 0x00 */
	int h1;       /* 0x04 */
	int h2;       /* 0x08 */
	int text;     /* 0x0c */
	int pad10;    /* 0x10 */
	int pad14;    /* 0x14 */
	int pad18;    /* 0x18 */
	int text1;    /* 0x1c */
	int text2;    /* 0x20 */
	int text3;    /* 0x24 */
	int text4;    /* 0x28 */
	int pad2c[3]; /* 0x2c */
} D2_AMT_TARGET_ROW;

int amt_CollectOfficeGroup7(int, int, char*);
void* gm_LookupEntityRecordById(int);
void d2_SetFormVisibility(int, int);

/* ADDRESS: GOLDTL 0x005cadc0 */
/* ADDRESS: GOLD 0x005beba0 */
/* ADDRESS: GOLDDE 0x005bea50 */
/* ADDRESS: GOLDDETL 0x005ac850 */
char* d2_RunOfficeListDialog(int officeKind, int arg1, int titleId, int fallbackTitleId, int (*cb)(char*, int))
{
	D2_AMT_TARGET_ROW rec[8];
	short* p;
	char* res;
	int dlg;
	char* ent;
	register char* q;
	int count = 0;
	int again;
	register int sel;
	int i;
	int j;
	float f;

	res = 0;
	p = 0;
	dlg = d2_LoadForm(0, 0, "special\\amt2");
	d2_CenterDialogWindows(dlg);
	sel = 0;
	again = 1;
	do {
		if (again) {
			d2_SetForm((int) dlg, 2);
			io_AppendText(str_dollar_C);
			if (sel) {
				io_AppendText((char*) (0xa0), *(unsigned short*) p);
			}
			else {
				io_AppendText("$Z$[%s$]", officeKind + 0x12b2);
			}
			d2_SetForm((int) dlg, 3);
			io_AppendText(str_dollar_C);
			if (titleId || fallbackTitleId) {
				io_AppendText((char*) (titleId ? titleId : fallbackTitleId));
			}
			d2_SetForm((int) dlg, 1);
			d2_ClearWindowChildren(d2_CurrentWindowId, 1);
			for (i = 0; i < 8; i++) {
				rec[i].ent = 0;
				rec[i].h1 = -1;
				rec[i].text = 0;
			}
			if (officeKind == 0) {
				count = 0;
				for (i = 0; i < 768 && count < 8; i++) {
					if (((char*) spiel_ActorSlots.gm_EntitySlotTable)[i * 0x21c + 2] == 6 ||
						((char*) spiel_ActorSlots.gm_EntitySlotTable)[i * 0x21c + 2] == 7 ||
						((char*) spiel_ActorSlots.gm_EntitySlotTable)[i * 0x21c + 2] == 5) {
						rec[count].ent = (char*) &((char*) spiel_ActorSlots.gm_EntitySlotTable)[i * 0x21c];
						count++;
					}
				}
			}
			else if (officeKind > 0 && officeKind < 7) {
				char buf[0x90];
				count = amt_FindOfficeSlotsByKind(officeKind, 6, (OFFICE_SLOT*) buf);
				for (i = 0; i < count; i++) {
					rec[i].ent = (char*) gm_LookupEntityRecordById(*(int*) (buf + i * 0x18 + 4));
					rec[i].text = *(unsigned char*) (buf + i * 0x18 + 8);
				}
			}
			else if (officeKind == 7) {
				char buf[0x90];
				count = amt_CollectOfficeGroup7(0, 6, buf);
				for (i = 0; i < count; i++) {
					rec[i].ent = (char*) gm_LookupEntityRecordById(*(int*) (buf + i * 0x18 + 4));
					rec[i].text = *(unsigned char*) (buf + i * 0x18 + 8);
				}
			}
			else if (officeKind == 8) {
				char buf[0x78];
				count = amt_FindOfficeSlotsByKind(officeKind, 5, (OFFICE_SLOT*) buf);
				for (i = 0; i < count; i++) {
					rec[i].ent = (char*) gm_LookupEntityRecordById(*(int*) (buf + i * 0x18 + 4));
					rec[i].text = *(unsigned char*) (buf + i * 0x18 + 8);
				}
			}
			else {
				goto fail;
			}
			if (count == 0) {
				goto fail;
			}
			for (i = 0; i < count; i++) {
				ent = (char*) ((char*) spiel_ActorSlots.gm_EntitySlotTable) +
					  (rec[i].ent - (char*) ((char*) spiel_ActorSlots.gm_EntitySlotTable));
				q = (char*) (rec + i);
				if (!ent) {
					continue;
				}
				*(int*) (q + 0x1c) = *(unsigned char*) (ent + 0xc) != 0 ? 0x6c9 : 0x6ca;
				*(int*) (q + 0x20) = 0;
				if ((*(unsigned char*) (gm_LocalPlayerSlot * 0x21c +
										((int) ((char*) spiel_ActorSlots.gm_EntitySlotTable) + 0x9)) !=
					 *(unsigned char*) (ent + 9)) &&
					(*(unsigned int*) (ent + 0x1c8) & 0x800000)) {
					j = 0;
					for (j = (int) he_StartHandlungSearch(1, 0, 0x6f); j; j = (int) he_fn_Handlung()) {
						if ((*(int*) (j + 0xac) ==
							 *(int*) (gm_LocalPlayerSlot * 0x21c +
									  ((int) ((char*) spiel_ActorSlots.gm_EntitySlotTable) + 0x4))) &&
							(*(int*) (ent + 4) == *(int*) (j + 0xb0))) {
							*(int*) (q + 0x20) = 0x6cc;
							break;
						}
					}
				}
				rec[i].text3 = 0;
				if (CountMatchingStraftatEntries(*(int*) (ent + 4), gm_LocalPlayerSlot) > 0) {
					*(int*) (q + 0x24) = 0x6cd;
				}
				else {
					for (j = (int) he_StartHandlungSearch(1, 0, 0x18); j; j = (int) he_fn_Handlung()) {
						if ((*(unsigned short*) (j + 8) == gm_LocalPlayerSlot) &&
							(*(int*) (ent + 4) == *(int*) (j + 0xc4))) {
							*(int*) (q + 0x24) = 0x6ce;
							break;
						}
					}
				}
				*(int*) (q + 0x28) = 0;
				for (j = (int) he_StartHandlungSearch(1, 0, 0x45); j; j = (int) he_fn_Handlung()) {
					if ((*(int*) (j + 0xac) == *(int*) (gm_LocalPlayerSlot * 0x21c +
														((int) ((char*) spiel_ActorSlots.gm_EntitySlotTable) + 0x4))) &&
						(*(int*) (ent + 4) == *(int*) (j + 0xb0))) {
						*(int*) (q + 0x28) = 0x6cb;
						break;
					}
				}
				if (!*(int*) (q + 0x28)) {
					f = gm_GetEntityHealth(ent);
					if (f < 100.0f) {
						*(int*) (q + 0x28) = 0x6d2;
					}
					else if (f < 350.0f) {
						*(int*) (q + 0x28) = 0x6d1;
					}
					else if (f < 650.0f) {
						*(int*) (q + 0x28) = 0x6d0;
					}
					else {
						*(int*) (q + 0x28) = 0x6cf;
					}
				}
			}
			if (officeKind && (officeKind != 7)) {
				d2_DrawOfficeCandidateGrid(
					d2_CurrentWindowId,
					officeKind,
					arg1,
					count,
					(D2_PERSON_CARD_ITEM*) rec,
					p ? p
					  : (short*) (gm_LocalPlayerSlot * 0x21c + ((int) ((char*) spiel_ActorSlots.gm_EntitySlotTable)))
				);
			}
			else {
				d2_DrawPersonCardGrid(
					d2_CurrentWindowId,
					officeKind,
					arg1,
					count,
					(D2_PERSON_CARD_ITEM*) rec,
					(int) (p ? p
							 : (short*) (gm_LocalPlayerSlot * 0x21c +
										 ((int) ((char*) spiel_ActorSlots.gm_EntitySlotTable))))
				);
			}
			again = 0;
		}
		if ((*(int*) ((char*) &io_MouseTable.io_ActiveCursorX + 0x20))) {
			d2_DialogCloseRequested = 1;
		}
		else {
			if ((*(int*) ((char*) &io_MouseTable.io_ActiveCursorX + 0x28))) {
				if (!sel) {
					res = 0;
					p = 0;
					for (i = 0; i < count; i++) {
						if (rec[i].h2 == d2_CurrentElementId) {
							goto found2;
						}
					}
					goto loopend;
				found2:
					if ((i > -1) && (i < count)) {
						ent = rec[i].ent;
						if (ent) {
							p = 0;
							again = 1;
							if (*(unsigned short*) ent != 0xffff) {
								p = (short*) ent;
								sel = 1;
							}
						}
					}
					goto loopend;
				}
			}
			else if (sel) {
				sel = 0;
				p = 0;
				again = 1;
				goto loopend;
			}
			if ((*(int*) ((char*) &io_MouseTable.io_ActiveCursorX + 0x18)) &&
				(d2_MouseInputTables.d2_DialogButtonAction != -1)) {
				res = 0;
				for (i = 0; i < count; i++) {
					if (rec[i].h1 == d2_CurrentElementId) {
						goto found1;
					}
				}
				goto setagain1;
			found1:
				if ((i > -1) && (i < count)) {
					ent = rec[i].ent;
					if (*(unsigned short*) ent == 0xffff) {
						p = 0;
						sel = 0;
						again = 1;
						goto loopend;
					}
					else if (!cb) {
						d2_DialogCloseRequested = 1;
						res = ent;
					}
					else {
						d2_SetFormVisibility(dlg, 0);
						res = cb(ent, 0) ? ent : 0;
						d2_SetFormVisibility(dlg, 1);
					}
				}
			setagain1:
				again = 1;
			}
		}
	loopend:;
	} while (main_RunFrameLoop((int) d2_RunOfficeListDialog, 0x657c7));
	d2_DestroyForm(dlg);
	return res;
fail:
	d2_DialogCloseRequested = 1;
	main_RunFrameLoop((int) d2_RunOfficeListDialog, 0x657c7);
	d2_DestroyForm(dlg);
	return 0;
}

/* --- d2_CollectDynastyCandidates.c --- */

/* One 0x21c-byte record of the 0x7f4ca0 entity table. Only the fields this
 * body reads are named; the rest stays padding. */
typedef struct DLG_16_Ent {
	unsigned short id;  /* 0x00 */
	unsigned char kind; /* 0x02 */
	char pad3;          /* 0x03 */
	int key;            /* 0x04 */
	char pad8;          /* 0x08 */
	unsigned char b9;   /* 0x09 */
	char padA[0x50 - 0xa];
	unsigned short w50; /* 0x50 */
	char pad52[0x58 - 0x52];
	unsigned char b58; /* 0x58 */
	char pad59[0x5c - 0x59];
	int sel[8]; /* 0x5c */
	char pad7c[0x21c - 0x7c];
} DLG_16_Ent;
/* SIZE 0x21c */

/* One 0x38-byte result row. */
typedef struct DLG_16_Row {
	DLG_16_Ent* ent; /* 0x00 */
	char pad4[0x2c - 4];
	int cls;       /* 0x2c */
	int val;       /* 0x30 */
	char pad34[4]; /* 0x34 */
} DLG_16_Row;
/* SIZE 0x38 */

/* Iterator node returned by he_StartHandlungSearch / he_fn_Handlung. */
typedef struct Node {
	char pad0[0xac];
	int keyac; /* 0xac */
	int b0;    /* 0xb0 */
} Node;
/* SIZE 0xb4 */

/* ADDRESS: GOLDTL 0x005cb440 */
/* ADDRESS: GOLDDETL 0x005aced0 */
/* ADDRESS: GOLDDE 0x005bf0d0 */
int d2_CollectDynastyCandidates(DLG_16_Ent* subject, unsigned int capacity, DLG_16_Row* rows, int filterKind)
{
	int n;
	int i;
	int j;
	DLG_16_Ent* e;
	Node* p;
	DLG_16_Row* o;

	n = 0;
	if (capacity == 0) {
		for (i = 0; i < 768; i++) {
			e = &((DLG_16_Ent*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[i];
			if (e == subject || e->id == 0xffff || e->kind >= 10) {
				continue;
			}
			for (j = 0; j < 8; j++) {
				if (subject->sel[j] == e->key) {
					goto found;
				}
			}
			if (e->w50 != subject->w50 || e->b58 != subject->b58) {
				continue;
			}
		found:
			n++;
		}
		for (p = (void*) he_StartHandlungSearch(1, 0, 0x41); p != 0; p = (void*) he_fn_Handlung()) {
			if (p->keyac == subject->key) {
				n++;
				break;
			}
		}
		return n;
	}
	o = rows;
	memset(rows, 0, capacity * sizeof(DLG_16_Row));
	n = 0;
	for (i = 0; i < 768; i++) {
		if (n < capacity) {
			e = &((DLG_16_Ent*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[i];
			if (e == subject || e->id == 0xffff || e->kind >= 10) {
				goto next_entity;
			}
			for (j = 0; j < 8; j++) {
				if (subject->sel[j] == e->key) {
					switch (j) {
					default:
						o->ent = e;
						o->cls = (e->b9 != 0) + 6;
						break;
					case 2:
						o->ent = e;
						o->cls = 1;
						break;
					case 1:
						o->ent = e;
						o->cls = 0;
						break;
					case 0:
						o->ent = e;
						o->cls = (e->b9 != 0) + 4;
						break;
					}
					n++;
					o++;
					goto next_entity;
				}
			}
			if (e->w50 == subject->w50 && e->b58 == subject->b58) {
				o->ent = e;
				o->cls = (e->b9 != 0) + 2;
				n++;
				o++;
			}
		}
		else {
			break;
		}
	next_entity:;
	}
	if (n < capacity) {
		for (p = (void*) he_StartHandlungSearch(1, 0, 0x41); p != 0; p = (void*) he_fn_Handlung()) {
			if (p->keyac == subject->key) {
				e = (DLG_16_Ent*) gm_LookupEntityRecordById(p->b0);
				if (e != 0 && e->key != subject->sel[0]) {
					rows[n].ent = e;
					rows[n].cls = (e->b9 != 0) + 8;
					n++;
				}
				break;
			}
		}
	}
	for (i = 0; i < n; i++) {
		d2_BuildPersonStatusDesc((DLG_11_Sel*) &rows[i]);
		rows[i].val = gm_MatchesTargetFilter(subject->id, rows[i].ent->id, (unsigned char*) filterKind, 0);
	}
	return n;
}

/* --- d2_CollectHighFavorEntities.c --- */

/* ADDRESS: GOLD 0x005bf450 */
/* ADDRESS: GOLDTL 0x005cb670 */
/* ADDRESS: GOLDDETL 0x005ad100 */
/* ADDRESS: GOLDDE 0x005bf300 */
int d2_CollectHighFavorEntities(char* sourceRecord, int n, char* results, int filter)
{
	char* h;
	int count;
	int i;
	int t;
	float d;

	count = 0;
	if (n == 0) {
		h = (char*) ((char (*)[])(&spiel_ActorSlots.gm_EntitySlotTable));
		while ((int) h < ((int) ((char (*)[])(&spiel_ActorSlots.gm_EntitySlotTable)) + 0x65400)) {
			if (h != sourceRecord && *(unsigned short*) h != 0xffff && *(unsigned char*) (h + 2) >= 2 &&
				*(unsigned char*) (h + 2) <= 7) {
				d = gm_CalcEntityFavor(*(unsigned short*) sourceRecord, *(unsigned short*) h, 1);
				if (d >= 75.0f && *(int*) (h + 0x210) != *(int*) (sourceRecord + 4)) {
					count++;
				}
			}
			h += 0x21c;
		}
		return count;
	}
	memset(results, 0, n * 0x38);
	h = (char*) ((char (*)[])(&spiel_ActorSlots.gm_EntitySlotTable));
	while ((int) h < ((int) ((char (*)[])(&spiel_ActorSlots.gm_EntitySlotTable)) + 0x65400)) {
		if (h != sourceRecord && *(unsigned short*) h != 0xffff && *(unsigned char*) (h + 2) >= 2 &&
			*(unsigned char*) (h + 2) <= 7) {
			d = gm_CalcEntityFavor(*(unsigned short*) sourceRecord, *(unsigned short*) h, 1);
			if (d >= 75.0f && *(int*) (h + 0x210) != *(int*) (sourceRecord + 4)) {
				if ((float) *(int*) (results + n * 0x38 - 0xc) < d) {
					*(int*) (results + n * 0x38 - 0x38) = (int) h;
					*(int*) (results + n * 0x38 - 0xc) = d;
					count++;
					for (i = n - 1; i != 0; i--) {
						if (*(int*) (results + (i - 1) * 0x38 + 0x2c) < *(int*) (results + i * 0x38 + 0x2c)) {
							d = *(int*) (results + (i - 1) * 0x38 + 0x2c);
							t = *(int*) (results + (i - 1) * 0x38);
							*(int*) (results + (i - 1) * 0x38) = *(int*) (results + i * 0x38);
							*(int*) (results + (i - 1) * 0x38 + 0x2c) = *(int*) (results + i * 0x38 + 0x2c);
							*(int*) (results + i * 0x38) = t;
							*(int*) (results + i * 0x38 + 0x2c) = d;
						}
					}
				}
			}
		}
		h += 0x21c;
	}
	if ((unsigned int) count >= (unsigned int) n) {
		count = n;
	}
	for (i = 0; i < count; i++) {
		d2_BuildPersonStatusDesc((DLG_11_Sel*) (results + i * 0x38));
		*(int*) (results + i * 0x38 + 0x30) = gm_MatchesTargetFilter(
			*(unsigned short*) sourceRecord,
			*(unsigned short*) *(int*) (results + i * 0x38),
			(unsigned char*) filter,
			0
		);
	}
	return count;
}

/* --- d2_CollectHostilePersonList.c --- */

/* ADDRESS: GOLD 0x005bf640 */
/* ADDRESS: GOLDTL 0x005cb860 */
/* ADDRESS: GOLDDETL 0x005ad2f0 */
/* ADDRESS: GOLDDE 0x005bf4f0 */
unsigned int d2_CollectHostilePersonList(char* sourceEntity, int maxCount, char* outList, unsigned char* filter)
{
	char* h;
	int count;
	int i;
	int t;
	float d;

	count = 0;
	if (maxCount == 0) {
		h = (char*) ((char (*)[])(&spiel_ActorSlots.gm_EntitySlotTable));
		while ((int) h < ((int) ((char (*)[])(&spiel_ActorSlots.gm_EntitySlotTable)) + 0x65400)) {
			if (h != sourceEntity && *(unsigned short*) h != 0xffff && *(unsigned char*) (h + 2) >= 2 &&
				*(unsigned char*) (h + 2) <= 7) {
				d = gm_CalcEntityFavor(*(unsigned short*) sourceEntity, *(unsigned short*) h, 1);
				if (d <= 33.0f || *(int*) (h + 0x210) == *(int*) (sourceEntity + 4)) {
					count++;
				}
			}
			h += 0x21c;
		}
		return count;
	}
	memset(outList, 0, maxCount * 0x38);
	for (i = 0; (unsigned int) i < (unsigned int) maxCount; i++) {
		*(int*) (outList + i * 0x38 + 0x2c) = 100;
	}
	h = (char*) ((char (*)[])(&spiel_ActorSlots.gm_EntitySlotTable));
	while ((int) h < ((int) ((char (*)[])(&spiel_ActorSlots.gm_EntitySlotTable)) + 0x65400)) {
		if (h != sourceEntity && *(unsigned short*) h != 0xffff && *(unsigned char*) (h + 2) >= 2 &&
			*(unsigned char*) (h + 2) <= 7) {
			if (*(int*) (h + 0x210) == *(int*) (sourceEntity + 4)) {
				d = 0.0f;
			}
			else {
				d = gm_CalcEntityFavor(*(unsigned short*) sourceEntity, *(unsigned short*) h, 1);
				if (!(d <= 33.0f)) {
					goto next;
				}
			}
			if (d < (float) *(int*) (outList + maxCount * 0x38 - 0xc)) {
				*(int*) (outList + maxCount * 0x38 - 0x38) = (int) h;
				*(int*) (outList + maxCount * 0x38 - 0xc) = d;
				count++;
				for (i = maxCount - 1; i != 0; i--) {
					if (*(int*) (outList + (i - 1) * 0x38 + 0x2c) > *(int*) (outList + i * 0x38 + 0x2c)) {
						d = *(int*) (outList + (i - 1) * 0x38 + 0x2c);
						t = *(int*) (outList + (i - 1) * 0x38);
						*(int*) (outList + (i - 1) * 0x38) = *(int*) (outList + i * 0x38);
						*(int*) (outList + (i - 1) * 0x38 + 0x2c) = *(int*) (outList + i * 0x38 + 0x2c);
						*(int*) (outList + i * 0x38) = t;
						*(int*) (outList + i * 0x38 + 0x2c) = d;
					}
				}
			}
		}
	next:
		h += 0x21c;
	}
	if ((unsigned int) count >= (unsigned int) maxCount) {
		count = maxCount;
	}
	for (i = 0; i < count; i++) {
		d2_BuildPersonStatusDesc((DLG_11_Sel*) (outList + i * 0x38));
		*(int*) (outList + i * 0x38 + 0x30) = gm_MatchesTargetFilter(
			*(unsigned short*) sourceEntity,
			*(unsigned short*) *(int*) (outList + i * 0x38),
			filter,
			0
		);
	}
	return count;
}

/* --- d2_CollectAction6fCandidates.c --- */

typedef struct {
	unsigned short* house;
	char pad4[0x28];
	int role;
	int value;
	int task;
} Action6fCandidate;
/* SIZE 0x38 */

/* ADDRESS: GOLDTL 0x005cba60 */
/* ADDRESS: GOLDDETL 0x005ad4f0 */
/* ADDRESS: GOLDDE 0x005bf6f0 */
int d2_CollectAction6fCandidates(unsigned short* who, unsigned int max, Action6fCandidate* out, int kind)
{
	unsigned short* ps[4];
	HE_ACTION_RECORD* t;
	unsigned short* q;
	int count;
	int i;

	count = 0;
	t = he_StartHandlungSearch(1, 0, 0x6f);
	while (t != 0 && count < 4) {
		if (t->f_ac.s32 == *(int*) (who + 2)) {
			q = gm_LookupEntityRecordById(t->f_b0);
			if (q != 0) {
				ps[count] = q;
				count++;
				t = he_fn_Handlung();
				continue;
			}
		}
		t = he_fn_Handlung();
	}

	if (max != 0) {
		memset(out, 0, max * 0x38);
		for (i = 0; i < (max < (unsigned int) count ? max : count); i++, out++) {
			out->house = ps[i];
			d2_BuildPersonStatusDesc((DLG_11_Sel*) out);
			out->value = gm_MatchesTargetFilter(*who, *out->house, (unsigned char*) kind, 0);
		}
	}
	return count;
}

/* --- d2_CollectAction2cCandidates.c --- */

#pragma pack(push, 2)
/* SIZE 0xe */

#pragma pack(pop)

/* SIZE 0x38 */
typedef struct {
	unsigned short* house;
	char pad4[0x28];
	int role;
	int value;
	int task;
} Action2cCandidate;

/* ADDRESS: GOLDDETL 0x005ad5c0 */
/* ADDRESS: GOLDDE 0x005bf7c0 */
int d2_CollectAction2cCandidates(unsigned short* who, unsigned int max, Action2cCandidate* out, int kind)
{
	int result;
	int mindays;
	unsigned short* ps[6];
	int role[6];
	HE_ACTION_RECORD* t;
	Action2cCandidate* o;
	unsigned short* p;
	int found;
	int n;
	int i;
	int k;

	mindays = 200;
	result = 0;
	if (max == 0) {
		for (t = he_StartHandlungSearch(1, 0, 0x2c); t != 0; t = he_fn_Handlung()) {
			found = 0;
			if ((p = gm_LookupEntityRecordById(t->f_ac.s32)) == 0) {
				continue;
			}
			if (p == who) {
				found = 1;
			}
			if ((p = gm_LookupEntityRecordById(t->f_b0)) == 0) {
				continue;
			}
			if (p == who) {
				found = 1;
			}
			if ((p = gm_LookupEntityRecordById(t->f_b4.s32)) == 0) {
				continue;
			}
			if (p == who) {
				found = 1;
			}
			if ((p = gm_LookupEntityRecordById(t->f_b8)) == 0) {
				continue;
			}
			if (p == who) {
				found = 1;
			}
			if ((p = gm_LookupEntityRecordById(t->f_bc)) == 0) {
				continue;
			}
			n = 5;
			if (p == who) {
				found = 1;
			}
			if ((p = gm_LookupEntityRecordById(t->f_c0)) != 0) {
				n = 6;
				if (p == who) {
					found = 1;
				}
			}
			if (found) {
				result += n;
			}
		}
		return result;
	}
	for (t = he_StartHandlungSearch(1, 0, 0x2c); t != 0; t = he_fn_Handlung()) {
		found = 0;
		if (*(int*) (((char*) t) + 0xc5) - (*(GAME_TIMESTAMP*) &gm_ClockTimestampNow).unit_0 > mindays) {
			continue;
		}
		if ((ps[0] = gm_LookupEntityRecordById(t->f_ac.s32)) == 0) {
			continue;
		}
		role[0] = 0;
		if (ps[0] == who) {
			found = 1;
		}
		if ((ps[1] = gm_LookupEntityRecordById(t->f_b0)) == 0) {
			continue;
		}
		role[1] = 1;
		if (ps[1] == who) {
			found = 1;
		}
		if ((ps[2] = gm_LookupEntityRecordById(t->f_b4.s32)) == 0) {
			continue;
		}
		role[2] = 2;
		if (ps[2] == who) {
			found = 1;
		}
		if ((ps[3] = gm_LookupEntityRecordById(t->f_b8)) == 0) {
			continue;
		}
		role[3] = 3;
		if (ps[3] == who) {
			found = 1;
		}
		if ((ps[4] = gm_LookupEntityRecordById(t->f_bc)) == 0) {
			continue;
		}
		role[4] = 3;
		if (ps[4] == who) {
			found = 1;
		}
		if ((ps[5] = gm_LookupEntityRecordById(t->f_c0)) != 0) {
			role[5] = 4;
			if (ps[5] == who) {
				found = 1;
			}
		}
		if (!found) {
			continue;
		}
		mindays = *(int*) (((char*) t) + 0xc5) - (*(GAME_TIMESTAMP*) &gm_ClockTimestampNow).unit_0;
		o = out;
		for (i = 0, k = 0; i < 6 && (unsigned int) i < max; i++) {
			if (ps[i] != 0) {
				o->house = ps[i];
				o->role = role[i];
				o->task = t->serial;
				d2_BuildPersonStatusDesc((DLG_11_Sel*) o);
				o->value = gm_MatchesTargetFilter(*who, *o->house, (unsigned char*) kind, 0);
				k++;
				o++;
			}
		}
		result = k;
	}
	return result;
}

/* --- d2_CollectDuelOrPruegelCandidates.c --- */

/* ADDRESS: GOLDTL 0x005cbe00 */
/* ADDRESS: GOLDDETL 0x005ad890 */
/* ADDRESS: GOLDDE 0x005bfa90 */
int d2_CollectDuelOrPruegelCandidates(int* src, unsigned limit, int* out, int filterKind)
{
	HE_ACTION_RECORD* rec;
	int found;
	int count;

	count = 0;
	if (limit == 0) {
		if (src[0x72] & 0x400) {
			rec = (void*) he_StartHandlungSearch(1, 0, 0x47);
			while (rec) {
				if (rec->f_ac.s32 == src[1]) {
					found = (int) gm_LookupEntityRecordById(rec->f_b0);
				}
				else if (rec->f_b0 == src[1]) {
					found = (int) gm_LookupEntityRecordById(rec->f_ac.s32);
				}
				else {
					rec = (void*) he_fn_Handlung();
					continue;
				}
				if (found) {
					count = 1;
				}
				break;
			}
		}
		rec = (void*) he_StartHandlungSearch(2, 2, *(unsigned short*) src, 0, 0x18);
		while (rec) {
			if (gm_LookupEntityRecordById(rec->f_c4.s32)) {
				count++;
			}
			rec = (void*) he_fn_Handlung();
		}
		return count;
	}
	{
		int* dst;
		int n;

		count = 0;
		if (src[0x72] & 0x400) {
			rec = (void*) he_StartHandlungSearch(1, 0, 0x47);
			while (rec) {
				if (rec->f_ac.s32 == src[1]) {
					found = (int) gm_LookupEntityRecordById(rec->f_b0);
				}
				else if (rec->f_b0 == src[1]) {
					found = (int) gm_LookupEntityRecordById(rec->f_ac.s32);
				}
				else {
					rec = (void*) he_fn_Handlung();
					continue;
				}
				if (found) {
					out[0] = found;
					out[0xb] = 0;
					count = 1;
				}
				break;
			}
		}
		rec = (void*) he_StartHandlungSearch(2, 2, *(unsigned short*) src, 0, 0x18);
		if (rec) {
			dst = (int*) ((char*) out + count * 0x38);
			do {
				if (count >= limit) {
					break;
				}
				found = (int) gm_LookupEntityRecordById(rec->f_c4.s32);
				if (found) {
					dst[0] = found;
					dst[0xb] = 1;
					count++;
					dst = (int*) ((char*) dst + 0x38);
				}
				rec = (void*) he_fn_Handlung();
			} while (rec);
		}
		if (count > 0) {
			n = count;
			do {
				d2_BuildPersonStatusDesc((DLG_11_Sel*) out);
				out[0xc] = gm_MatchesTargetFilter(
					*(unsigned short*) src,
					*(unsigned short*) out[0],
					(unsigned char*) filterKind,
					0
				);
				out = (int*) ((char*) out + 0x38);
				n--;
			} while (n);
		}
		return count;
	}
}

/* --- d2_CollectOfficePeers.c --- */
typedef struct DLG_22_Sel {
	char* who;
	char pad4[0x28];
	int x2c;
	int x30;
	int x34;
} DLG_22_Sel;
/* SIZE 0x38 */

int amt_CollectOfficeCandidates(int k, int max, char** out);

/* Block fill: sets the ebx bytes at edi to zero (value variant: to the low byte of eax), bytewise
 * up to a 4-byte boundary, then dwords, then the tail. Clobbers eax, ebx, ecx and edi; the compiler
 * saves the ebx and edi it sees used. Asm because the original likely used an inline asm fill
 * macro, and no MSVC 6 memset spelling emits this sequence (docs/handwritten-asm.md). */
/* ADDRESS: GOLD 0x005bfd90 */
/* ADDRESS: GOLDTL 0x005cbfb0 */
/* ADDRESS: GOLDDETL 0x005ada40 */
/* ADDRESS: GOLDDE 0x005bfc40 */
unsigned int d2_CollectOfficePeers(char* e, unsigned int max, DLG_22_Sel* out, void* q)
{
	int m;
	unsigned int n;
	ENTITY_RECORD* pl[3];
	char* ids[6];
	unsigned int k;
	int j;
	int i;

	if (*(unsigned char*) (e + 0x168) == 0) {
		return 0;
	}
	n = amt_CollectOfficeCandidates(*(unsigned char*) (e + 0x168), 6, ids);
	m = 0;
	for (i = 0; i < 768; i++) {
		if (m >= 3) {
			break;
		}
		if (((ENTITY_RECORD*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[i].entity_index != 0xffff &&
			((ENTITY_RECORD*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[i].entity_index != *(unsigned short*) e &&
			((ENTITY_RECORD*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[i].role_flags[3] ==
				*(unsigned char*) (e + 0x168)) {
			pl[m] = &((ENTITY_RECORD*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[i];
			m++;
		}
	}
	if (max == 0) {
		return m + n;
	}
	out->x34 = *(unsigned char*) (e + 0x168);
	for (k = 0; k < MIN(max, n); k++) {
		out[k].who = ids[k];
		out[k].x2c = 0;
		d2_BuildPersonStatusDesc((DLG_11_Sel*) &out[k]);
		out[k].x30 = gm_MatchesTargetFilter(*(unsigned short*) e, *(unsigned short*) out[k].who, q, 0);
	}
	for (j = 0; j < m; j++) {
		if (k >= max) {
			break;
		}
		out[k].who = (char*) pl[j];
		out[k].x2c = 1;
		d2_BuildPersonStatusDesc((DLG_11_Sel*) &out[k]);
		out[k].x30 = gm_MatchesTargetFilter(*(unsigned short*) e, *(unsigned short*) out[k].who, q, 0);
		k++;
	}
	return k;
}

/* --- d2_CollectPromotionPeers.c --- */

/* ADDRESS: GOLD 0x005bfee0 */
/* ADDRESS: GOLDTL 0x005cc100 */
/* ADDRESS: GOLDDETL 0x005adb90 */
/* ADDRESS: GOLDDE 0x005bfd90 */
int d2_CollectPromotionPeers(char* entity, unsigned int capacity, char* results, int query)
{
	int n;
	int i;
	int ids[4];
	char* ent;
	char* out;
	int count;

	count = 0;
	if (entity[0x166] == 0) {
		return 0;
	}
	n = amt_ListPromotionOffices((unsigned char*) entity, 4, ids);
	if (n == 0) {
		return 0;
	}
	if (capacity == 0) {
		ent = (char*) ((int) ((char (*)[])(&spiel_ActorSlots.gm_EntitySlotTable)) + 0x168);
		do {
			if (*ent != 0) {
				i = 0;
				if (n > 0) {
					do {
						if (ids[i] == (int) (unsigned char) *ent) {
							count++;
							break;
						}
						i++;
					} while (i < n);
				}
			}
			ent += 0x21c;
		} while ((int) ent < ((int) ((DYNAMIC_ENTITY_SAVE_ENTRY(*)[16])(&spiel_ActorSlots.g_entity_base)) + 0x168));
		return count;
	}
	i = 0;
	if (n > 0) {
		do {
			if ((unsigned int) count >= capacity) {
				break;
			}
			out = results + count * 0x38;
			ent = (char*) ((char (*)[])(&spiel_ActorSlots.gm_EntitySlotTable));
			do {
				if (ids[i] == (int) (unsigned char) ent[0x168]) {
					*(char**) out = ent;
					*(int*) (out + 0x34) = ids[i];
					d2_BuildPersonStatusDesc((DLG_11_Sel*) out);
					*(int*) (out + 0x30) = gm_MatchesTargetFilter(
						*(unsigned short*) entity,
						*(unsigned short*) *(char**) out,
						(unsigned char*) query,
						0
					);
					count++;
					out += 0x38;
					if ((unsigned int) count >= capacity) {
						break;
					}
				}
				ent += 0x21c;
			} while ((int) ent < (int) ((DYNAMIC_ENTITY_SAVE_ENTRY(*)[16])(&spiel_ActorSlots.g_entity_base)));
			i++;
		} while (i < n);
	}
	return count;
}

/* --- d2_ClearAndScrollSubform.c --- */

#if defined(REBREW_GOLD)
/* Selects form stage `stage` and clears its window. With a text stage other than -1, fills it,
 * adds scroll buttons and returns 0; otherwise returns the window's previous scroll limit. */
/* ADDRESS: GOLD 0x005c0020 */
/* ADDRESS: GOLDDE 0x005bfed0 */
int d2_ClearAndScrollSubform(int form, int stage, int textStage)
{
	int w;
	int win;

	d2_SetForm(form, stage);
	{
		char* wp = (char*) d2_FramePool.d2_Windows + 0x248;
		w = *(int*) (wp + d2_CurrentWindowId * 0x3c4);
	}
	io_AppendText("$C");
	d2_ClearWindowChildren(d2_CurrentWindowId, 1);
	if (textStage != -1) {
		win = d2_CurrentWindowId;
		*(int*) (((char*) d2_FramePool.d2_Windows + 0x248) + d2_CurrentWindowId * 0x3c4) = 0;
		d2_SetForm(form, textStage);
		io_AppendText("$C");
		d2_AddWindowScrollButtons(-1, -1, d2_CurrentWindowId, win, 0x767);
		d2_SetForm(form, stage);
		return 0;
	}
	return w;
}
#else

/* ADDRESS: GOLDDETL 0x005adcd0 */
int d2_ClearAndScrollSubform(int dlg, int sel, int alt)
{
	int prev;
	int old;

	d2_SetForm(dlg, sel);
	prev = ((int (*)[243])((char*) d2_FramePool.d2_Windows + 0x258))[d2_CurrentWindowId][0];
	io_AppendText("$C");
	d2_ClearWindowChildren(d2_CurrentWindowId, 1);
	if (alt != -1) {
		((int (*)[243])((char*) d2_FramePool.d2_Windows + 0x258))[d2_CurrentWindowId][0] = 0;
		old = d2_CurrentWindowId;
		d2_SetForm(dlg, alt);
		io_AppendText("$C");
		d2_AddWindowScrollButtons(-1, -1, d2_CurrentWindowId, old, 0x767);
		d2_SetForm(dlg, sel);
		return 0;
	}
	return prev;
}
#endif

/* --- d2_EnableDialogItems.c --- */
void d2_SetElementEnabled(int, int);

/* ADDRESS: GOLDDETL 0x005add80 */
/* ADDRESS: GOLDDE 0x005bff80 */
void d2_EnableDialogItems(int count, char* items)
{
	int* ctrl_id;

	if (count > 0) {
		ctrl_id = (int*) (items + 8);
		do {
			d2_SetElementEnabled(*ctrl_id, 1);
			ctrl_id = (int*) ((char*) ctrl_id + 0x38);
		} while (--count);
	}
}

/* --- d2_LayoutDynastyCandidateList.c --- */
/* SIZE 0x3cc */

typedef struct {
	char pad0[0x10];
	int card_x;
	int card_y;
	char pad18[0x14];
	int label_index;
	char pad30[8];
} DLG_26_Item;
/* SIZE 0x38 */

/* ADDRESS: GOLDDETL 0x005addb0 */
/* ADDRESS: GOLDDE 0x005bffb0 */
int d2_LayoutDynastyCandidateList(int dialogId, int stage, int textStage, unsigned int item_count, DLG_26_Item* items)
{
	int scroll_limit;
	int half_width;
	unsigned int i;

	if (item_count == 0) {
		return 0;
	}
	scroll_limit = d2_ClearAndScrollSubform(dialogId, stage, textStage);
	half_width =
		(((D2_GUI_WINDOW*) ((char*) ((Win_1015f40*) d2_FramePool.d2_Windows) + (d2_CurrentWindowId) *D2_WINDOW_SIZE))
			 ->width) /
		2;
	d2_ShowCenteredText(((int) txt_TextTable.txt_TextEntries[TXT_DYNASTY_TITLE]), half_width, 8, half_width * 2, 0x55);
	for (i = 0; i < item_count; i++) {
		items[i].card_x = 0x4b;
		items[i].card_y = i * 0x70 + 0x28;
		d2_DrawPersonCard(0x4b, i * 0x70 + 0x28, d2_CurrentWindowId, 0x56, (int*) &items[i], 1);
		d2_CreateRightAlignedText(
			((int*) &txt_TextTable.txt_TextEntries[TXT_DYNASTY_LABELS])[items[i].label_index],
			0x14a,
			i * 0x70 + 0x28 + 0x1e,
			200,
			0x55
		);
	}
	d2_EnableDialogItems(item_count, (char*) items);
#if defined(REBREW_GOLD)
	((GOLD_GUI_WINDOW*) d2_FramePool.d2_Windows)[d2_CurrentWindowId].scroll = scroll_limit;
	((GOLD_GUI_WINDOW*) d2_FramePool.d2_Windows)[d2_CurrentWindowId].step = 0x70;
#else
	*(int*) &((D2_WIN*) ((Win_1015f40*) d2_FramePool.d2_Windows))[d2_CurrentWindowId].pad3c[0x21c] = scroll_limit;
	*(int*) &((D2_WIN*) ((Win_1015f40*) d2_FramePool.d2_Windows))[d2_CurrentWindowId].pad3c[0x238] = 0x70;
#endif
	return 1;
}

/* --- d2_LayoutFavorCandidateList.c --- */
/* SIZE 0x3cc */

typedef struct {
	char pad0[0x10];
	int x10;
	int x14;
	char pad18[0x20];
} DLG_27_Item;
/* SIZE 0x38 */

/* ADDRESS: GOLDDETL 0x005adeb0 */
/* ADDRESS: GOLDDE 0x005c00b0 */
int d2_LayoutFavorCandidateList(int dialog, int selectedForm, int alternateForm, unsigned int n, DLG_27_Item* items)
{
	int y;
	int half;
	unsigned int i;

	if (n == 0) {
		return 0;
	}
	y = d2_ClearAndScrollSubform(dialog, selectedForm, alternateForm);
	half = (((D2_GUI_WINDOW*) ((char*) ((Win_1015f40*) d2_FramePool.d2_Windows) + (d2_CurrentWindowId) *D2_WINDOW_SIZE))
				->width) /
		   2;
	d2_ShowCenteredText(((int) txt_TextTable.txt_TextEntries[TXT_FAVOR_TITLE]), half, 8, half * 2, 0x55);
	for (i = 0; i < n; i++) {
		items[i].x10 = ((((D2_GUI_WINDOW*) ((char*) ((Win_1015f40*) d2_FramePool.d2_Windows) +
											(d2_CurrentWindowId) *D2_WINDOW_SIZE))
							 ->width) -
						*(short*) (d2_FileObjTable + 0x1ebd8)) /
					   2;
		items[i].x14 = i * 0x70 + 0x28;
		d2_DrawPersonCard(items[i].x10, i * 0x70 + 0x28, d2_CurrentWindowId, 0x56, (int*) &items[i], 1);
	}
	d2_EnableDialogItems(n, (char*) items);
#if defined(REBREW_GOLD)
	((GOLD_GUI_WINDOW*) d2_FramePool.d2_Windows)[d2_CurrentWindowId].scroll = y;
	((GOLD_GUI_WINDOW*) d2_FramePool.d2_Windows)[d2_CurrentWindowId].step = 0x70;
#else
	*(int*) &((D2_WIN*) ((Win_1015f40*) d2_FramePool.d2_Windows))[d2_CurrentWindowId].pad3c[0x21c] = y;
	*(int*) &((D2_WIN*) ((Win_1015f40*) d2_FramePool.d2_Windows))[d2_CurrentWindowId].pad3c[0x238] = 0x70;
#endif
	return 1;
}

#if !defined(REBREW_GOLD)
/* --- d2_LayoutDialogItemGrid.c --- */
/* SIZE 0x3cc */

typedef struct {
	char pad0[0x10];
	int card_x;
	int card_y;
	char pad18[0x20];
} DLG_28_Item;
/* SIZE 0x38 */

/* ADDRESS: GOLDDETL 0x005adfb0 */
int d2_LayoutDialogItemGrid(int dialogId, int stage, int textStage, unsigned int item_count, DLG_28_Item* items)
{
	int scroll_limit;
	int half_width;
	unsigned int i;

	if (item_count == 0) {
		return 0;
	}
	scroll_limit = d2_ClearAndScrollSubform(dialogId, stage, textStage);
	half_width = ((D2_WIN*) ((Win_1015f40*) d2_FramePool.d2_Windows))[d2_CurrentWindowId].width / 2;
	d2_ShowCenteredText((int) txt_TextTable.txt_TextEntries[5788], half_width, 8, half_width * 2, 0x55);
	for (i = 0; i < item_count; i++) {
		items[i].card_x = (((D2_WIN*) ((Win_1015f40*) d2_FramePool.d2_Windows))[d2_CurrentWindowId].width -
						   *(short*) (d2_FileObjTable + 0x1ebd8)) /
						  2;
		items[i].card_y = i * 0x70 + 0x28;
		d2_DrawPersonCard(items[i].card_x, i * 0x70 + 0x28, d2_CurrentWindowId, 0x56, (int*) &items[i], 1);
	}
	d2_EnableDialogItems(item_count, (char*) items);
	*(int*) &((D2_WIN*) ((Win_1015f40*) d2_FramePool.d2_Windows))[d2_CurrentWindowId].pad3c[0x21c] = scroll_limit;
	*(int*) &((D2_WIN*) ((Win_1015f40*) d2_FramePool.d2_Windows))[d2_CurrentWindowId].pad3c[0x238] = 0x70;
	return 1;
}
#endif

/* --- d2_LayoutGeliebteCandidateList.c --- */
#if defined(REBREW_GOLD)
#define GELIEBTE_TITLE ((int) txt_TextTable.txt_TextEntries[5788])
#else
#define GELIEBTE_TITLE ((int) txt_TextTable.txt_TextEntries[TXT_GELIEBTE_TITLE])
#endif
/* SIZE 0x3cc */

typedef struct {
	char pad0[0x10];
	int x10;
	int x14;
	char pad18[0x20];
} DLG_29_Item;
/* SIZE 0x38 */

/* ADDRESS: GOLDDETL 0x005ae0b0 */
/* ADDRESS: GOLDDE 0x005c01c0 */
int d2_LayoutGeliebteCandidateList(int dialog, int selectedForm, int alternateForm, unsigned int n, DLG_29_Item* items)
{
	int y;
	int half;
	unsigned int i;

	if (n == 0) {
		return 0;
	}
	y = d2_ClearAndScrollSubform(dialog, selectedForm, alternateForm);
	half = (((D2_GUI_WINDOW*) ((char*) ((Win_1015f40*) d2_FramePool.d2_Windows) + (d2_CurrentWindowId) *D2_WINDOW_SIZE))
				->width) /
		   2;
	d2_ShowCenteredText(GELIEBTE_TITLE, half, 8, half * 2, 0x55);
	for (i = 0; i < n; i++) {
		items[i].x10 = ((((D2_GUI_WINDOW*) ((char*) ((Win_1015f40*) d2_FramePool.d2_Windows) +
											(d2_CurrentWindowId) *D2_WINDOW_SIZE))
							 ->width) -
						*(short*) (d2_FileObjTable + 0x1ebd8)) /
					   2;
		items[i].x14 = i * 0x70 + 0x28;
		d2_DrawPersonCard(items[i].x10, i * 0x70 + 0x28, d2_CurrentWindowId, 0x56, (int*) &items[i], 1);
	}
	d2_EnableDialogItems(n, (char*) items);
#if defined(REBREW_GOLD)
	((GOLD_GUI_WINDOW*) d2_FramePool.d2_Windows)[d2_CurrentWindowId].scroll = y;
	((GOLD_GUI_WINDOW*) d2_FramePool.d2_Windows)[d2_CurrentWindowId].step = 0x70;
#else
	*(int*) &((D2_WIN*) ((Win_1015f40*) d2_FramePool.d2_Windows))[d2_CurrentWindowId].pad3c[0x21c] = y;
	*(int*) &((D2_WIN*) ((Win_1015f40*) d2_FramePool.d2_Windows))[d2_CurrentWindowId].pad3c[0x238] = 0x70;
#endif
	return 1;
}

#if !defined(REBREW_GOLD)
/* --- d2_LayoutTrialCandidateList.c --- */
/* SIZE 0x3cc */

typedef struct {
	unsigned short* x0;
	char pad4[0xc];
	int x10;
	int x14;
	char pad18[0x14];
	int x2c;
	char pad30[8];
} DLG_30_Item;
/* SIZE 0x38 */

/* ADDRESS: GOLDDETL 0x005ae1b0 */
int d2_LayoutTrialCandidateList(int dialogId, int formId, int altFormId, unsigned int n, DLG_30_Item* items)
{
	int y;
	char buf[0x100];
	int half;
	unsigned int i;

	if (n == 0) {
		return 0;
	}
	y = d2_ClearAndScrollSubform(dialogId, formId, altFormId);
	half = ((D2_WIN*) ((Win_1015f40*) d2_FramePool.d2_Windows))[d2_CurrentWindowId].width / 2;
	io_FormatTextBuffer(buf, (int) "%1N3", *items[0].x0);
	d2_ShowCenteredText((int) buf, half, 8, half * 2, 0x55);
	d2_ShowCenteredText((int) txt_TextTable.txt_TextEntries[5790], half, 0x20, half * 2, 0x55);
	io_FormatTextBuffer(buf, (int) "%1N3", *items[1].x0);
	d2_ShowCenteredText((int) buf, half, 0x38, half * 2, 0x55);
	for (i = 0; i < n; i++) {
		items[i].x10 = 0x4b;
		items[i].x14 = i * 0x70 + 0x52;
		d2_DrawPersonCard(0x4b, i * 0x70 + 0x52, d2_CurrentWindowId, 0x56, (int*) &items[i], 1);
		d2_CreateRightAlignedText(
			(int) txt_TextTable.txt_TextEntries[5791 + items[i].x2c],
			0x14a,
			i * 0x70 + 0x52 + 0x1e,
			200,
			0x55
		);
	}
	d2_EnableDialogItems(n, (char*) items);
	*(int*) &((D2_WIN*) ((Win_1015f40*) d2_FramePool.d2_Windows))[d2_CurrentWindowId].pad3c[0x21c] = y;
	*(int*) &((D2_WIN*) ((Win_1015f40*) d2_FramePool.d2_Windows))[d2_CurrentWindowId].pad3c[0x238] = 0x70;
	return 1;
}

/* --- d2_LayoutDuelOrPruegelCandidates.c --- */
/* SIZE 0x3cc */

typedef struct {
	char pad0[0x10];
	int x10;
	int x14;
	char pad18[0x14];
	int x2c;
	char pad30[8];
} DLG_31_Item;
/* SIZE 0x38 */

/* ADDRESS: GOLDDETL 0x005ae320 */
int d2_LayoutDuelOrPruegelCandidates(int dialogId, int formId, int altFormId, unsigned int n, DLG_31_Item* items)
{
	int y;
	int half;
	unsigned int i;

	if (n == 0) {
		return 0;
	}
	y = d2_ClearAndScrollSubform(dialogId, formId, altFormId);
	half = ((D2_WIN*) ((Win_1015f40*) d2_FramePool.d2_Windows))[d2_CurrentWindowId].width / 2;
	d2_ShowCenteredText((int) txt_TextTable.txt_TextEntries[5796], half, 8, half * 2, 0x55);
	for (i = 0; i < n; i++) {
		items[i].x10 = 0x4b;
		items[i].x14 = i * 0x70 + 0x28;
		d2_DrawPersonCard(0x4b, i * 0x70 + 0x28, d2_CurrentWindowId, 0x56, (int*) &items[i], 1);
		d2_CreateRightAlignedText(
			(int) txt_TextTable.txt_TextEntries[5797 + items[i].x2c],
			0x14a,
			i * 0x70 + 0x28 + 0x1e,
			200,
			0x55
		);
	}
	d2_EnableDialogItems(n, (char*) items);
	*(int*) &((D2_WIN*) ((Win_1015f40*) d2_FramePool.d2_Windows))[d2_CurrentWindowId].pad3c[0x21c] = y;
	*(int*) &((D2_WIN*) ((Win_1015f40*) d2_FramePool.d2_Windows))[d2_CurrentWindowId].pad3c[0x238] = 0x70;
	return 1;
}

/* --- d2_LayoutOfficePeerList.c --- */
/* SIZE 0x3cc */

typedef struct {
	char pad0[0x10];
	int card_x;
	int card_y;
	char pad18[0x14];
	int label_index;
	char pad30[4];
	int x34;
} DLG_32_Item;
/* SIZE 0x38 */

/* ADDRESS: GOLDDETL 0x005ae420 */
int d2_LayoutOfficePeerList(int dialogId, int stage, int textStage, unsigned int item_count, DLG_32_Item* items)
{
	int scroll_limit;
	char buf[0x200];
	int half_width;
	unsigned int i;

	if (item_count == 0) {
		return 0;
	}
	scroll_limit = d2_ClearAndScrollSubform(dialogId, stage, textStage);
	half_width = ((D2_WIN*) ((Win_1015f40*) d2_FramePool.d2_Windows))[d2_CurrentWindowId].width / 2;
	io_FormatTextBuffer(buf, 0x16a7, items[0].x34 + 0x253);
	d2_ShowCenteredText((int) buf, half_width, 8, half_width * 2, 0x55);
	for (i = 0; i < item_count; i++) {
		items[i].card_x = 0x4b;
		items[i].card_y = i * 0x70 + 0x28;
		d2_DrawPersonCard(0x4b, i * 0x70 + 0x28, d2_CurrentWindowId, 0x56, (int*) &items[i], 1);
		d2_CreateRightAlignedText(
			(int) txt_TextTable.txt_TextEntries[5800 + items[i].label_index],
			0x14a,
			i * 0x70 + 0x28 + 0x1e,
			200,
			0x55
		);
	}
	d2_EnableDialogItems(item_count, (char*) items);
	*(int*) &((D2_WIN*) ((Win_1015f40*) d2_FramePool.d2_Windows))[d2_CurrentWindowId].pad3c[0x21c] = scroll_limit;
	*(int*) &((D2_WIN*) ((Win_1015f40*) d2_FramePool.d2_Windows))[d2_CurrentWindowId].pad3c[0x238] = 0x70;
	return 1;
}
#else
typedef struct {
	char pad0[0x10];
	int x10;
	int x14;
	char pad18[0x14];
	int x2c;
	char pad30[4];
	int x34;
} D2_SUBFORM_ITEM;

enum {
	d2_NAME_PAIR_FIRST_CARD_Y = 82,
	d2_NAME_PAIR_CARD_X = 75,
	d2_NAME_PAIR_ROW_SPACING = 112,
	d2_NAME_PAIR_LABEL_X = 330,
	d2_NAME_PAIR_LABEL_Y_OFFSET = 30,
	d2_NAME_PAIR_LABEL_WIDTH = 200
};

enum {
	d2_PERSON_SUBFORM_FIRST_CARD_Y = 40,
	d2_PERSON_SUBFORM_CARD_X = 75,
	d2_PERSON_SUBFORM_ROW_SPACING = 112,
	d2_PERSON_SUBFORM_LABEL_X = 330,
	d2_PERSON_SUBFORM_LABEL_Y_OFFSET = 30,
	d2_PERSON_SUBFORM_LABEL_WIDTH = 200
};

/* ADDRESS: GOLD 0x005c0420 */
/* ADDRESS: GOLDDE 0x005c02d0 */
int d2_LayoutAlternatePersonCandidates(
	int dialog,
	int selectedForm,
	int alternateForm,
	unsigned int n,
	D2_SUBFORM_ITEM* items
)
{
	int y;
	int half;
	unsigned int i;

	if (n == 0) {
		return 0;
	}
	y = d2_ClearAndScrollSubform(dialog, selectedForm, alternateForm);
	half = ((GOLD_GUI_WINDOW*) d2_FramePool.d2_Windows)[d2_CurrentWindowId].width / 2;
	d2_ShowCenteredText((int) txt_TextTable.txt_TextEntries[5789], half, 8, half * 2, 0x55);
	for (i = 0; i < n; i++) {
		items[i].x10 = (((GOLD_GUI_WINDOW*) d2_FramePool.d2_Windows)[d2_CurrentWindowId].width -
						*(short*) (d2_FileObjTable + 0x1ebd8)) /
					   2;
		items[i].x14 = i * 0x70 + 0x28;
		d2_DrawPersonCard(items[i].x10, i * 0x70 + 0x28, d2_CurrentWindowId, 0x56, (int*) &items[i], 1);
	}
	d2_EnableDialogItems(n, (char*) items);
	((GOLD_GUI_WINDOW*) d2_FramePool.d2_Windows)[d2_CurrentWindowId].scroll = y;
	((GOLD_GUI_WINDOW*) d2_FramePool.d2_Windows)[d2_CurrentWindowId].step = 0x70;
	return 1;
}

/* ADDRESS: GOLD 0x005c0530 */
/* ADDRESS: GOLDDE 0x005c03e0 */
int d2_PopulateSubformListA(int dialog, int selectedForm, int textForm, unsigned int itemCount, int* items)
{
	char personName[256];
	int savedScrollLimit;
	int halfWidth;
	int labelWidth;
	int cardY;
	int* itemPosition;
	unsigned int remaining;

	if (itemCount == 0) {
		return 0;
	}
	savedScrollLimit = d2_ClearAndScrollSubform(dialog, selectedForm, textForm);
	halfWidth = ((GOLD_GUI_WINDOW*) d2_FramePool.d2_Windows)[d2_CurrentWindowId].width / 2;
	io_FormatTextBuffer(personName, (int) "%1N3", (int) *(unsigned short*) *items);
	labelWidth = halfWidth + halfWidth;
	d2_ShowCenteredText((int) personName, halfWidth, 8, labelWidth, 0x55);
	d2_ShowCenteredText(
		(int) txt_TextTable.txt_TextEntries[TXT_SUBFORM_NAME_PAIR_SEPARATOR],
		halfWidth,
		0x20,
		labelWidth,
		0x55
	);
	io_FormatTextBuffer(personName, (int) "%1N3", (int) *(unsigned short*) items[14]);
	d2_ShowCenteredText((int) personName, halfWidth, 0x38, labelWidth, 0x55);
	if (itemCount > 0) {
		cardY = d2_NAME_PAIR_FIRST_CARD_Y;
		itemPosition = items + 5;
		remaining = itemCount;
		do {
			itemPosition[-1] = d2_NAME_PAIR_CARD_X;
			*itemPosition = cardY;
			d2_DrawPersonCard(d2_NAME_PAIR_CARD_X, cardY, d2_CurrentWindowId, 0x56, itemPosition - 5, 1);
			d2_CreateRightAlignedText(
				(int) txt_TextTable.txt_TextEntries[TXT_SUBFORM_NAME_PAIR_RIGHT + itemPosition[6]],
				d2_NAME_PAIR_LABEL_X,
				cardY + d2_NAME_PAIR_LABEL_Y_OFFSET,
				d2_NAME_PAIR_LABEL_WIDTH,
				0x55
			);
			cardY += d2_NAME_PAIR_ROW_SPACING;
			itemPosition += 14;
		} while (--remaining);
	}
	d2_EnableDialogItems(itemCount, (char*) items);
	((GOLD_GUI_WINDOW*) d2_FramePool.d2_Windows)[d2_CurrentWindowId].scroll = savedScrollLimit;
	((GOLD_GUI_WINDOW*) d2_FramePool.d2_Windows)[d2_CurrentWindowId].step = d2_NAME_PAIR_ROW_SPACING;
	return 1;
}

/* ADDRESS: GOLD 0x005c06a0 */
/* ADDRESS: GOLDDE 0x005c0550 */
int d2_PopulateSubformListB(int dialog, int selectedForm, int textForm, unsigned int itemCount, int items)
{
	int savedScrollLimit;
	int y;
	int* itemPosition;
	unsigned int remaining;

	if (itemCount == 0) {
		return 0;
	}

	savedScrollLimit = d2_ClearAndScrollSubform(dialog, selectedForm, textForm);

	d2_ShowCenteredText(
		(int) txt_TextTable.txt_TextEntries[TXT_PERSON_SUBFORM_TITLE],
		(int) ((GOLD_GUI_WINDOW*) d2_FramePool.d2_Windows)[d2_CurrentWindowId].width / 2,
		8,
		((int) ((GOLD_GUI_WINDOW*) d2_FramePool.d2_Windows)[d2_CurrentWindowId].width / 2) * 2,
		0x55
	);

	if (itemCount > 0) {
		y = d2_PERSON_SUBFORM_FIRST_CARD_Y;
		itemPosition = (int*) (items + 0x14);
		remaining = itemCount;

		do {
			itemPosition[-1] = d2_PERSON_SUBFORM_CARD_X;
			*itemPosition = y;
			d2_DrawPersonCard(d2_PERSON_SUBFORM_CARD_X, y, d2_CurrentWindowId, 0x56, itemPosition - 5, 1);
			d2_CreateRightAlignedText(
				(int) txt_TextTable.txt_TextEntries[TXT_PERSON_SUBFORM_RIGHT + itemPosition[6]],
				d2_PERSON_SUBFORM_LABEL_X,
				y + d2_PERSON_SUBFORM_LABEL_Y_OFFSET,
				d2_PERSON_SUBFORM_LABEL_WIDTH,
				0x55
			);
			y += d2_PERSON_SUBFORM_ROW_SPACING;
			itemPosition += 0xe;
		} while (--remaining);
	}

	d2_EnableDialogItems(itemCount, (char*) items);

	((GOLD_GUI_WINDOW*) d2_FramePool.d2_Windows)[d2_CurrentWindowId].scroll = savedScrollLimit;
	((GOLD_GUI_WINDOW*) d2_FramePool.d2_Windows)[d2_CurrentWindowId].step = d2_PERSON_SUBFORM_ROW_SPACING;

	return 1;
}

/* ADDRESS: GOLDDE 0x005c0650 */
/* ADDRESS: GOLD 0x005c07a0 */
int d2_LayoutScrolledItemDialog(int dialogId, int formId, int altFormId, unsigned int n, D2_SUBFORM_ITEM* items)
{
	int y;
	char buf[0x200];
	int half;
	unsigned int i;

	if (n == 0) {
		return 0;
	}
	y = d2_ClearAndScrollSubform(dialogId, formId, altFormId);
	half = ((GOLD_GUI_WINDOW*) d2_FramePool.d2_Windows)[d2_CurrentWindowId].width / 2;
	io_FormatTextBuffer(buf, 0x16a7, items[0].x34 + 0x253);
	d2_ShowCenteredText((int) buf, half, 8, half * 2, 0x55);
	for (i = 0; i < n; i++) {
		items[i].x10 = 0x4b;
		items[i].x14 = i * 0x70 + 0x28;
		d2_DrawPersonCard(0x4b, i * 0x70 + 0x28, d2_CurrentWindowId, 0x56, (int*) &items[i], 1);
		d2_CreateRightAlignedText(
			(int) txt_TextTable.txt_TextEntries[5800 + items[i].x2c],
			0x14a,
			i * 0x70 + 0x28 + 0x1e,
			200,
			0x55
		);
	}
	d2_EnableDialogItems(n, (char*) items);
	((GOLD_GUI_WINDOW*) d2_FramePool.d2_Windows)[d2_CurrentWindowId].scroll = y;
	((GOLD_GUI_WINDOW*) d2_FramePool.d2_Windows)[d2_CurrentWindowId].step = 0x70;
	return 1;
}
#endif

/* --- d2_LayoutOfficeCandidateList.c --- */
/* SIZE 0x3cc */

typedef struct {
	char pad0[0x10];
	int x10;
	int x14;
	char pad18[0x1c];
	int x34;
} DLG_33_Item;
/* SIZE 0x38 */

/* ADDRESS: GOLDDETL 0x005ae560 */
/* ADDRESS: GOLDDE 0x005c0790 */
int d2_LayoutOfficeCandidateList(int dialog, int selectedForm, int alternateForm, unsigned int n, DLG_33_Item* items)
{
	int y;
	int half;
	int pos;
	int cat;
	unsigned int i;

	if (n == 0) {
		return 0;
	}
	y = d2_ClearAndScrollSubform(dialog, selectedForm, alternateForm);
	half = (((D2_GUI_WINDOW*) ((char*) ((Win_1015f40*) d2_FramePool.d2_Windows) + (d2_CurrentWindowId) *D2_WINDOW_SIZE))
				->width) /
		   2;
	d2_ShowCenteredText(((int) txt_TextTable.txt_TextEntries[TXT_OFFICE_TITLE]), half, 8, half * 2, 0x55);
	pos = 0x28;
	cat = 0x28;
	for (i = 0; i < n; i++) {
		if (items[i].x34 != cat) {
			cat = items[i].x34;
			d2_ShowCenteredText(
				(int) (&txt_TextTable.txt_TextEntries[TXT_OFFICE_NAMES])[cat],
				half,
				pos,
				half * 2,
				0x55
			);
			pos += 0x19;
		}
		items[i].x10 = 0x4b;
		items[i].x14 = pos;
		d2_DrawPersonCard(0x4b, pos, d2_CurrentWindowId, 0x56, (int*) &items[i], 1);
		pos += 0x70;
	}
	d2_EnableDialogItems(n, (char*) items);
#if defined(REBREW_GOLD)
	((GOLD_GUI_WINDOW*) d2_FramePool.d2_Windows)[d2_CurrentWindowId].scroll = y;
	((GOLD_GUI_WINDOW*) d2_FramePool.d2_Windows)[d2_CurrentWindowId].step = 0x70;
#else
	*(int*) &((D2_WIN*) ((Win_1015f40*) d2_FramePool.d2_Windows))[d2_CurrentWindowId].pad3c[0x21c] = y;
	*(int*) &((D2_WIN*) ((Win_1015f40*) d2_FramePool.d2_Windows))[d2_CurrentWindowId].pad3c[0x238] = 0x70;
#endif
	return 1;
}

/* --- d2_ClearTabGroups.c --- */
/* SIZE 0x14 */
typedef struct {
	int bild;
	unsigned int count;
	int element;
	/* Both functions read their arguments through views of their own. */
	int (*create)();
	int (*present)();
} TabRec_5ccca0;

extern TabRec_5ccca0 d2_SelectionDialogTabs[8];

/* ADDRESS: GOLD 0x005c0a00 */
/* ADDRESS: GOLDTL 0x005ccbe0 */
/* ADDRESS: GOLDDETL 0x005ae670 */
/* ADDRESS: GOLDDE 0x005c08b0 */
void d2_ClearTabGroups(void)
{
	int tab_group_address;

	for (tab_group_address = ((int) &d2_SelectionDialogTabs + 0x8);
		 tab_group_address < ((int) &d2_SelectionDialogTabs + 0xa8);
		 tab_group_address += 0x14) {
		*(int*) (tab_group_address - 4) = 0;
		*(int*) tab_group_address = 0;
	}
}

/* --- d2_UpdateMatchAttitudeBars.c --- */
/* SIZE 0x38 */
typedef struct {
	unsigned short* who;
	int f4;
	int h;
	int pad[11];
} Match;

/* ADDRESS: GOLDDETL 0x005ae690 */
/* ADDRESS: GOLDDE 0x005c08d0 */
void d2_UpdateMatchAttitudeBars(unsigned short* self, unsigned int n, Match* arr)
{
	unsigned int i;
	unsigned short* other;

	if (self != 0 && *self != 0xffff && n > 0) {
		for (i = 0; i < n; i++, arr++) {
			other = arr->who;
			if (other != 0 && *other != 0xffff && arr->h != -1) {
				if ((((char*) self)[2] == 6 || ((char*) self)[2] == 7) &&
					(((char*) other)[2] == 6 || ((char*) other)[2] == 7)) {
					d2_SetElementValue(arr->h, 0, 100, 0);
				}
				else {
					d2_SetElementValue(arr->h, 0, 100, (int) gm_CalcEntityFavor(*self, *other, 1));
				}
			}
		}
	}
}

/* --- d2_ShowTabbedSelectionDialog.c --- */
extern unsigned int d2_SelectionDialogActiveTab;

/* Private layout views inferred from native accesses; they allocate no
 * storage and are visible only to this translation unit. */

/* SIZE 0x38 */
typedef struct {
	void* ent;
	int key1;
	int key2;
	char pad0c[0x2c];
} SelRow_5ccca0;

int d2_AddWindowTextButton(int offsetX, int offsetY, int resourceId, int text, int windowId);
#if defined(REBREW_GOLD)
#define D2_TAB_WIN_IDLE(w)                                                                                             \
	(*(int*) ((char*) &((GuiWin*) ((GOLD_GUI_WINDOW*) (&d2_FramePool.d2_Windows)))[(w)] + 0x250) == 0)
#else
#define D2_TAB_WIN_IDLE(w) (*(int*) &((D2_WIN*) ((GOLD_GUI_WINDOW*) (&d2_FramePool.d2_Windows)))[(w)].pad3c[0x224] == 0)
#endif

/* ADDRESS: GOLDTL 0x005ccca0 */
/* ADDRESS: GOLDDETL 0x005ae730 */
/* ADDRESS: GOLDDE 0x005c0970 */
int d2_ShowTabbedSelectionDialog(void* ent, char* name, int tab, int callback)
{
	SelRow_5ccca0 rows[16];
	void* cur;
	int h;
	int i;
	int n;
	int old;

	int y;
	int step;
	int rem;
	int state;
	int result;
	unsigned int time0;
	int sel;
	int win;

	sel = 0;
	time0 = gm_GameTicks;
	d2_ClearTabGroups();
	if (tab > -1 && tab < 8) {
		d2_SelectionDialogActiveTab = tab;
	}
	if (d2_SelectionDialogActiveTab >= 8) {
		d2_SelectionDialogActiveTab = 0;
	}
	for (i = 0; i < 8; i++) {
		d2_SelectionDialogTabs[i].count = d2_SelectionDialogTabs[i].create(
			(char*) &((ENTITY_RECORD*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[gm_LocalPlayerSlot],
			0,
			rows,
			ent
		);
	}
	if (d2_SelectionDialogTabs[d2_SelectionDialogActiveTab].count == 0) {
		d2_SelectionDialogActiveTab = 8;
		for (i = 0; i < 8; i++) {
			if (d2_SelectionDialogTabs[i].count != 0) {
				d2_SelectionDialogActiveTab = i;
				break;
			}
		}
	}
	h = d2_LoadForm(0, 0, "special\\amt3");
	d2_CenterDialogWindows(h);
	d2_SetForm(h, 2);
	win = d2_CurrentWindowId;
	d2_SetForm(h, 1);
	io_AppendText((name));
	d2_SetForm(h, 4);
#if defined(REBREW_GOLD)
	rem = ((GuiWin*) ((GOLD_GUI_WINDOW*) d2_FramePool.d2_Windows))[d2_CurrentWindowId].height - 0x107;
#else
	rem = ((D2_WIN*) ((Win_1015f40*) d2_FramePool.d2_Windows))[d2_CurrentWindowId].height - 0x107;
#endif
	step = rem / 7;
	rem = rem % 7;
	y = 0;
	for (i = 0; i < 8;) {
#if defined(REBREW_GOLD)
		d2_SelectionDialogTabs[i].element = d2_AddWindowTextButton(
			(((GuiWin*) ((GOLD_GUI_WINDOW*) d2_FramePool.d2_Windows))[d2_CurrentWindowId].width - 0xb9) / 2,
			y,
			0xbf,
			*(int*) ((int) &txt_TextTable.txt_TextEntries[5768] + d2_SelectionDialogTabs[i].bild * 4),
			d2_CurrentWindowId
		);
#else
		d2_SelectionDialogTabs[i].element = d2_AddWindowTextButton(
			(((D2_WIN*) ((Win_1015f40*) d2_FramePool.d2_Windows))[d2_CurrentWindowId].width - 0xb9) / 2,
			y,
			0xbf,
			*(int*) ((int) &txt_TextTable.txt_TextEntries[5768] + d2_SelectionDialogTabs[i].bild * 4),
			d2_CurrentWindowId
		);
#endif
		d2_SetElementWidth(d2_SelectionDialogTabs[i].element, 0xb9);
		i++;
		y += 0x21 + step + (--rem >= 0);
	}
	if (d2_SelectionDialogActiveTab < 8) {
		d2_SetForm(h, 2);
		d2_SelectionDialogTabs[d2_SelectionDialogActiveTab].count =
			d2_SelectionDialogTabs[d2_SelectionDialogActiveTab].create(
				(char*) &((ENTITY_RECORD*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[gm_LocalPlayerSlot],
				0x10,
				rows,
				ent
			);
		d2_SelectionDialogTabs[d2_SelectionDialogActiveTab]
			.present(h, 2, 3, d2_SelectionDialogTabs[d2_SelectionDialogActiveTab].count, rows);
	}
	d2_MouseInputTables.d2_DialogButtonAction = -1;
	state = 3;
	cur = (char*) &((ENTITY_RECORD*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[gm_LocalPlayerSlot];
	do {
		if (state == 3) {
			old = -1;
			if (d2_SelectionDialogActiveTab >= 8) {
				d2_SelectionDialogActiveTab = 0;
			}
			else {
				old = d2_SelectionDialogTabs[d2_SelectionDialogActiveTab].count;
			}
			for (i = 0; i < 8; i++) {
				d2_SelectionDialogTabs[i].count = d2_SelectionDialogTabs[i].create(
					(char*) &((ENTITY_RECORD*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[gm_LocalPlayerSlot],
					0,
					rows,
					ent
				);
			}
			if (d2_SelectionDialogTabs[d2_SelectionDialogActiveTab].count == 0) {
				d2_SelectionDialogActiveTab = 8;
				for (i = 0; i < 8; i++) {
					if (d2_SelectionDialogTabs[i].count != 0) {
						d2_SelectionDialogActiveTab = i;
						break;
					}
				}
			}
			for (i = 0; i < 8; i++) {
				d2_SetElementEnabled(d2_SelectionDialogTabs[i].element, d2_SelectionDialogTabs[i].count > 0);
#if defined(REBREW_GOLD)
				d2_GuiElementTable[d2_SelectionDialogTabs[i].element].f28 = i == d2_SelectionDialogActiveTab;
#else
				*(int*) ((char*) &((D2_CONTROL_TL*) d2_GuiElementTable)[d2_SelectionDialogTabs[i].element] + 0x38) =
					i == d2_SelectionDialogActiveTab;
#endif
			}
			if (d2_SelectionDialogActiveTab < 8) {
				n = d2_SelectionDialogTabs[d2_SelectionDialogActiveTab].create(
					(char*) &((ENTITY_RECORD*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[gm_LocalPlayerSlot],
					0x10,
					rows,
					ent
				);
				d2_SelectionDialogTabs[d2_SelectionDialogActiveTab].count = n;
				if (n != old) {
					d2_SelectionDialogTabs[d2_SelectionDialogActiveTab].present(h, 2, 3, n, rows);
				}
				else {
					d2_SelectionDialogTabs[d2_SelectionDialogActiveTab].present(h, 2, -1, n, rows);
				}
				d2_UpdateMatchAttitudeBars(
					(unsigned short*) cur,
					d2_SelectionDialogTabs[d2_SelectionDialogActiveTab].count,
					(Match*) rows
				);
			}
			else {
				d2_ClearAndScrollSubform(h, 2, 3);
				cur = (char*) &((ENTITY_RECORD*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[gm_LocalPlayerSlot];
			}
		}
		else if (state == 1) {
			i = d2_SelectionDialogTabs[sel].create(
				(char*) &((ENTITY_RECORD*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[gm_LocalPlayerSlot],
				0,
				0,
				ent
			);
			d2_SelectionDialogTabs[sel].count = i;
			if (i != 0) {
#if defined(REBREW_GOLD)
				d2_GuiElementTable[d2_SelectionDialogTabs[d2_SelectionDialogActiveTab].element].f28 = 0;
				d2_SelectionDialogActiveTab = sel;
				d2_GuiElementTable[d2_SelectionDialogTabs[sel].element].f28 = 1;
#else
				*(int*) ((char*) &(
							 (D2_CONTROL_TL*) d2_GuiElementTable
						 )[d2_SelectionDialogTabs[d2_SelectionDialogActiveTab].element] +
						 0x38) = 0;
				d2_SelectionDialogActiveTab = sel;
				*(int*) ((char*) &((D2_CONTROL_TL*) d2_GuiElementTable)[d2_SelectionDialogTabs[sel].element] + 0x38) =
					1;
#endif
				n = d2_SelectionDialogTabs[d2_SelectionDialogActiveTab].create(
					(char*) &((ENTITY_RECORD*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[gm_LocalPlayerSlot],
					0x10,
					rows,
					ent
				);
				d2_SelectionDialogTabs[d2_SelectionDialogActiveTab].count = n;
				d2_SelectionDialogTabs[d2_SelectionDialogActiveTab].present(h, 2, 3, n, rows);
			}
			else {
				d2_SetElementEnabled(d2_SelectionDialogTabs[sel].element, 0);
			}
		}
		else if (state == 4) {
			d2_UpdateMatchAttitudeBars(
				(unsigned short*) cur,
				d2_SelectionDialogTabs[d2_SelectionDialogActiveTab].count,
				(Match*) rows
			);
		}
		else if (state == 2) {
			time0 = 0;
		}
		result = 0;
		state = 0;
		if ((*(int*) ((char*) &io_MouseTable.io_ActiveCursorX + 0x20)) != 0) {
			d2_DialogCloseRequested = 1;
		}
		else if ((*(int*) ((char*) &io_MouseTable.io_ActiveCursorX + 0x28)) != 0) {
			if (cur == (void*) ((char*) &(
						   (ENTITY_RECORD*) ((char*) spiel_ActorSlots.gm_EntitySlotTable)
					   )[gm_LocalPlayerSlot])) {
				result = 0;
				cur = 0;
				for (i = 0; i < d2_SelectionDialogTabs[d2_SelectionDialogActiveTab].count; i++) {
					if (rows[i].key2 == d2_CurrentElementId) {
						if (i > -1 && i < d2_SelectionDialogTabs[d2_SelectionDialogActiveTab].count) {
							if (rows[i].ent != 0 && *(unsigned short*) rows[i].ent != 0xffff) {
								state = 4;
								cur = rows[i].ent;
							}
						}
						break;
					}
				}
				goto after;
			}
			goto hit;
		}
		else {
			if (cur != (void*) ((char*) &(
						   (ENTITY_RECORD*) ((char*) spiel_ActorSlots.gm_EntitySlotTable)
					   )[gm_LocalPlayerSlot])) {
				state = 4;
				cur = (char*) &((ENTITY_RECORD*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[gm_LocalPlayerSlot];
			}
			else {
				goto hit;
			}
		}
		goto after;
	hit:
		if (d2_MouseInputTables.d2_DialogButtonAction != -1) {
			for (i = 0; i < 8; i++) {
				if (d2_SelectionDialogTabs[i].element == d2_CurrentElementId) {
					state = 1;
					sel = i;
					goto after;
				}
			}
			for (i = 0; i < d2_SelectionDialogTabs[d2_SelectionDialogActiveTab].count; i++) {
				if (rows[i].key1 == d2_CurrentElementId) {
					state = 2;
					sel = i;
					if (callback == 0) {
						result = (int) rows[i].ent;
						d2_DialogCloseRequested = 1;
					}
					else {
						d2_SetFormVisibility(h, 0);
						if (((int (*)(void*, int)) callback)(rows[i].ent, 0) != 0) {
							result = (int) rows[i].ent;
						}
						else {
							result = 0;
						}
						d2_SetFormVisibility(h, 1);
					}
				}
			}
		}
		else if (time0 <= (unsigned int) gm_GameTicks && D2_TAB_WIN_IDLE(win)) {
			state = 3;
			time0 = gm_GameTicks + 0xd8;
		}
	after:
		if (main_RunFrameLoop((int) d2_ShowTabbedSelectionDialog, 0x657c7) == 0) {
			break;
		}
	} while (1);
	d2_DestroyForm(h);
	return result;
}

int d2_CollectHighFavorEntities(char*, int, char*, int);
unsigned int d2_CollectHostilePersonList(char*, int, char*, unsigned char*);
int d2_CollectDuelOrPruegelCandidates(int*, unsigned, int*, int);
int d2_CollectPromotionPeers(char*, unsigned int, char*, int);
#if defined(REBREW_GOLD)
int d2_LayoutAlternatePersonCandidates(int, int, int, unsigned int, D2_SUBFORM_ITEM*);
int d2_PopulateSubformListA(int, int, int, unsigned int, int*);
int d2_PopulateSubformListB(int, int, int, unsigned int, int);
int d2_LayoutScrolledItemDialog(int, int, int, unsigned int, D2_SUBFORM_ITEM*);
#endif

/* ADDRESS: GOLDTL 0x006ac8a8 */
/* ADDRESS: GOLDDETL 0x00656400 */
/* ADDRESS: GOLD 0x0062d148 */
/* ADDRESS: GOLDDE 0x0062d148 */
TabRec_5ccca0 d2_SelectionDialogTabs[8] = {
	{0, 0, -1, d2_CollectDynastyCandidates, d2_LayoutDynastyCandidateList},
	{1, 0, -1, d2_CollectHighFavorEntities, d2_LayoutFavorCandidateList},
#if defined(REBREW_GOLD)
	{2, 0, -1, (int (*)()) d2_CollectHostilePersonList, d2_LayoutGeliebteCandidateList},
	{3, 0, -1, d2_CollectAction6fCandidates, d2_LayoutAlternatePersonCandidates},
	{4, 0, -1, d2_CollectAction2cCandidates, d2_PopulateSubformListA},
	{5, 0, -1, d2_CollectDuelOrPruegelCandidates, d2_PopulateSubformListB},
	{6, 0, -1, (int (*)()) d2_CollectOfficePeers, d2_LayoutScrolledItemDialog},
#else
	{2, 0, -1, (int (*)()) d2_CollectHostilePersonList, d2_LayoutDialogItemGrid},
	{3, 0, -1, d2_CollectAction6fCandidates, d2_LayoutGeliebteCandidateList},
	{4, 0, -1, d2_CollectAction2cCandidates, d2_LayoutTrialCandidateList},
	{5, 0, -1, d2_CollectDuelOrPruegelCandidates, d2_LayoutDuelOrPruegelCandidates},
	{6, 0, -1, (int (*)()) d2_CollectOfficePeers, d2_LayoutOfficePeerList},
#endif
	{7, 0, -1, d2_CollectPromotionPeers, d2_LayoutOfficeCandidateList},
};

/* --- d2_OpenTargetPicker.c --- */
int d2_AddElementToWindow(D2_COORD, D2_COORD, int, int);
void d2_SetOverlayAnimation(int, int);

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
	d2_SetForm((int) dlg, 2);
	if (titleTextId) {
		io_AppendText((char*) (titleTextId));
	}
	else {
		io_AppendText((char*) (0xa1));
	}
	d2_SetForm((int) dlg, 3);
	id = d2_GetWindowListItem(dlg, 3, io_AppendText((char*) (0x1687)));
	d2_SetForm((int) dlg, 1);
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
			((D2_GUI_CONTROL*) d2_GuiElementTable)[e].value_05c = 1;
			((D2_GUI_CONTROL*) d2_GuiElementTable)[e].flags_1d0 = 3;
		}
		e = btn[i];
		((D2_GUI_CONTROL*) d2_GuiElementTable)[e].font = 0x55;
		d2_ShowCenteredText(
			*(int*) (((char*) &txt_TextTable.txt_TextEntries[4786]) + order[i] * 4),
			((D2_GUI_CONTROL*) d2_GuiElementTable)[e].x - ((D2_GUI_WINDOW*) d2_CurrentWindow)->x + 0x20,
			((D2_GUI_CONTROL*) d2_GuiElementTable)[e].y - ((D2_GUI_WINDOW*) d2_CurrentWindow)->y - 0x19,
			200,
			0x55
		);
		i++;
	} while (i < 9);
	result = 0;
	d2_SetOverlayAnimation(0, 0);
	d2_MouseInputTables.d2_DialogButtonAction = -1;
	do {
		if (!amt_HasOccupiedOfficeType7()) {
			((D2_GUI_CONTROL*) d2_GuiElementTable)[btn[8]].value_05c = 0;
			((D2_GUI_CONTROL*) d2_GuiElementTable)[btn[8]].flags_1d0 = 0;
		}
		else {
			((D2_GUI_CONTROL*) d2_GuiElementTable)[btn[8]].value_05c = 1;
			((D2_GUI_CONTROL*) d2_GuiElementTable)[btn[8]].flags_1d0 = 3;
		}
		result = 0;
		if ((*(int*) ((char*) &io_MouseTable.io_ActiveCursorX + 0x20))) {
			d2_DialogCloseRequested = 1;
		}
		else if (d2_MouseInputTables.d2_DialogButtonAction != -1) {
			for (i = 0; i < 9; i++) {
				if (btn[i] == d2_CurrentElementId) {
					if (i > -1 && i < 9) {
						d2_SetFormVisibility(dlg, 0);
						result = (int) d2_RunOfficeListDialog(order[i], (int) query, titleTextId, 0, callback);
						d2_SetFormVisibility(dlg, 1);
						goto check;
					}
					break;
				}
			}
			if (d2_CurrentElementId == id) {
				d2_SetFormVisibility(dlg, 0);
				result = d2_ShowTabbedSelectionDialog(query, (char*) titleTextId, -1, (int) callback);
				d2_SetFormVisibility(dlg, 1);
			check:
				if (result && callback == 0 && (*(unsigned char*) (query + 0x14) & 4) == 0) {
					d2_DialogCloseRequested = 1;
				}
			}
		}
	} while (main_RunFrameLoop((int) d2_OpenTargetPicker, 0x657c7) != 0);
	d2_DestroyForm(dlg);
	return result;
}

/* --- d2_RunAmtCandidatesDialog.c --- */
#if defined(REBREW_GOLD)
#include "Develop/DieGildeAddOn/game/entity.h"
#define CANDIDATE_SLOTS ((char*) spiel_ActorSlots.gm_EntitySlotTable)
#else
#define CANDIDATE_SLOTS ((char*) (&spiel_ActorSlots.gm_EntitySlotTable))
#endif

void d2_ShowAmtInfo(int, int);

typedef struct {
	int candidateEntity;
	int infoElementId;
	int selectionElementId;
	int text;
	int pad10;
	int pad14;
	int pad18;
	int text1;
	int text2;
	int text3;
	int text4;
	int pad2c;
	int pad30;
	int pad34;
} D2_AMT_CANDIDATE_REC;

/* ADDRESS: GOLD 0x005c1650 */
/* ADDRESS: GOLDTL 0x005cd810 */
/* ADDRESS: GOLDDETL 0x005af2a0 */
/* ADDRESS: GOLDDE 0x005c1500 */
void d2_RunAmtCandidatesDialog(int office)
{
	char officeSlots[0x90];
	char group7Slots[0x90];
	D2_AMT_CANDIDATE_REC candidates[8];
	short* selectedEntity;
	int hasSelection;
	int formId;
	char* candidateEntity;
	char* gridFocus;
	float health;
	int candidateCount;
	int refreshGrid;
	int i;
	int candidateId;
	HE_ACTION_RECORD* action;
	D2_AMT_CANDIDATE_REC* candidate;

	candidateCount = 0;
	selectedEntity = 0;
	formId = d2_LoadForm(0, 0, "special\\amt2");
	d2_CenterDialogWindows(formId);
	hasSelection = 0;
	refreshGrid = 1;
	for (;;) {
		if (refreshGrid) {
			d2_SetForm(formId, 2);
			io_AppendText(str_dollar_C);
			if (hasSelection) {
				io_AppendText((char*) (0xa0), (unsigned short) *selectedEntity);
			}
			else {
				io_AppendText("$Z$[%s$]", office + 0x12b2);
			}
			d2_SetForm(formId, 3);
			io_AppendText(str_dollar_C);
			d2_SetForm(formId, 1);
			d2_ClearWindowChildren(d2_CurrentWindowId, 1);
			for (i = 0; i < 8; i++) {
				candidates[i].candidateEntity = 0;
				candidates[i].infoElementId = -1;
				candidates[i].text = 0;
			}
			if (((0 < office) && (office < 7)) || (office == 8)) {
				candidateCount = amt_FindOfficeSlotsByKind(office, 6, (OFFICE_SLOT*) officeSlots);
				for (i = 0; i < candidateCount; i++) {
					candidates[i].candidateEntity =
						(int) gm_LookupEntityRecordById(*(int*) (officeSlots + i * 0x18 + 4));
					candidates[i].text = *(unsigned char*) (officeSlots + i * 0x18 + 8);
				}
			}
			else if (office == 7) {
				candidateCount = amt_CollectOfficeGroup7(0, 6, group7Slots);
				for (i = 0; i < candidateCount; i++) {
					candidates[i].candidateEntity =
						(int) gm_LookupEntityRecordById(*(int*) (group7Slots + i * 0x18 + 4));
					candidates[i].text = *(unsigned char*) (group7Slots + i * 0x18 + 8);
				}
			}
			else {
				return;
			}
			if (!candidateCount) {
				return;
			}
			for (i = 0; i < candidateCount; i++) {
				candidate = &candidates[i];
				candidateEntity = (char*) candidate->candidateEntity;
				if (!candidateEntity) {
					continue;
				}
				candidate->text1 = candidateEntity[0xc] ? 0x6c9 : 0x6ca;
				candidate->text2 = 0;
				if ((*(unsigned char*) (CANDIDATE_SLOTS + gm_LocalPlayerSlot * 0x21c + 9) !=
					 *(unsigned char*) (candidateEntity + 9)) &&
					(*(unsigned int*) (candidateEntity + 0x1c8) & 0x800000)) {
					action = (void*) he_StartHandlungSearch(1, 0, 0x6f);
					while (action) {
						if ((action->f_ac.s32 == *(int*) (gm_LocalPlayerSlot * 0x21c +
														  ((char*) spiel_ActorSlots.gm_EntitySlotTable + 0x4))) &&
							(*(int*) (candidateEntity + 4) == action->f_b0)) {
							candidate->text2 = 0x6cc;
							break;
						}
						action = (void*) he_fn_Handlung();
					}
				}
				candidateId = *(int*) (candidateEntity + 4);
				candidate->text3 = 0;
				if (CountMatchingStraftatEntries(candidateId, gm_LocalPlayerSlot) > 0) {
					candidate->text3 = 0x6cd;
				}
				else {
					action = (void*) he_StartHandlungSearch(1, 0, 0x18);
					while (action) {
						if ((action->house == gm_LocalPlayerSlot) &&
							(*(int*) (candidateEntity + 4) == action->f_c4.s32)) {
							candidate->text3 = 0x6ce;
							break;
						}
						action = (void*) he_fn_Handlung();
					}
				}
				candidate->text4 = 0;
				action = (void*) he_StartHandlungSearch(1, 0, 0x45);
				while (action) {
					if ((action->f_ac.s32 ==
						 *(int*) (gm_LocalPlayerSlot * 0x21c + ((char*) spiel_ActorSlots.gm_EntitySlotTable + 0x4))) &&
						(*(int*) (candidateEntity + 4) == action->f_b0)) {
						candidate->text4 = 0x6cb;
						goto check4;
					}
					action = (void*) he_fn_Handlung();
				}
			check4:
				if (!candidate->text4) {
					health = gm_GetEntityHealth(candidateEntity);
					if (health < 100.0f) {
						candidate->text4 = 0x6d2;
					}
					else if (health < 350.0f) {
						candidate->text4 = 0x6d1;
					}
					else if (health < 650.0f) {
						candidate->text4 = 0x6d0;
					}
					else {
						candidate->text4 = 0x6cf;
					}
				}
			}
			if (office && (office != 7)) {
				gridFocus = (char*) selectedEntity;
				if (!gridFocus) {
					gridFocus = (gm_LocalPlayerSlot * 0x21c + CANDIDATE_SLOTS);
				}
				d2_DrawOfficeCandidateGrid(
					d2_CurrentWindowId,
					office,
					0,
					candidateCount,
					(D2_PERSON_CARD_ITEM*) candidates,
					(short*) gridFocus
				);
			}
			else {
				gridFocus = (char*) selectedEntity;
				if (!gridFocus) {
					gridFocus = (gm_LocalPlayerSlot * 0x21c + CANDIDATE_SLOTS);
				}
				d2_DrawPersonCardGrid(
					d2_CurrentWindowId,
					office,
					0,
					candidateCount,
					(D2_PERSON_CARD_ITEM*) candidates,
					(int) gridFocus
				);
			}
			for (i = 0; i < candidateCount; i++) {
				d2_SetElementEnabled(candidates[i].infoElementId, 1);
				if (candidates[i].selectionElementId != -1) {
					d2_SetElementEnabled(candidates[i].selectionElementId, 1);
				}
			}
			refreshGrid = 0;
		}
		if ((*(int*) ((char*) &io_MouseTable.io_ActiveCursorX + 0x20))) {
			d2_DialogCloseRequested = 1;
		}
		else {
			if ((*(int*) ((char*) &io_MouseTable.io_ActiveCursorX + 0x28))) {
				if (!hasSelection) {
					selectedEntity = 0;
					for (i = 0; i < candidateCount; i++) {
						if (candidates[i].selectionElementId == d2_CurrentElementId) {
							goto found2;
						}
					}
					goto loopend;
				found2:
					if ((i > -1) && (i < candidateCount)) {
						candidateEntity = (char*) candidates[i].candidateEntity;
						if (candidateEntity) {
							selectedEntity = 0;
							refreshGrid = 1;
							if (*(unsigned short*) candidateEntity != 0xffff) {
								selectedEntity = (short*) candidateEntity;
								hasSelection = 1;
							}
						}
					}
					goto loopend;
				}
			}
			else if (hasSelection) {
				hasSelection = 0;
				selectedEntity = 0;
				refreshGrid = 1;
				goto loopend;
			}
			if ((*(int*) ((char*) &io_MouseTable.io_ActiveCursorX + 0x18)) &&
				(d2_MouseInputTables.d2_DialogButtonAction != -1)) {
				for (i = 0; i < candidateCount; i++) {
					if (candidates[i].infoElementId == d2_CurrentElementId) {
						goto found1;
					}
				}
				goto setagain1;
			found1:
				if ((i > -1) && (i < candidateCount)) {
					candidateEntity = (char*) candidates[i].candidateEntity;
					if (!candidateEntity || (*(unsigned short*) candidateEntity == 0xffff)) {
						selectedEntity = 0;
						hasSelection = 0;
					}
					d2_SetFormVisibility(formId, 0);
					d2_ShowAmtInfo(candidates[i].text, (int) candidateEntity);
					d2_SetFormVisibility(formId, 1);
				}
			setagain1:
				refreshGrid = 1;
			}
		}
	loopend:
		if (!main_RunFrameLoop((int) d2_RunAmtCandidatesDialog, 0x657c7)) {
			d2_DestroyForm(formId);
			return;
		}
	}
}

/* --- d2_ShowAmtInfo.c --- */

/* ADDRESS: GOLDDETL 0x005af820 */
/* ADDRESS: GOLDDE 0x005c1a80 */
void d2_ShowAmtInfo(int k, int unused)
{
	int h;

	h = d2_LoadForm(0, 0, "special\\amtinfo");
	d2_CenterDialogWindows(h);
	d2_SetForm(h, 2);
	io_AppendText("$Z$[ %s $]$A$Z", k + 0x253);
	d2_SetForm(h, 1);
	io_AppendText((char*) (k * 2 + 0x134b));
	io_AppendText((char*) (k * 2 + 0x134c));
	d2_MouseInputTables.d2_DialogButtonAction = -1;
	do {
		if ((*(int*) ((char*) &io_MouseTable.io_ActiveCursorX + 0x20)) != 0) {
			d2_DialogCloseRequested = 1;
		}
	} while (main_RunFrameLoop((int) d2_ShowAmtInfo, 0x657c7) != 0);
	d2_DestroyForm(h);
}

/* --- d2_RunAmtCandidatesMenu.c --- */

void d2_RunAmtCandidatesDialog(int office);

/* ADDRESS: GOLDDETL 0x005af8c0 */
/* ADDRESS: GOLD 0x005c1c70 */
/* ADDRESS: GOLDDE 0x005c1b20 */
void d2_RunAmtCandidatesMenu(void)
{
	d2_RunAmtChamberMenu((void*) d2_RunAmtCandidatesDialog, (int) txt_TextTable.txt_TextEntries[140], 1);
	d3_EndCameraAndUiMode();
}

/* --- d2_RunAmtChamberMenu.c --- */

/* ADDRESS: GOLDTL 0x005cde50 */
/* ADDRESS: GOLDDETL 0x005af8e0 */
/* ADDRESS: GOLDDE 0x005c1b40 */
void d2_RunAmtChamberMenu(void* cb, int textId, int enableFirst)
{
	int btn[14];
	int dlg;
	int i;
	int sel;
	int id;

	btn[7] = 8;
	btn[8] = 6;
	btn[9] = 4;
	btn[10] = 5;
	btn[11] = 1;
	btn[12] = 2;
	btn[13] = 3;
	dlg = d2_LoadForm(0, 0, "special\\amt1");
	d2_CenterDialogWindows(dlg);
	d2_SetForm((int) dlg, 2);
	if (textId) {
		io_AppendText((char*) (textId));
	}
	else {
		io_AppendText((char*) (0xa2));
	}
	d2_SetForm((int) dlg, 1);
	btn[0] = d2_AddElementToWindow(0x10f, 0x25, 0x599, d2_CurrentWindowId);
	btn[1] = d2_AddElementToWindow(0x10f, 0x93, 0x58d, d2_CurrentWindowId);
	btn[2] = d2_AddElementToWindow(0x69, 0xab, 0x590, d2_CurrentWindowId);
	btn[3] = d2_AddElementToWindow(0x1b5, 0xab, 0x58c, d2_CurrentWindowId);
	btn[4] = d2_AddElementToWindow(0x45, 0x125, 0x58a, d2_CurrentWindowId);
	btn[5] = d2_AddElementToWindow(0x10f, 0x125, 0x58f, d2_CurrentWindowId);
	btn[6] = d2_AddElementToWindow(0x1d9, 0x125, 0x58b, d2_CurrentWindowId);
	for (i = 0; i < 7; i++) {
		if (i != 0 || enableFirst != 0) {
			id = btn[i];
#if defined(REBREW_GOLD)
			d2_GuiElementTable[id].f4c = 1;
			d2_GuiElementTable[id].flags = 3;
#else
			*(int*) (((char*) &((D2_CONTROL_TL*) d2_GuiElementTable)[id].value_05c)) = 1;
			*(int*) (((char*) &((D2_CONTROL_TL*) d2_GuiElementTable)[id].flags_1d0)) = 3;
#endif
		}
		id = btn[i];
#if defined(REBREW_GOLD)
		d2_GuiElementTable[id].font = 0x55;
		d2_ShowCenteredText(
			((int*) &txt_TextTable.txt_TextEntries[4786])[btn[i + 7]],
			d2_GuiElementTable[id].x - *(short*) (d2_CurrentWindow + 4) + 0x20,
			d2_GuiElementTable[id].y - *(short*) (d2_CurrentWindow + 6) - 0x19,
			200,
			0x55
		);
#else
		*(int*) (((char*) &((D2_CONTROL_TL*) d2_GuiElementTable)[id].font)) = 0x55;
		d2_ShowCenteredText(
			*(int*) ((int) &txt_TextTable.txt_TextEntries[4786] + btn[i + 7] * 4),
			*(int*) (((char*) &((D2_CONTROL_TL*) d2_GuiElementTable)[id].x)) - *(int*) (d2_CurrentWindow + 4) + 0x20,
			*(int*) (((char*) &((D2_CONTROL_TL*) d2_GuiElementTable)[id].y)) - *(int*) (d2_CurrentWindow + 8) - 0x19,
			200,
			0x55
		);
#endif
	}
	d2_SetOverlayAnimation(0, 0);
	d2_MouseInputTables.d2_DialogButtonAction = -1;
	do {
		if ((*(int*) ((char*) &io_MouseTable.io_ActiveCursorX + 0x20))) {
			d2_DialogCloseRequested = 1;
		}
		if (d2_MouseInputTables.d2_DialogButtonAction != -1) {
			sel = -1;
			for (i = 0; i < 7; i++) {
				if (btn[i] == d2_CurrentElementId) {
					sel = i;
					break;
				}
			}
			if (cb != 0 && sel > -1 && sel < 7) {
				d2_SetFormVisibility(dlg, 0);
				((void (*)(int)) cb)(btn[sel + 7]);
				d2_SetFormVisibility(dlg, 1);
			}
		}
	} while (main_RunFrameLoop((int) d2_RunAmtChamberMenu, 0x657c7) != 0);
	d2_DestroyForm(dlg);
}

/* --- d2_OpenTagesordnungDialog.c --- */

void d2_RunAmtChamberMenu(void*, int, int);

/* ADDRESS: GOLDDETL 0x005afb80 */
/* ADDRESS: GOLD 0x005c1f40 */
/* ADDRESS: GOLDDE 0x005c1df0 */
void d2_OpenTagesordnungDialog(void)
{
	d2_RunAmtChamberMenu((void*) d2_RunTagesordnungDialog, (int) txt_TextTable.txt_TextEntries[5020], 1);
	d3_EndCameraAndUiMode();
}

/* --- d2_RunTagesordnungDialog.c --- */
#if defined(REBREW_GOLD)

/* ADDRESS: GOLD 0x005c1f60 */
/* ADDRESS: GOLDDE 0x005c1e10 */
void d2_RunTagesordnungDialog(int officeKind, int unused, int level)
{
	char rec[0x90];
	ENTITY_SLOT* s;
	ENTITY_SLOT* otherEntity;
	unsigned short* h;
	unsigned short* pick[4];
	int dialog;
	int officeTextId;
	int officeMask;
	int n;
	int i;
	int any;
	int j;
	int k;
	int found;
	int w;

	n = amt_FindOfficeSlotsByKind(officeKind, 6, (OFFICE_SLOT*) rec);
	if (n <= 0) {
		return;
	}
	dialog = d2_LoadForm(0, 0, "special\\tagesordnung");
	d2_CenterDialogWindows(dialog);
	d2_SetForm(dialog, 2);
	w = d2_CurrentWindowId;
	d2_SetForm(dialog, 4);
	d2_AddWindowScrollButtons(0xffffffff, 0xffffffff, d2_CurrentWindowId, w, 0x767);
	d2_SetForm(dialog, 3);
	w = d2_CurrentWindowId;
	d2_SetForm(dialog, 5);
	d2_AddWindowScrollButtons(0xffffffff, 0xffffffff, d2_CurrentWindowId, w, 0x767);
	d2_SetForm(dialog, 1);
	io_AppendText((char*) (officeKind + 0x13a3));
	d2_SetForm(dialog, 2);
	io_AppendText((char*) (0x139e));
	found = 0;
	for (i = 0; i < n; i++) {
		if (rec[i * 0x18 + 0x10] == 2) {
			s = gm_LookupEntityRecordById(*(int*) (rec + i * 0x18 + 4));
			otherEntity = gm_LookupEntityRecordById(*(int*) (rec + i * 0x18 + 0x14));
			if (s != 0 && otherEntity != 0) {
				found |= 1;
				if (s->gender.c == 0) {
					officeTextId = *(unsigned char*) (rec + i * 0x18 + 8) + 0x253;
				}
				else {
					officeTextId = *(unsigned char*) (rec + i * 0x18 + 8) + 0x27b;
				}
				io_AppendText((char*) (0x139f), otherEntity->entity_index.u16, s->entity_index.u16, officeTextId);
			}
		}
	}
	if (found == 0) {
		io_AppendText((char*) (0x139d));
	}
	d2_SetForm(dialog, 3);
	if (officeKind < 8) {
		io_AppendText((char*) (0x13a0));
		any = 0;
		for (j = 0; j < n; j++) {
			if (rec[j * 0x18 + 0x10] == 3) {
				found = 0;
				any |= 1;
				io_AppendText((char*) (0x13a1), *(unsigned char*) (rec + j * 0x18 + 8) + 0x253);
				k = 0;
				h = (unsigned short*) ((char*) spiel_ActorSlots.gm_EntitySlotTable);
				do {
					if (k >= 4) {
						break;
					}
					if (*(unsigned char*) ((char*) h + 0x168) == *(unsigned char*) (rec + j * 0x18 + 8)) {
						found |= 1;
						io_AppendText((char*) ((int) "$A$Z%1N2"), *h);
						k += 1;
					}
					h = (unsigned short*) ((char*) h + 0x21c);
				} while ((int) h < (int) ((DYNAMIC_ENTITY_SAVE_ENTRY(*)[16])(&spiel_ActorSlots.g_entity_base)));
				if (found == 0) {
					io_AppendText((char*) (0x139d));
				}
			}
		}
	}
	else {
		k = amt_GetSpecialOfficeId();
		officeMask = 0;
		pick[0] = 0;
		pick[1] = 0;
		pick[2] = 0;
		pick[3] = 0;
		if (k != 0) {
			if (k == 0x24) {
				officeMask = 0x8000;
			}
			else if (k != 0x25) {
				officeMask = 0x4000;
			}
			else {
				officeMask = 0x10000;
			}
		}
		i = 0;
		h = (unsigned short*) ((char*) spiel_ActorSlots.gm_EntitySlotTable);
		do {
			if ((int) h >= (int) ((DYNAMIC_ENTITY_SAVE_ENTRY(*)[16])(&spiel_ActorSlots.g_entity_base))) {
				break;
			}
			if ((*(unsigned int*) ((char*) h + 0x1cc) & officeMask) != 0) {
				pick[i] = h;
				i += 1;
			}
			h = (unsigned short*) ((char*) h + 0x21c);
		} while (i < 4);
		any = i;
		io_AppendText((char*) (0x13a2));
		if (k != 0) {
			io_AppendText((char*) (0x13a3), k + 0x253);
			for (j = 0; j < i; j++) {
				if (j == 0) {
					io_AppendText((char*) ((int) "$2A$Z%1N2"), *pick[0]);
				}
				else {
					io_AppendText((char*) ((int) "$A$Z%1N2"), *pick[j]);
				}
			}
		}
	}
	if (any == 0) {
		io_AppendText((char*) (0x139d));
	}
	do {
		if (*&(*(int*) ((char*) &io_MouseTable.io_ActiveCursorX + 0x20)) != 0) {
			*&d2_DialogCloseRequested = 1;
		}
	} while (main_RunFrameLoop((int) d2_OpenTagesordnungDialog, 0x657c7) != 0);
	d2_DestroyForm(dialog);
}
#else

/* ADDRESS: GOLDTL 0x005ce110 */
/* ADDRESS: GOLDDETL 0x005afba0 */
void d2_RunTagesordnungDialog(int officeKind, int unusedParam, int level)
{
	char rec[0x90];
	ENTITY_SLOT* s;
	ENTITY_SLOT* otherEntity;
	unsigned short* h;
	unsigned short* pick[4];
	int dialog;
	int titleIdOrMask;
	int n;
	int i;
	int any;
	int j;
	int k;
	int found;
	int w;

	n = amt_FindOfficeSlotsByKind(officeKind, 6, (OFFICE_SLOT*) rec);
	if (n <= 0) {
		return;
	}
	dialog = d2_LoadForm(0, 0, "special\\tagesordnung");
	d2_CenterDialogWindows(dialog);
	d2_SetForm(dialog, 2);
	w = d2_CurrentWindowId;
	d2_SetForm(dialog, 4);
	d2_AddWindowScrollButtons(0xffffffff, 0xffffffff, d2_CurrentWindowId, w, 0x767);
	d2_SetForm(dialog, 3);
	w = d2_CurrentWindowId;
	d2_SetForm(dialog, 5);
	d2_AddWindowScrollButtons(0xffffffff, 0xffffffff, d2_CurrentWindowId, w, 0x767);
	d2_SetForm(dialog, 1);
	io_AppendText((char*) (officeKind + 0x13a3));
	d2_SetForm(dialog, 2);
	io_AppendText((char*) (0x139e));
	found = 0;
	for (i = 0; i < n; i++) {
		if (rec[i * 0x18 + 0x10] == 2) {
			s = gm_LookupEntityRecordById(*(int*) (rec + i * 0x18 + 4));
			otherEntity = gm_LookupEntityRecordById(*(int*) (rec + i * 0x18 + 0x14));
			if (s != 0 && otherEntity != 0) {
				found |= 1;
				if (s->gender.c == 0) {
					titleIdOrMask = *(unsigned char*) (rec + i * 0x18 + 8) + 0x253;
				}
				else {
					titleIdOrMask = *(unsigned char*) (rec + i * 0x18 + 8) + 0x27b;
				}
				io_AppendText((char*) (0x139f), otherEntity->entity_index.u16, s->entity_index.u16, titleIdOrMask);
			}
		}
	}
	if (found == 0) {
		io_AppendText((char*) (0x139d));
	}
	d2_SetForm(dialog, 3);
	if (officeKind < 8) {
		io_AppendText((char*) (0x13a0));
		any = 0;
		for (j = 0; j < n; j++) {
			if (rec[j * 0x18 + 0x10] == 3) {
				found = 0;
				any |= 1;
				io_AppendText((char*) (0x13a1), *(unsigned char*) (rec + j * 0x18 + 8) + 0x253);
				k = 0;
				h = (unsigned short*) ((char*) spiel_ActorSlots.gm_EntitySlotTable);
				do {
					if (k >= 4) {
						break;
					}
					if (*(unsigned char*) ((char*) h + 0x168) == *(unsigned char*) (rec + j * 0x18 + 8)) {
						found |= 1;
						io_AppendText((char*) ((int) "$A$Z%1N2"), *h);
						k += 1;
					}
					h = (unsigned short*) ((char*) h + 0x21c);
				} while ((int) h < (int) ((DYNAMIC_ENTITY_SAVE_ENTRY(*)[16])(&spiel_ActorSlots.g_entity_base)));
				if (found == 0) {
					io_AppendText((char*) (0x139d));
				}
			}
		}
	}
	else {
		k = amt_GetSpecialOfficeId();
		titleIdOrMask = 0;
		pick[0] = 0;
		pick[1] = 0;
		pick[2] = 0;
		pick[3] = 0;
		if (k != 0) {
			if (k == 0x24) {
				titleIdOrMask = 0x8000;
			}
			else if (k != 0x25) {
				titleIdOrMask = 0x4000;
			}
			else {
				titleIdOrMask = 0x10000;
			}
		}
		i = 0;
		h = (unsigned short*) ((char*) spiel_ActorSlots.gm_EntitySlotTable);
		do {
			if ((int) h >= (int) ((DYNAMIC_ENTITY_SAVE_ENTRY(*)[16])(&spiel_ActorSlots.g_entity_base))) {
				break;
			}
			if ((*(unsigned int*) ((char*) h + 0x1cc) & titleIdOrMask) != 0) {
				pick[i] = h;
				i += 1;
			}
			h = (unsigned short*) ((char*) h + 0x21c);
		} while (i < 4);
		any = i;
		io_AppendText((char*) (0x13a2));
		if (k != 0) {
			io_AppendText((char*) (0x13a3), k + 0x253);
			for (j = 0; j < i; j++) {
				if (j == 0) {
					io_AppendText((char*) ((int) "$2A$Z%1N2"), *pick[0]);
				}
				else {
					io_AppendText((char*) ((int) "$A$Z%1N2"), *pick[j]);
				}
			}
		}
	}
	if (any == 0) {
		io_AppendText((char*) (0x139d));
	}
	do {
		if (*&(*(int*) ((char*) &io_MouseTable.io_ActiveCursorX + 0x20)) != 0) {
			*&d2_DialogCloseRequested = 1;
		}
	} while (main_RunFrameLoop((int) d2_OpenTagesordnungDialog, 0x657c7) != 0);
	d2_DestroyForm(dialog);
}
#endif

/* --- d2_RunGesetzbuchDialog.c --- */
typedef struct {
	char f0;
	unsigned char kind;
	char pad2[0x16];
	int text;
	char pad1c[8];
} DLG_44_Law;
/* SIZE 0x24 */

typedef struct {
	char pad0[0x228];
	int left;
	int right;
} Book;
/* SIZE 0x230 */

Book* d2_OpenJournalBook(char*, char*, int, char*, char*);
void gm_FormatLawName(char*, int);
void d2_UpdatePagedPanel(Book*);
void d3_CloseBookPagerDialog(Book*);

/* ADDRESS: GOLDDETL 0x005afef0 */
/* ADDRESS: GOLDDE 0x005c2160 */
void d2_RunGesetzbuchDialog(int cmd)
{
	int base;
	int first;
	int split;
	int col;
	DLG_44_Law law;
	int items[12];
	char buf[0x200];
	Book* w;
	int last;
	int title;
	int i;
	int n;
	int sel;

	switch (cmd) {
	case 0x111:
		w = d2_OpenJournalBook("ob_GESETZBUCH_STRAFRECHT", "Buch", 2, "Buch\\Gesetzbuch", "Buch\\Gesetzbuch");
		first = 0x11;
		last = 0x1d;
		base = 0x1452;
		title = 0x13f8;
		split = 6;
		break;
	case 0x112:
		w = d2_OpenJournalBook("ob_GESETZBUCH_STEUERN", "Buch", 2, "Buch\\Gesetzbuch", "Buch\\Gesetzbuch");
		first = 9;
		last = 0x11;
		base = 0x142a;
		title = 0x13f7;
		split = 4;
		break;
	case 0x113:
		w = d2_OpenJournalBook("ob_GESETZBUCH_VERFASSUNG", "Buch", 2, "Buch\\Gesetzbuch", "Buch\\Gesetzbuch");
		first = 0;
		last = 9;
		base = 0x13fd;
		title = 0x13f6;
		split = 5;
		break;
	default:
		return;
	}
	d2_SetForm(w->left, 1);
	io_AppendText((char*) (title));
	d2_SetForm(w->left, 2);
	col = w->left;
	for (i = first, n = 0; i < last; i++, n++) {
		if (n == split) {
			d2_SetForm(w->right, 2);
			col = w->right;
		}
		gm_FormatLawName(buf, i);
		items[n] = d2_GetWindowListItem(col, 2, io_AppendText("%it$1>%s$N$0>", buf));
	}
	d2_SetForm(w->left, 3);
	io_AppendText((char*) (0x1a38), 1);
	d2_SetForm(w->right, 3);
	io_AppendText((char*) (0x1a38), 2);
	d2_MouseInputTables.d2_DialogButtonAction = -1;
	do {
		if (d2_MouseInputTables.d2_DialogButtonAction != -1) {
			sel = -1;
			for (i = 0; i < 12; i++) {
				if (items[i] == d2_CurrentElementId) {
					sel = i;
					break;
				}
			}
			if (sel != -1) {
				gm_GetLawEntry(sel + first, &law);
				switch (law.kind) {
				case 0:
					d2_RunGesetzbuchInfoDialog(base + sel * 5, law.text);
					break;
				case 1:
					d2_RunGesetzbuchInfoDialog(base + sel * 5, law.text + 0x13dd);
					break;
				case 2:
					d2_RunGesetzbuchInfoDialog(base + sel * 5, law.text + 0x13e6);
					break;
				case 3:
					d2_RunGesetzbuchInfoDialog(base + sel * 5, law.text + 0x13ec);
					break;
				}
			}
		}
		d2_UpdatePagedPanel(w);
		if ((*(int*) ((char*) &io_MouseTable.io_ActiveCursorX + 0x20)) != 0) {
			d2_DialogCloseRequested = 1;
		}
	} while (main_RunFrameLoop((int) d2_RunGesetzbuchDialog, 0x677c7) != 0);
	d3_CloseBookPagerDialog(w);
	d3_EndCameraAndUiMode();
}

/* --- d2_RunGesetzbuchInfoDialog.c --- */

/* ADDRESS: GOLDDETL 0x005b01a0 */
/* ADDRESS: GOLDDE 0x005c2410 */
void d2_RunGesetzbuchInfoDialog(int textId, int value)
{
	int h;

	h = d2_LoadForm(0, 0, "Gesetze\\Gesetzbuch_Info");
	d2_CenterDialogWindows(h);
	d2_SetForm(h, 1);
	io_AppendText((char*) (textId + 1), textId, value);
	d2_SetForm(h, 2);
	io_AppendText((char*) (textId + 2));
	do {
		if ((*(int*) ((char*) &io_MouseTable.io_ActiveCursorX + 0x20)) != 0) {
			d2_DialogCloseRequested = 1;
		}
	} while (main_RunFrameLoop((int) d2_RunGesetzbuchInfoDialog, 0x677c7) != 0);
	d2_DestroyForm(h);
}

#if !defined(REBREW_GOLD)
/* --- d2_ShowApplicationError.c --- */

void d2_ShowApplicationError(char* text)
{
	int h;

	h = d2_LoadForm(0, 0, "Gesetze\\Antrag_Fehler");
	d2_CenterDialogWindows(h);
	d2_SetForm(h, 1);
	if (text != 0) {
		io_AppendText(text);
	}
	else {
		io_AppendText("$CEingabefehler: Quick and Dirty .....");
	}
	do {
		if ((*(int*) ((char*) &io_MouseTable.io_ActiveCursorX + 0x20)) != 0) {
			d2_DialogCloseRequested = 1;
		}
	} while (main_RunFrameLoop((int) d2_ShowApplicationError, 0x677c7) != 0);
	d2_DestroyForm(h);
}
#endif

/* --- d2_InitProdSettingControls.c --- */
/*
 * Native operand map (0x005ce800):
 *   arg1 int id; arg2 int* out; arg3 int* value; arg4 int* slots;
 *   arg5 unsigned char* type; arg6 int text; arg7..arg10 16-byte config
 *   passed by value; arg11 int* handle; arg12 object pointer.
 *   Callers 0x5cefa0, 0x5cf000, 0x5cf320 push twelve dwords.
 */

typedef struct Ce800Config {
	unsigned int flags;
	int pad4;
	int pad8;
	int padc;
} Ce800Config;

typedef struct D2_PROD_OPTION_SOURCE {
	char pad00[0x38];
	float value38;
} D2_PROD_OPTION_SOURCE;

int d2_GetWindowListItem(int k, int i, int j);

/* ADDRESS: GOLDTL 0x005ce800 */
/* ADDRESS: GOLDDETL 0x005b0220 */
/* ADDRESS: GOLD 0x005c25e0 */
/* ADDRESS: GOLDDE 0x005c2490 */
void d2_InitProdSettingControls(
	int id,
	int* out,
	int* value,
	int* slots,
	unsigned char* type,
	int text,
	Ce800Config cfg,
	int* handle,
	int source
)
{
	unsigned char* entry;
	int bit;
	int element;
	int item;
	float f;

	d2_SetForm(id, 1);
	io_AppendText("$C");
	io_AppendText((char*) (0x1949));
	d2_SetForm(id, 2);
	io_AppendText("$C$A");

	bit = cfg.flags & 1;
	item = io_AppendText((char*) (0x194f), D2_ACTION_CONFIRM, text, bit + 0x1951);
	element = d2_GetWindowListItem(id, 2, item);
	slots[0] = element;
	d2_SetElementValue(element, bit);
	slots[1] = -1;
	slots[2] = -1;
	slots[3] = -1;

	entry = (unsigned char*) (((char*) gm_QueryBaseRegistry.lpGebaeudePROT) + *type + *type * 0x24c);
	if (*entry != 5) {
		bit = (cfg.flags & 2) >> 1;
		item = io_AppendText((char*) (0x1954), D2_ACTION_CONFIRM, text, bit + 0x1955);
		element = d2_GetWindowListItem(id, 2, item);
		slots[1] = element;
		d2_SetElementValue(element, bit);

		bit = (cfg.flags & 4) >> 2;
		item = io_AppendText((char*) (0x1957), D2_ACTION_CONFIRM, text, bit + 0x1958);
		element = d2_GetWindowListItem(id, 2, item);
		slots[2] = element;
		d2_SetElementValue(element, bit);

		bit = (cfg.flags & 8) >> 3;
		item = io_AppendText((char*) (0x195a), D2_ACTION_CONFIRM, text, bit + 0x195b);
		element = d2_GetWindowListItem(id, 2, item);
		slots[3] = element;
		d2_SetElementValue(element, bit);
	}

	element = d2_GetWindowListItem(id, 2, io_AppendText((char*) (0x1953), text, gm_ActiveTownIndex));
	*out = element;
	d2_SetElementValue(element, 1000, 9000, *value);

	if (*entry != 5 && source != 0) {
		io_AppendText((char*) (0x42c2));
		element = d2_AddWindowValueGauge(100, 300, 200, 50, 150, 123, 0x1002, d2_CurrentWindowId);
		*handle = element;
		f = ((D2_PROD_OPTION_SOURCE*) source)->value38;
		d2_SetElementValue(element, 50, 150, (int) (f * 100.0f));
		return;
	}
	*handle = -1;
}

/* --- d2_ShowMeisterbriefPendingDialog.c --- */
/* ADDRESS: GOLD 0x5c27f0 */

/* ADDRESS: GOLDDETL 0x005b0430 */
/* ADDRESS: GOLD 0x005c27f0 */
/* ADDRESS: GOLDDE 0x005c26a0 */
void d2_ShowMeisterbriefPendingDialog(void)
{
	int h;

	h = d2_LoadForm(0, 0, "berufe\\_meisterbrief_1");
	d2_SetForm(h, 0);
	d2_InitWindowBounds(d2_CurrentWindowId);
	d2_CenterDialogWindows(h);
	d2_SetOverlayAnimation(0, 0);
	d2_SetForm(h, 1);
	io_AppendText((char*) 0x1949);
	io_AppendText((char*) 0x194e);
	do {
		if ((*(int*) ((char*) &io_MouseTable.io_ActiveCursorX + 0x20)) != 0) {
			d2_DialogCloseRequested = 1;
		}
	} while (main_RunFrameLoop((int) d2_ShowMeisterbriefPendingDialog, 0x677c7) != 0);
	d2_DestroyForm(h);
}

/* --- d2_ShowMeisterbriefDialog.c --- */
/* ADDRESS: GOLD 0x5c2880 */

/* ADDRESS: GOLDDETL 0x005b04c0 */
/* ADDRESS: GOLD 0x005c2880 */
/* ADDRESS: GOLDDE 0x005c2730 */
void d2_ShowMeisterbriefDialog(void)
{
	int h;

	h = d2_LoadForm(0, 0, "berufe\\_meisterbrief_1");
	d2_SetForm(h, 0);
	d2_InitWindowBounds(d2_CurrentWindowId);
	d2_CenterDialogWindows(h);
	d2_SetOverlayAnimation(0, 0);
	d2_SetForm(h, 1);
	io_AppendText((char*) 0x195e);
	do {
		if ((*(int*) ((char*) &io_MouseTable.io_ActiveCursorX + 0x20)) != 0) {
			d2_DialogCloseRequested = 1;
		}
	} while (main_RunFrameLoop((int) d2_ShowMeisterbriefDialog, 0x677c7) != 0);
	d2_DestroyForm(h);
}

/* --- d2_ConfirmMeisterbrief.c --- */

#pragma intrinsic(memset)

/* SIZE 0xe */

typedef struct {
	int x0;
	unsigned char type;
	char pad5[3];
	int x8;
	int xc;
	char pad10[0x18];
	pos14_7f4c00 name;
	unsigned char x36;
	char pad37[0x21];
	unsigned char x58;
	char pad59[3];
	int x5c;
	int x60;
	char pad64[0x94];
} DLG_50_Packet;
/* SIZE 0xf8 */

typedef struct {
	int x0;
	int x4;
	char pad8[0x214];
} DLG_50_Player;
/* SIZE 0x21c */

typedef struct {
	char pad0[0x223];
	unsigned char x223;
	char pad224[0x29];
} DLG_50_Shop;
/* SIZE 0x24d */

int gm_CheckEntityType(unsigned char*);
void cm_SendCopyEntityData(void*);
int d2_ShowModalMessageBox(char*, int);

/* ADDRESS: GOLDDETL 0x005b0540 */
/* ADDRESS: GOLDDE 0x005c27b0 */
void d2_ConfirmMeisterbrief(unsigned char* obj, int mode)
{
	int btn2;
	int btn1;
	DLG_50_Packet pkt;
	char buf[0x200];
	int dlg;
	int s;
	char* p;

	btn2 = -1;
	dlg = d2_LoadForm(0, 0, "berufe\\_meisterbrief_1");
	d2_SetForm(dlg, 0);
	d2_InitWindowBounds(d2_CurrentWindowId);
	d2_CenterDialogWindows(dlg);
	d2_SetOverlayAnimation(0, 0);
	d2_SetForm((int) dlg, 1);
	switch (mode) {
	case 0x20:
		s = io_AppendText((char*) (0x1938));
		btn1 = d2_GetWindowListItem(dlg, 1, s);
		btn2 = d2_GetWindowListItem(dlg, 1, s + 1);
		break;
	case 0x10:
		io_AppendText((char*) (0x1949));
		io_AppendText((char*) (0x194b));
		btn1 = d2_GetWindowListItem(dlg, 1, io_AppendText((char*) (0x194d)));
		break;
	default:
		d2_DestroyForm(dlg);
		return;
	}
	do {
		if ((*(int*) ((char*) &io_MouseTable.io_ActiveCursorX + 0x20)) != 0) {
			d2_DialogCloseRequested = 1;
		}
		else if (d2_MouseInputTables.d2_DialogButtonAction != -1) {
			if (d2_CurrentElementId == btn1) {
				for (p = (void*) he_StartHandlungSearch(2, 0, 7, 3, *(int*) (obj + 1)); p != 0;
					 p = (void*) he_fn_Handlung()) {
					if (p[0xac] == 0) {
						break;
					}
				}
				if (p == 0) {
					memset(&pkt, 0, sizeof(pkt));
					pkt.type = 7;
					pkt.x8 =
						(*&((ENTITY_RECORD_VIEW*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[gm_LocalPlayerSlot]
							   .entity_id);
					pkt.xc = *(int*) (obj + 1);
					pkt.x36 = 1;
					pkt.name = (*&gm_ClockTimestampNow);
					pkt.x5c = 1;
					if (gm_CheckEntityType(obj) != 0) {
						pkt.x60 = -1;
					}
					else {
						pkt.x60 = *(int*) (sv_SelectedBuilding + 2);
					}
					pkt.x58 = 0;
					cm_SendCopyEntityData(&pkt);
					io_FormatTextBuffer(
						buf,
						0x1939,
						((BUILDING_PROTOTYPE*) gm_QueryBaseRegistry.lpGebaeudePROT)[obj[0]].worker_kind[0] + 0x130
					);
					d2_ResetSelectionAndInput();
					d2_ShowModalMessageBox(buf, 0);
				}
				d2_DialogCloseRequested = 1;
			}
			else if (d2_CurrentElementId == btn2) {
				d2_DialogCloseRequested = 1;
			}
		}
	} while (main_RunFrameLoop((int) d2_ConfirmMeisterbrief, 0x677c7) != 0);
	d2_DestroyForm(dlg);
}

/* --- d2_PopulateProdSettingBars.c --- */
#if defined(REBREW_GOLD)

typedef struct {
	char pad0[0x28];
	int x28;
	char pad2c[0x20];
	int x4c;
	char pad50[0x170];
	int x1c0;
	char pad1c4[0x124];
	char* x2e8;
} DLG_51_Ctl;
/* SIZE 0x2ec */

typedef struct {
	int id;
	unsigned char b4;
	unsigned char b5;
	char pad6[2];
} DLG_51_Entry;
/* SIZE 0x8 */

int d2_AddElementToWindow(short x, short y, int image, int window);
int d2_AddWindowValueGauge(int x, int y, int barLength, int value, int maxValue, int resourceId, int flags, int win_id);
/* ADDRESS: GOLD 0x005c2b60 */
/* ADDRESS: GOLDDE 0x005c2a10 */
void d2_PopulateProdSettingBars(int dlg, int* rawList, int* bars, int* icons)
{
	int i;
	int h;
	DLG_51_Entry* list;

	list = (DLG_51_Entry*) rawList;

	d2_SetForm((int) dlg, 1);
	io_AppendText((char*) ((int) "$C"));
	io_AppendText((char*) (0x1949));
	d2_SetForm((int) dlg, 2);
	io_AppendText((char*) ((int) "$C"));

	for (i = 0; i < 7; i++) {
		if (list[i].id != 0) {
			h = d2_AddElementToWindow(0xf, i * 0x30, list[i].id + 0xdf, d2_CurrentWindowId);
			((DLG_51_Ctl*) d2_GuiElementTable)[h].x1c0 = 3;
			((DLG_51_Ctl*) d2_GuiElementTable)[h].x2e8 = (char*) &((OBJECT_PROTOTYPE*) lpObjektePROT)[list[i].id];
			d2_SetElementEnabled(h, 1);
			((DLG_51_Ctl*) d2_GuiElementTable)[h].x4c = 1;
			((DLG_51_Ctl*) d2_GuiElementTable)[h].x28 = list[i].b5 == 0;
			icons[i] = h;
			bars[i] = d2_AddWindowValueGauge(0x64, i * 0x30 + 0xc, 0xc8, 0, 0x64, 0x7b, 0x802, d2_CurrentWindowId);
			d2_SetElementValue(bars[i], 0, 0x64, list[i].b4);
			d2_SetElementEnabled(bars[i], list[i].b5 == 0);
		}
		else {
			bars[i] = -1;
			icons[i] = -1;
		}
	}
}
#else

typedef struct {
	char pad0[0x38];
	int x38;
	char pad3c[0x20];
	int x5c;
	char pad60[0x170];
	int x1d0;
	char pad1d4[0x11c];
	char* x2f0;
} DLG_51_Ctl;
/* SIZE 0x2f4 */

typedef struct {
	int id;
	unsigned char b4;
	unsigned char b5;
	char pad6[2];
} DLG_51_Entry;
/* SIZE 0x8 */

typedef struct {
	char type;
	char pad1[64];
} Rec65;
/* SIZE 0x41 */

void d2_SetElementEnabled(int, int);
int d2_AddWindowValueGauge(int x, int y, int barLength, int value, int maxValue, int resourceId, int flags, int win);

/* ADDRESS: GOLDDETL 0x005b07a0 */
void d2_PopulateProdSettingBars(int dlg, int* rawList, int* bars, int* icons)
{
	int i;
	int h;
	DLG_51_Entry* list;

	list = (DLG_51_Entry*) rawList;

	d2_SetForm((int) dlg, 1);
	io_AppendText((char*) ((int) "$C"));
	io_AppendText((char*) (0x1949));
	d2_SetForm((int) dlg, 2);
	io_AppendText((char*) ((int) "$C"));
	for (i = 0; i < 7; i++) {
		if (list[i].id != 0) {
			h = d2_AddElementToWindow(0xf, i * 0x30, list[i].id + 0xdf, d2_CurrentWindowId);
#if defined(REBREW_GOLD)
			d2_GuiElementTable[h].flags = 3;
			*(char**) ((char*) &d2_GuiElementTable[h] + 0x2e8) =
				(char*) &((OBJECT_PROTOTYPE*) lpObjektePROT)[list[i].id].kind;
#else
			((D2_CONTROL_TL*) d2_GuiElementTable)[h].flags_1d0 = 3;
			((D2_CONTROL_TL*) d2_GuiElementTable)[h].associated_object =
				(char*) &((OBJECT_PROTOTYPE*) lpObjektePROT)[list[i].id].kind;
#endif
			d2_SetElementEnabled(h, 1);
#if defined(REBREW_GOLD)
			d2_GuiElementTable[h].f4c = 1;
			d2_GuiElementTable[h].f28 = list[i].b5 == 0;
#else
			((D2_CONTROL_TL*) d2_GuiElementTable)[h].value_05c = 1;
			((D2_CONTROL_TL*) d2_GuiElementTable)[h].value_038 = list[i].b5 == 0;
#endif
			icons[i] = h;
			bars[i] = d2_AddWindowValueGauge(0x64, i * 0x30 + 0xc, 0xc8, 0, 0x64, 0x7b, 0x802, d2_CurrentWindowId);
			d2_SetElementValue(bars[i], 0, 0x64, list[i].b4);
			d2_SetElementEnabled(bars[i], list[i].b5 == 0);
		}
		else {
			bars[i] = -1;
			icons[i] = -1;
		}
	}
}
#endif

/* --- d2_RunProdSettingsDialog.c --- */

extern int d2_ProdSettingsFocusMode;

typedef struct ProdSettingsConfig {
	unsigned int flags;
	int pad4;
	int pad8;
	int padc;
} ProdSettingsConfig;

int* hp_FindProdSetting(int a);
int* hp_AddProdSetting(int a);
void gm_AdjustProductionShare(int a, unsigned int b, unsigned int c);
void hp_SetProdSettingScale(int a, float v);
void d2_SetOverlayAnimation(int a, int b);
int gm_AmountToUnits(int a, unsigned char k);
int gm_ConvertUnitsToAmount(int a, unsigned char k);
void d2_CreateButtonRow(int a, int b, int* c, int d, int e, int f);
int d2_GetControlValue(int a);
void d2_SetElementEnabled(int a, int b);

/* ADDRESS: GOLDTL 0x005ceef0 */
/* ADDRESS: GOLDDETL 0x005b0910 */
/* ADDRESS: GOLDDE 0x005c2b90 */
void d2_RunProdSettingsDialog(int building, unsigned short* actor)
{
	int share_gauge_ids[7];
	int scale_gauge_id;
	int production_flag_control_ids[4];
	int budget_value;
	unsigned int budget_gauge_id;
	int share_lock_icon_ids[7];
	int button_ids_and_value_scratch[2];
	ProdSettingsConfig production_config;
	ProdSettingsConfig* actor_config;
	char previous_share_lock;
	int has_production_settings;
	char* share_lock_cursor;
	int share_index_or_flag_control_id;
	int share_index_or_control_id;
	unsigned int production_flag_index;
	unsigned char* share_value_cursor;
	int* production_settings;
	unsigned int dialog_form_id;
	int general_settings_button_id;
	int share_settings_button_id;
	unsigned int share_percent;
	int control_array_byte_offset;

	has_production_settings = 1;
	general_settings_button_id = -1;
	share_settings_button_id = -1;
	scale_gauge_id = -1;
	production_settings = hp_FindProdSetting(*(unsigned int*) ((char*) building + 1));
	memset(share_gauge_ids, -1, sizeof(share_gauge_ids));
	if (!production_settings) {
		production_settings = hp_AddProdSetting(building);
	}
	if (!production_settings) {
		d2_ProdSettingsFocusMode = 0;
		has_production_settings = 0;
	}
	else {
		hp_SyncProdSetting((char*) building);
	}
	dialog_form_id = d2_LoadForm(0, 0, "berufe\\_meisterbrief_2");
	d2_SetForm(dialog_form_id, 0);
	d2_InitWindowBounds(d2_CurrentWindowId);
	d2_CenterDialogWindows(dialog_form_id);
	d2_SetOverlayAnimation(0, 0);
	budget_value = gm_AmountToUnits(*(unsigned int*) ((char*) building + 0x39), gm_ActiveTownIndex);
	actor_config = (ProdSettingsConfig*) &actor[0xda];
	production_config = *actor_config;
	if (!d2_ProdSettingsFocusMode) {
		d2_InitProdSettingControls(
			dialog_form_id,
			&budget_gauge_id,
			&budget_value,
			production_flag_control_ids,
			(unsigned char*) building,
			*actor,
			*(Ce800Config*) actor_config,
			&scale_gauge_id,
			(int) production_settings
		);
	}
	else {
		d2_PopulateProdSettingBars(dialog_form_id, production_settings, share_gauge_ids, share_lock_icon_ids);
	}
	if (has_production_settings) {
		d2_SetForm(dialog_form_id, 3);
		d2_CreateButtonRow(
			d2_CurrentWindowId,
			0,
			&button_ids_and_value_scratch[0],
			2,
			(int) txt_TextTable.txt_TextEntries[3936],
			(int) txt_TextTable.txt_TextEntries[16725]
		);
		general_settings_button_id = button_ids_and_value_scratch[0];
		share_settings_button_id = button_ids_and_value_scratch[1];
	}
	d2_MouseInputTables.d2_DialogButtonAction = -1;
	for (;;) {
		if ((*(int*) ((char*) &io_MouseTable.io_ActiveCursorX + 0x20))) {
			d2_DialogCloseRequested = 1;
		}
		else if ((*(int*) ((char*) &io_MouseTable.io_ActiveCursorX + 0x10))) {
			if (d2_ProdSettingsFocusMode == 1) {
				share_index_or_control_id = 0;
				do {
					if (d2_CurrentElementId == share_gauge_ids[share_index_or_control_id]) {
						if (share_index_or_control_id < 7 && share_gauge_ids[share_index_or_control_id] != -1) {
							d2_MouseInputTables.d2_DialogButtonAction = -1;
							share_percent = d2_GetControlValue(share_gauge_ids[share_index_or_control_id]);
							gm_AdjustProductionShare(
								building,
								*(unsigned int*) ((char*) production_settings + share_index_or_control_id * 8),
								share_percent
							);
							share_index_or_control_id = 0;
							share_value_cursor = (unsigned char*) production_settings + 4;
							do {
								if (share_gauge_ids[share_index_or_control_id] != -1) {
									d2_SetElementValue(
										share_gauge_ids[share_index_or_control_id],
										0,
										100,
										*share_value_cursor
									);
								}
								share_index_or_control_id += 1;
								share_value_cursor += 8;
							} while (share_index_or_control_id < 7);
						}
						break;
					}
					share_index_or_control_id += 1;
				} while (share_index_or_control_id < 7);
			}
			else if (!d2_ProdSettingsFocusMode && scale_gauge_id != -1 && d2_CurrentElementId == scale_gauge_id) {
				button_ids_and_value_scratch[0] = d2_GetControlValue(scale_gauge_id);
				hp_SetProdSettingScale(building, (float) button_ids_and_value_scratch[0] * 0.01f);
			}
		}
		if ((*(int*) ((char*) &io_MouseTable.io_ActiveCursorX + 0x18)) && d2_CurrentElementId != -1) {
			share_lock_cursor = (char*) production_settings + 5;
			control_array_byte_offset = 0;
			do {
				share_index_or_control_id = *(int*) ((char*) share_lock_icon_ids + control_array_byte_offset);
				if (d2_CurrentElementId == share_index_or_control_id) {
					previous_share_lock = *share_lock_cursor;
					*share_lock_cursor = (previous_share_lock == 0);
#if defined(REBREW_GOLD)
					*(unsigned int*) &d2_GuiElementTable[share_index_or_control_id].f28 = (*share_lock_cursor == 0);
#else
					*(unsigned int*) &((D2_CONTROL_TL*) d2_GuiElementTable)[share_index_or_control_id].value_038 =
						(*share_lock_cursor == 0);
#endif
					d2_SetElementEnabled(
						*(unsigned int*) ((char*) share_gauge_ids + control_array_byte_offset),
						*share_lock_cursor == 0
					);
				}
				control_array_byte_offset += 4;
				share_lock_cursor += 8;
			} while (control_array_byte_offset < 0x1c);
		}
		share_index_or_control_id = d2_CurrentElementId;
		if (d2_MouseInputTables.d2_DialogButtonAction != -1) {
			if (d2_ProdSettingsFocusMode == 1) {
				if (share_index_or_control_id == general_settings_button_id) {
					d2_InitProdSettingControls(
						dialog_form_id,
						&budget_gauge_id,
						&budget_value,
						production_flag_control_ids,
						(unsigned char*) building,
						*actor,
						*(Ce800Config*) &production_config,
						&scale_gauge_id,
						(int) production_settings
					);
					d2_ProdSettingsFocusMode = 0;
					d2_CurrentElementId = -1;
				}
				else {
					share_index_or_flag_control_id = 0;
					do {
						if (share_index_or_control_id == share_gauge_ids[share_index_or_flag_control_id]) {
							if (share_index_or_flag_control_id < 7) {
								share_percent = d2_GetControlValue(share_gauge_ids[share_index_or_flag_control_id]);
								gm_AdjustProductionShare(
									building,
									*(unsigned int*) ((char*) production_settings + share_index_or_flag_control_id * 8),
									share_percent
								);
								share_index_or_control_id = 0;
								share_value_cursor = (unsigned char*) production_settings + 4;
								do {
									if (share_gauge_ids[share_index_or_control_id] != -1) {
										d2_SetElementValue(
											share_gauge_ids[share_index_or_control_id],
											0,
											100,
											*share_value_cursor
										);
									}
									share_index_or_control_id += 1;
									share_value_cursor += 8;
								} while (share_index_or_control_id < 7);
							}
							break;
						}
						share_index_or_flag_control_id += 1;
					} while (share_index_or_flag_control_id < 7);
				}
			}
			else if (!d2_ProdSettingsFocusMode) {
				budget_value = d2_GetControlValue(budget_gauge_id);
				if (d2_CurrentElementId == share_settings_button_id) {
					d2_PopulateProdSettingBars(
						dialog_form_id,
						production_settings,
						share_gauge_ids,
						share_lock_icon_ids
					);
					d2_ProdSettingsFocusMode = 1;
					d2_CurrentElementId = -1;
				}
				else {
					production_flag_index = 0;
					share_index_or_control_id = d2_CurrentElementId;
					do {
						if (share_index_or_control_id == -1) {
							break;
						}
						share_index_or_flag_control_id = production_flag_control_ids[production_flag_index];
						if (share_index_or_control_id == share_index_or_flag_control_id) {
							production_config = *(ProdSettingsConfig*) &actor[0xda];
							if (d2_GetControlValue(share_index_or_flag_control_id)) {
								switch (production_flag_index) {
								case 0:
									production_config.flags |= 1;
									break;
								case 1:
									production_config.flags |= 2;
									break;
								case 2:
									production_config.flags |= 4;
									break;
								case 3:
									production_config.flags |= 8;
									break;
								}
							}
							else {
								switch (production_flag_index) {
								case 0:
									production_config.flags &= ~1;
									break;
								case 1:
									production_config.flags &= ~2;
									break;
								case 2:
									production_config.flags &= ~4;
									break;
								case 3:
									production_config.flags &= ~8;
									break;
								}
							}
							cm_BeginPacketFieldDelta((char*) actor, *(unsigned int*) ((char*) actor + 4));
							cm_AppendPacketFieldDelta(
								4,
								1,
								(int) ((char*) actor + 0x1b4 - (*(int*) (&cm_AttrDeltaBase))),
								&production_config.flags
							);
							cm_RequestChangeAttribute();
							cm_BeginPacketFieldDelta((void*) building, *(unsigned int*) ((char*) building + 1));
							cm_AppendPacketFieldDelta(
								4,
								1,
								(int) ((char*) building + 0x99 - (*(int*) (&cm_AttrDeltaBase))),
								&production_config.flags
							);
							cm_RequestChangeAttribute();
							d2_InitProdSettingControls(
								dialog_form_id,
								&budget_gauge_id,
								&budget_value,
								production_flag_control_ids,
								(unsigned char*) building,
								*actor,
								*(Ce800Config*) &production_config,
								&scale_gauge_id,
								(int) production_settings
							);
							share_index_or_control_id = -1;
							d2_CurrentElementId = -1;
						}
						production_flag_index += 1;
					} while ((int) production_flag_index < 4);
				}
			}
		}
		if (!main_RunFrameLoop((int) d2_RunProdSettingsDialog, 0x677c7)) {
			if (!d2_ProdSettingsFocusMode) {
				budget_value = d2_GetControlValue(budget_gauge_id);
			}
			budget_value = gm_ConvertUnitsToAmount(budget_value, gm_ActiveTownIndex);
			cm_BeginPacketFieldDelta((void*) building, *(unsigned int*) ((char*) building + 1));
			cm_AppendPacketFieldDelta(
				4,
				1,
				(int) ((char*) building + 0x39 - (*(int*) (&cm_AttrDeltaBase))),
				&budget_value
			);
			cm_RequestChangeAttribute();
			button_ids_and_value_scratch[0] = budget_value - *(int*) ((char*) building + 0x39);
			cm_BeginPacketFieldDelta((char*) actor, *(unsigned int*) ((char*) actor + 4));
			cm_AppendPacketFieldValue(
				4,
				1,
				(int) ((char*) actor + 0x1b8 - (*(int*) (&cm_AttrDeltaBase))),
				&button_ids_and_value_scratch[0]
			);
			cm_RequestChangeAttribute();
			d2_DestroyForm(dialog_form_id);
			return;
		}
	}
}

/* --- d2_OpenMeisterbriefDialog.c --- */
typedef struct {
	char pad[0x21c];
} DLG_53_Player;
/* SIZE 0x21c */

typedef struct {
	unsigned char x0;
	char pad1[0x222];
	unsigned char lv[6];
	char pad229[0x24];
} DLG_53_Shop;
/* SIZE 0x24d */

void* gm_FindBuildingOwner(unsigned char*);

/* ADDRESS: GOLDDETL 0x005b0f80 */
/* ADDRESS: GOLDDE 0x005c3200 */
void d2_OpenMeisterbriefDialog(unsigned char* obj)
{
	DLG_53_Player* me;
	DLG_53_Shop* t;
	void* x;
	int mode;
	int lvl;
	int i;
	char* p;

	if (obj == 0 || gm_LocalPlayerSlot != *(unsigned short*) (obj + 0x27)) {
		return;
	}
	me = &((DLG_53_Player*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[gm_LocalPlayerSlot];
	t = &((DLG_53_Shop*) gm_QueryBaseRegistry.lpGebaeudePROT)[obj[0]];
	x = gm_FindBuildingOwner(obj);
	if (t->x0 == 5 || t->x0 == 9) {
		mode = 0x40;
	}
	else if (x != 0) {
		mode = 0x30;
	}
	else {
		mode = 0x20;
		lvl = gm_CheckStatLevel(gm_LocalPlayerSlot, gm_MapEntityStatRange(t->lv[0]));
		if (lvl != 0) {
			for (i = 0; i < 6; i++) {
				if (lvl == t->lv[i]) {
					x = me;
					mode = 0x10;
					break;
				}
			}
		}
	}
	for (p = (void*) he_StartHandlungSearch(2, 0, 7, 3, *(int*) (obj + 1)); p != 0; p = (void*) he_fn_Handlung()) {
		if (p[0xac] == 0) {
			mode = 0x50;
			break;
		}
	}
	switch (mode) {
	case 0x10:
	case 0x20:
		d2_ConfirmMeisterbrief(obj, mode);
		break;
	case 0x30:
		d2_RunProdSettingsDialog((int) obj, x);
		break;
	case 0x40:
		((void (*)(unsigned char*)) d2_ShowMeisterbriefDialog)(obj);
		break;
	case 0x50:
		((void (*)(unsigned char*)) d2_ShowMeisterbriefPendingDialog)(obj);
		break;
	}
	d3_EndCameraAndUiMode();
}

/* --- gm_MatchesTargetFilter.c --- */

/* ADDRESS: GOLDTL 0x005cf720 */
/* ADDRESS: GOLD 0x005c3510 */
/* ADDRESS: GOLDDETL 0x005b1140 */
/* ADDRESS: GOLDDE 0x005c33c0 */
int gm_MatchesTargetFilter(unsigned short self, unsigned short candidate, unsigned char* p, int unused)
{
	unsigned int off;
	unsigned int idx;
	unsigned int flags;
	int i;
	unsigned short* q;
	float f;
	int b4;
	int b5;
	int b7;
	unsigned short cand;
	unsigned char* pp;

	cand = candidate;
	if (self == cand) {
		goto ret0;
	}
	idx = cand & 0xffff;
	off = idx * 0x21c;
	if (*(unsigned short*) (spiel_ActorSlots.gm_EntitySlotTable + off) == 0xffff) {
		goto ret0;
	}
	if (spiel_ActorSlots.gm_EntitySlotTable[off + 0x1b1] > 0) {
		goto ret0;
	}
	if ((spiel_ActorSlots.gm_EntitySlotTable + off) == (unsigned char*) gm_CityEntity) {
		goto ret0;
	}
	pp = p;
	if (!pp) {
		goto ret1;
	}
	flags = *(unsigned int*) (pp + 4);
	if (!flags) {
		goto ret1;
	}
	if (spiel_ActorSlots.gm_EntitySlotTable[off + 2] >= 10) {
		goto ret0;
	}
	if (p[0x14] & 2) {
		i = 0;
		q = (unsigned short*) (p + 0x1c);
		do {
			if ((unsigned short) cand == (unsigned short) *q && *q != 0xffff) {
				goto ret0;
			}
			i++;
			q++;
		} while (i < 4);
	}
	if (flags & 0x3ffff) {
		if ((flags & 1) && spiel_ActorSlots.gm_EntitySlotTable[off + 9] == 1) {
			goto ret0;
		}
		if ((flags & 2) && !spiel_ActorSlots.gm_EntitySlotTable[off + 9]) {
			goto ret0;
		}
		if ((flags & 0x1000) && *(int*) (spiel_ActorSlots.gm_EntitySlotTable + off + 0x5c) != -1) {
			i = (int) gm_LookupEntityRecordById(*(int*) (spiel_ActorSlots.gm_EntitySlotTable + off + 0x5c));
			if (i && *(unsigned char*) (i + 8) > 0) {
				goto ret0;
			}
		}
		flags = *(unsigned int*) (p + 4);
		if ((flags & 4) &&
			*(short*) (spiel_ActorSlots.gm_EntitySlotTable + off + 0x50) !=
				*(short*) (spiel_ActorSlots.gm_EntitySlotTable + (self & 0xffff) * 0x21c + 0x50) &&
			*(int*) (spiel_ActorSlots.gm_EntitySlotTable + off + 0x5c) !=
				*(int*) (spiel_ActorSlots.gm_EntitySlotTable + (self & 0xffff) * 0x21c + 4)) {
			goto ret0;
		}
		if (flags & 8) {
			if (*(short*) (spiel_ActorSlots.gm_EntitySlotTable + off + 0x50) ==
				*(short*) (spiel_ActorSlots.gm_EntitySlotTable + (self & 0xffff) * 0x21c + 0x50)) {
				goto ret0;
			}
			if (*(int*) (spiel_ActorSlots.gm_EntitySlotTable + off + 0x5c) ==
				*(int*) (spiel_ActorSlots.gm_EntitySlotTable + (self & 0xffff) * 0x21c + 4)) {
				goto ret0;
			}
		}
		if ((flags & 0x40) && spiel_ActorSlots.gm_EntitySlotTable[off + 2] != 1) {
			goto ret0;
		}
		if (flags & 0x10) {
			if (!spiel_ActorSlots.gm_EntitySlotTable[off + 0x165]) {
				goto ret0;
			}
			if (spiel_ActorSlots.gm_EntitySlotTable[off + 2]) {
				goto ret0;
			}
		}
		if ((flags & 0x100) && spiel_ActorSlots.gm_EntitySlotTable[off + 2] != 6 &&
			spiel_ActorSlots.gm_EntitySlotTable[off + 2] != 7 &&
			(spiel_ActorSlots.gm_EntitySlotTable[off + 2] != 5 && !spiel_ActorSlots.gm_EntitySlotTable[off + 0x166]) &&
			!spiel_ActorSlots.gm_EntitySlotTable[off + 0x169]) {
			goto ret0;
		}
		if ((flags & 0x200) && !gm_CheckEntityAgeLimit(cand)) {
			goto ret0;
		}
		if ((*(unsigned int*) (pp + 4) & 0x400) && gm_CheckEntityAgeLimit(cand)) {
			goto ret0;
		}
		flags = *(unsigned int*) (p + 4);
		if ((flags & 0x2000) && *(int*) (spiel_ActorSlots.gm_EntitySlotTable + off + 0x184)) {
			goto ret0;
		}
		if (flags & 0x4000) {
			if (spiel_ActorSlots.gm_EntitySlotTable[off + 2] == 6) {
				goto ret0;
			}
			if (spiel_ActorSlots.gm_EntitySlotTable[off + 2] == 7) {
				goto ret0;
			}
			if (spiel_ActorSlots.gm_EntitySlotTable[off + 2] == 5) {
				goto ret0;
			}
		}
		if ((flags & 0x8000) &&
			(spiel_ActorSlots.gm_EntitySlotTable[off + 2] != 6 && spiel_ActorSlots.gm_EntitySlotTable[off + 2] != 7) &&
			spiel_ActorSlots.gm_EntitySlotTable[off + 2] != 5) {
			goto ret0;
		}
		if ((flags & 0x800) && !spiel_ActorSlots.gm_EntitySlotTable[off + 0x166] &&
			!spiel_ActorSlots.gm_EntitySlotTable[off + 0x169]) {
			goto ret0;
		}
		if ((flags & 0x10000) && !*(int*) (spiel_ActorSlots.gm_EntitySlotTable + off + 0x170)) {
			goto ret0;
		}
		if ((flags & 0x20000) && (*(unsigned int*) (spiel_ActorSlots.gm_EntitySlotTable + off + 0x1c8) & 0x800000)) {
			goto ret0;
		}
		if ((flags & 0x20) && (*(unsigned int*) (spiel_ActorSlots.gm_EntitySlotTable + off + 0x1c8) & 0x40000000)) {
			goto ret0;
		}
		if ((flags & 0x80) && !*(int*) (spiel_ActorSlots.gm_EntitySlotTable + off + 0x1f0)) {
			goto ret0;
		}
		if (!(flags & 0x40000) && (*(unsigned int*) (spiel_ActorSlots.gm_EntitySlotTable + off + 0x1cc) & 0x3000)) {
			goto ret0;
		}
	}
	if (flags & 0xf00000) {
		b5 =
			((flags & 0x100000) &&
			 (spiel_ActorSlots.gm_EntitySlotTable[off + 2] == 6 || spiel_ActorSlots.gm_EntitySlotTable[off + 2] == 7));
		b4 = b5;
		b5 = ((flags & 0x200000) && spiel_ActorSlots.gm_EntitySlotTable[off + 2] == 5);
		b4 |= b5;
		b4 |=
			((flags & 0x400000) && spiel_ActorSlots.gm_EntitySlotTable[off + 2] != 5 &&
			 gm_IsNpcEntityState((char*) (spiel_ActorSlots.gm_EntitySlotTable + off)) != 0);
		b7 = ((*(unsigned int*) (pp + 4) & 0x800000) && !spiel_ActorSlots.gm_EntitySlotTable[off + 2]);
		if (!(b7 | b4)) {
			goto ret0;
		}
	}
	if (*(int*) (p + 0x40)) {
		f = gm_CalcEntityFavor(self & 0xffff, idx, 1);
		if (!(f < *(float*) (pp + 0x44))) {
			if (!(f > *(float*) (pp + 0x48))) {
				goto ret1;
			}
		ret0:
			return 0;
		}
		goto retf;
	}
ret1:
	return 1;
retf:
	return 0;
}

/* --- ai_MatchesBuildingFilter.c --- */
/* ADDRESS: GOLDTL 0x005cfb00 */
/* ADDRESS: GOLDDETL 0x005b1520 */
/* ADDRESS: GOLDDE 0x005c37a0 */
/* ADDRESS: GOLD 0x005c38f0 */
unsigned int ai_MatchesBuildingFilter(short* requester, int* filterSpec, unsigned char* gebaeude)
{
	BUILDING_PROTOTYPE* row;
	int lo;
	int hi;
	int other;
	int match;
	int accept;
	int inlist;
	int category_filter_low;
	int i;
	unsigned short ent_id;

	if (filterSpec == 0) {
		return 1;
	}
	if (gebaeude == 0) {
		return 0;
	}
	if (requester == 0) {
		return 0;
	}
	if (filterSpec[2] == 0 && filterSpec[3] == 0 && filterSpec[4] == 0) {
		return 1;
	}

	accept = 0;
	match = 0;
	inlist = 1;
	row = &((BUILDING_PROTOTYPE*) ((char*) gm_QueryBaseRegistry.lpGebaeudePROT))[gebaeude[0]];
	category_filter_low = filterSpec[2];
	other = filterSpec[3];
	lo = 0;
	hi = 0;
	if (row->category > 0x1f) {
		hi = 1 << (row->category - 0x20);
	}
	else {
		lo = 1 << row->category;
	}
	if (other & 0x80000000) {
		if (gebaeude[0x5a] & 1) {
			return 0;
		}
		if (!((BUILDING_RECORD*) gebaeude)->scene_object.s32) {
			return 0;
		}
	}
	if ((category_filter_low & lo) || (hi & other)) {
		match = 1;
	}
	if (filterSpec[4] == 0) {
		accept = 1;
	}
	else {
		switch (filterSpec[4]) {
		case 0:
			accept = 1;
			break;
		case 1:
			accept = (*(unsigned short*) (gebaeude + 0x27) == 0xffff);
			break;
		case 2:
			accept = (*(unsigned short*) (gebaeude + 0x27) != 0xffff);
			break;
		case 3:
			accept =
				(*(unsigned short*) (gebaeude + 0x27) == *(unsigned short*) requester ||
				 *(unsigned short*) (gebaeude + 0x27) == 0xffff);
			break;
		case 4:
			accept = (*(unsigned short*) (gebaeude + 0x27) == *(unsigned short*) requester);
			break;
		case 5:
			accept = (*(unsigned short*) (gebaeude + 0x27) != *(unsigned short*) requester);
			break;
		case 6:
			accept =
				(*(unsigned short*) (gebaeude + 0x27) != *(unsigned short*) requester &&
				 *(unsigned short*) (gebaeude + 0x27) != 0xffff);
			break;
		case 7:
			accept =
				(*(unsigned short*) (gebaeude + 0x27) != *(unsigned short*) requester &&
				 *(unsigned short*) (gebaeude + 0x27) != *(unsigned short*) gm_CityEntity &&
				 *(unsigned short*) (gebaeude + 0x27) != 0xffff);
			break;
		default:
			break;
		}
	}
	if ((filterSpec[5] & 1) && (*(unsigned short*) (gebaeude + 0x27) != 0xffff)) {
		ent_id = *(unsigned short*) (gebaeude + 0x27);
		for (i = 0; i < 4; i++) {
			if (ent_id == *(unsigned short*) ((char*) filterSpec + 0x1c + i * 2)) {
				if (*(unsigned short*) ((char*) filterSpec + 0x1c + i * 2) != 0xffff) {
					inlist = 0;
					break;
				}
			}
		}
	}
	return (match && accept && inlist) ? 1 : 0;
}

/* --- gm_IsActionAllowedForEntity.c --- */
/* Checks that an entity action is allowed: matches the action's class masks
 * against the entity type table and filters the action's entity-id selector. */

/* ADDRESS: GOLDTL 0x005cfd00 */
/* ADDRESS: GOLDDETL 0x005b1720 */
/* ADDRESS: GOLDDE 0x005c39a0 */
int gm_IsActionAllowedForEntity(unsigned short* self, int* action, unsigned char* entity)
{
	BUILDING_PROTOTYPE* row;
	int lo;
	int hi;
	int other;
	int match;
	int allow;
	int unlisted;
	int i;
	unsigned short ent_id;

	if (action == 0) {
		return 1;
	}
	if (entity == 0) {
		return 0;
	}
	if (self == 0) {
		return 0;
	}
	if (action[2] == 0 && action[4] == 0) {
		return 1;
	}
	row = &((BUILDING_PROTOTYPE*) gm_QueryBaseRegistry.lpGebaeudePROT)[entity[0]];
	lo = 0;
	hi = 0;
	if (row->category > 0x1f) {
		hi = 1 << (row->category - 0x20);
	}
	else {
		lo = 1 << row->category;
	}
	if ((gm_ActionClassMaskLo & lo) || (gm_ActionClassMaskHi & hi)) {
		if (action[3] & 0x40000000) {
			return 0;
		}
	}
	match = 0;
	allow = 0;
	unlisted = 1;
	other = action[3];
	if ((other & 0x80000000) && (entity[0x5a] & 1)) {
		return 0;
	}
	if ((action[2] == 0 && other == 0) || (lo & action[2]) != 0 || (hi & other) != 0) {
		match = 1;
	}
	if (action[4] == 0) {
		allow = 1;
	}
	else {
		/* case 0 is unreachable here; the reference dispatch table still
		 * carries its entry, so the compiler's peeled test is reproduced. */
		switch (action[4]) {
		case 0:
			allow = 1;
			break;
		case 1:
			allow = (*(unsigned short*) (entity + 0x27) == 0xffff);
			break;
		case 2:
			allow = (*(unsigned short*) (entity + 0x27) != 0xffff);
			break;
		case 3:
			allow = (*(unsigned short*) (entity + 0x27) == *self || *(unsigned short*) (entity + 0x27) == 0xffff);
			break;
		case 4:
			allow = (*(unsigned short*) (entity + 0x27) == *self);
			break;
		case 5:
			allow = (*(unsigned short*) (entity + 0x27) != *self);
			break;
		case 6:
			allow = (*(unsigned short*) (entity + 0x27) != *self && *(unsigned short*) (entity + 0x27) != 0xffff);
			break;
		case 7:
			allow =
				(*(unsigned short*) (entity + 0x27) != *self &&
				 *(unsigned short*) (entity + 0x27) != *(unsigned short*) gm_CityEntity &&
				 *(unsigned short*) (entity + 0x27) != 0xffff);
			break;
		}
	}
	if ((action[5] & 1) && *(unsigned short*) (entity + 0x27) != 0xffff) {
		ent_id = *(unsigned short*) (entity + 0x27);
		for (i = 0; i < 4; i++) {
			if (ent_id == *(unsigned short*) ((char*) action + 0x1c + i * 2)) {
				if (*(unsigned short*) ((char*) action + 0x1c + i * 2) != 0xffff) {
					unlisted = 0;
					break;
				}
			}
		}
	}
	return (match && allow && unlisted) ? 1 : 0;
}

/* --- d2_DispatchLawTargetDialog.c --- */
int d2_RunLawTargetSelectDialog(unsigned char* rec, unsigned char* a2, int a3, void (*cb)(int, int));

/* Sibling arm of d2_RunLawTargetSelectDialog with the same signature. MSVC
 * tail-jumps to it from d2_DispatchLawTargetDialog only when it is defined
 * earlier in this file. GOLD and GOLDDETL fold it into another zero-return
 * body (GOLD 0x49dee0, GOLDDETL 0x402da0). */
/* ADDRESS: GOLDTL 0x005cff10 */
int d2_ReturnEmptyLawTargetSelection(char* s, int filter, int titleTextId, int callback)
{
	return 0;
}

/* --- d2_RunLawTargetSelectDialog.c --- */

/* "Gesetze\Auswahl2" law-selection dialog screen arm.
 * Registers main_RunFrameLoop((int) d2_RunLawTargetSelectDialog, 0x677c7) and loops
 * until 0. Called (4 args) by d2_DispatchLawTargetDialog after
 * gm_GetBuildingCategorySlot (sibling arm: unrowed 0x5cff10); arg1=dialog ptr
 * (null returns 0; +0x25 ushort vs 0xffff), arg2/arg3 read inside.
 * Native: frame 0x244, 2 returns, 413 insns, 29 calls (d2_LoadForm, widget/text/draw
 * helpers, 1 indirect call ecx, d2_ClearRadioGroup, d2_DestroyForm; no switch/asm). */

/* One lot/party record, stride 0x21c. */
typedef struct D2_LAW_HOUSE_SLOT {
	unsigned short id; /* 0x000 */
	char pad2[0x16a];
	int f16c; /* 0x16c */
	int f170; /* 0x170 */
	char pad174[0x18];
	int f18c; /* 0x18c */
	char pad190[0x8c];
} D2_LAW_HOUSE_SLOT; /* SIZE 0x21c */

/* Entity type record, stride 0x24d. */
typedef struct D2_LAW_ENT_INFO {
	unsigned char type; /* 0x000 */
	char pad1[0x24c];
} D2_LAW_ENT_INFO; /* SIZE 0x24d */

/* One selectable law row. */
typedef struct D2_LAW_SLOT_ITEM {
	int btn;        /* 0x00 */
	int label;      /* 0x04 */
	int name;       /* 0x08 */
	int slider;     /* 0x0c */
	int pad10;      /* 0x10 */
	int id;         /* 0x14 */
	int pad18[2];   /* 0x18 */
} D2_LAW_SLOT_ITEM; /* SIZE 0x20 */

void d2_AddWindowScrollButtons(int, int, int, int, int);
int d2_CreateRadioGroup(int, ...);
void d2_AddToRadioGroup(int, int);
void d2_SetElementValue(int, ...);
void d2_PositionControl(D2_COORD, D2_COORD, int);
void d2_ClearRadioGroup(int);
/* ADDRESS: GOLDTL 0x005cff20 */
/* ADDRESS: GOLD 0x005c3d00 */
/* ADDRESS: GOLDDE 0x005c3bb0 */
/* ADDRESS: GOLDDETL 0x005b1930 */
int d2_RunLawTargetSelectDialog(unsigned char* rec, unsigned char* filter, int titleTextId, void (*cb)(int, int))
{
	char _pad_5[12];
	int _dummy_3;
	int n;
	int flag;
	int holder;
	int result;
	int v;
	int progress;
	int width;
	int dlg;
	unsigned int btn;
	int name;
	register int slider;
	int dy;
	int y;
	char text[0x20];
	D2_LAW_SLOT_ITEM slots[16];
	register unsigned short u1;
	unsigned char type;
	BUILDING_PROTOTYPE* ent;
	D2_LAW_HOUSE_SLOT* h;
	D2_LAW_SLOT_ITEM* s;
	int i;
	int sel;
	int shown;

	result = 0;
	holder = -1;
	n = 0;
	flag = 1;
	if (rec == 0) {
		return 0;
	}
	u1 = *(unsigned short*) (rec + 0x25);
	if (u1 != 0xffff) {
		int _alias_u1;
		_alias_u1 = u1;
		slots[0].id = _alias_u1;
		n = 1;
	}
	if ((*(unsigned short*) (rec + 0x27) != 0xffff)) {
		if ((u1 != *(unsigned short*) (rec + 0x27))) {
			slots[n].id = *(unsigned short*) (rec + 0x27);
			n++;
		}
	}
	ent = &((BUILDING_PROTOTYPE*) gm_QueryBaseRegistry.lpGebaeudePROT)[*rec];
	type = (*ent).category;
	if ((*ent).category == 1 || ent->category == 2) {
		s = (D2_LAW_SLOT_ITEM*) &slots[n].id;
		h = (D2_LAW_HOUSE_SLOT*) ((char*) spiel_ActorSlots.gm_EntitySlotTable);
		do {
			if (n >= 16) {
				break;
			}
			if (h->f170 == (int) rec && h->id != u1) {
				if ((*h).id != *(unsigned short*) (rec + 0x27)) {
					*(int*) s = h->id;
					n++;
					s = (D2_LAW_SLOT_ITEM*) ((int*) s + 8);
				}
			}
			h++;
		} while ((int) h < (int) spiel_ActorSlots.g_entity_base);
	}
	if ((type > 3 && type < 10) || (type > 10 && type < 15) || type == 16 || (type > 17 && type < 23)) {
		s = (D2_LAW_SLOT_ITEM*) &slots[n].id;
		h = (D2_LAW_HOUSE_SLOT*) ((char*) spiel_ActorSlots.gm_EntitySlotTable);
		do {
			if (!(n >= 16)) {
				if (h->f16c == (int) rec && h->id != u1 && h->id != *(unsigned short*) (rec + 0x27)) {
					*(volatile int*) s = h->id;
					n++;
					s = (D2_LAW_SLOT_ITEM*) ((int*) s + 8);
				}
				h++;
			}
			else {
				break;
			}
		} while ((int) h < (int) spiel_ActorSlots.g_entity_base);
	}
	dlg = (int) d2_LoadForm(0, 0, "Gesetze\\Auswahl2");
	d2_SetOverlayAnimation(0, 0);
	d2_CenterDialogWindows(dlg);
	if (titleTextId != 0) {
		d2_SetForm((int) dlg, 1);
		io_AppendText((char*) (titleTextId));
	}
	if (n > 2) {
		d2_SetForm((int) dlg, 2);
		v = d2_CurrentWindowId;
		d2_SetForm(dlg, 0);
		d2_AddWindowScrollButtons(-1, -1, d2_CurrentWindowId, v, 0x767);
	}
	d2_MouseInputTables.d2_DialogButtonAction = -1;
	do {
		if (flag) {
			d2_SetForm((int) dlg, 2);
			d2_ClearWindowChildren(d2_CurrentWindowId, 1);
			width = *(short*) (d2_FileObjTable + 0x1ec2c);
			dy = *(short*) (d2_FileObjTable + 0x1ec2e);
			if (n != 0) {
				y = 0x1e;
				for (i = 0; i < n; i++) {
					flag = 1;
					shown = 1;
					if (filter != 0 && *(int*) (filter + 4) != 0) {
						flag =
							gm_MatchesTargetFilter(gm_LocalPlayerSlot, (unsigned short) slots[i].id, filter, (int) rec);
						shown = flag | *(int*) filter;
					}
					if (shown != 0) {
						btn = d2_AddElementToWindow(0x96, y, 0x5db, d2_CurrentWindowId);
						slots[i].btn = btn;
						if (flag) {
							if (holder == -1) {
								holder = d2_CreateRadioGroup(1, btn);
							}
							else {
								d2_AddToRadioGroup(holder, btn);
							}
						}
						{
							register int _reg_51;
							progress = gm_CalcEntityFavor(gm_LocalPlayerSlot, slots[i].id, 1);
							slots[i].label =
								(d2_AddElementToWindow) (0x98,
														 y + 1,
														 *(int*) ((char*) ((char*) (&spiel_ActorSlots
																						 .gm_EntitySlotTable)) +
																  slots[i].id * 0x21c + 0x18c),
														 d2_CurrentWindowId);
						}
						((int (*)(int, char, int)) io_FormatTextBuffer)((int) text, (int) "%1N3", slots[i].id);
						name = d2_ShowTxt(0x96 - (0xa0 - width) / 2, y + dy - 0x46, text, d2_CurrentWindowId);
						slots[i].name = name;
						((D2_GUI_CONTROL*) (d2_GuiElementTable))[name].value_06c = 1;
						(((D2_GUI_CONTROL*) (d2_GuiElementTable))[name]).width = 0xa0;
						d2_SetElementFont(name, 0x56);
						((D2_GUI_CONTROL*) (d2_GuiElementTable))[btn].value_05c = flag;
						{
							register int _reg_2;
							((D2_GUI_CONTROL*) (d2_GuiElementTable))[btn].value_060 = (!flag);
							slider = d2_AddWindowValueGauge(
								0x8c,
								dy + y + 4,
								0x40,
								0,
								0x64,
								0x75,
								0x442,
								d2_CurrentWindowId
							);
						}
						slots[i].slider = slider;
						d2_SetElementValue(slider, 0, 0x64, progress);
						d2_SetElementEnabled(slider, 0);
						{
							register int _reg_65;
							d2_PositionControl(
								((D2_GUI_WINDOW*) d2_CurrentWindow)->x -
									((((D2_GUI_CONTROL*) (d2_GuiElementTable))[slider]).width - width) / 2 + 0x96,
								((D2_GUI_WINDOW*) d2_CurrentWindow)->y + y + 4 + dy,
								slider
							);
							v = 0x5a;
						}
					}
					else {
						v = 0;
					}
					y += v;
				}
			}
			flag = 0 & flag;
		}
		if ((*(int*) ((char*) &io_MouseTable.io_ActiveCursorX + 0x20)) != 0) {
			d2_DialogCloseRequested = 1;
		}
		if (d2_MouseInputTables.d2_DialogButtonAction != -1) {
			sel = -1;
			for (i = 0; i < n; i++) {
				if (d2_CurrentElementId == slots[i].btn) {
					sel = i;
					break;
				}
			}
			if (sel > -1) {
				result = (int) ((char*) ((char*) spiel_ActorSlots.gm_EntitySlotTable) + 0x21c * slots[sel].id);
				if (cb != 0) {
					cb(result, (int) rec);
					flag = 1;
					if (holder != -1) {
						d2_ClearRadioGroup(holder);
					}
					holder = -1;
				}
				else {
					d2_DialogCloseRequested = 1;
				}
			}
		}
	} while (main_RunFrameLoop((int) d2_RunLawTargetSelectDialog, 0x677c7) != 0);
	if (holder != -1) {
		d2_ClearRadioGroup(holder);
	}
	d2_DestroyForm(dlg);
	return result;
	return 0;
	return 0;
}

/* ADDRESS: GOLDTL 0x005d0460 */
/* ADDRESS: GOLDDETL 0x005b1e70 */
/* ADDRESS: GOLDDE 0x005c4100 */
int d2_DispatchLawTargetDialog(char* s, int filter, int titleTextId, int callback)
{
	char* p;
	int r;

	if (s == 0) {
		return 0;
	}
	r = gm_GetBuildingCategorySlot((unsigned char) *s, (int*) &p);
	if (r != 0) {
		return d2_ReturnEmptyLawTargetSelection(p, filter, titleTextId, callback);
	}
	return d2_RunLawTargetSelectDialog(
		(unsigned char*) s,
		(unsigned char*) filter,
		titleTextId,
		(void (*)(int, int)) callback
	);
}

#if !defined(REBREW_GOLD) && !defined(REBREW_SERVER)
/* ADDRESS: GOLDTL 0x005d04b0 */
void d2_IgnoreLawTargetEvent(void)
{
}
#endif

/* --- d3_ShowMapTableTowerMarkers.c --- */
#if !defined(REBREW_GOLD)
#include "Develop/Units/d3/d3_object_view.h"
typedef struct {
	char pad[0x40];
	int a;
	int b;
	char pad2[0x2ac];
} MAP_TABLE_MARKER;
/* SIZE 0x2f4 */

char* d3_CreateSceneModelObject(int, float*, char*, char*);
void d3_ApplyObjectAnimation(char*, char*, int);

void d3_ShowMapTableTowerMarkers(void)
{
	float dx;
	float dz;
	float pos[4];
	char* objs[4];
	D3_OBJECT_VIEW_TL* a;
	D3_OBJECT_VIEW_TL* b;
	char* o;
	int i;
	float z;

	pos[0] = 0.0f;
	pos[1] = 0.0f;
	pos[2] = 0.0f;
	pos[3] = 0.0f;
	a = (D3_OBJECT_VIEW_TL*) d3_FindSceneObject(0, 0x140, 0, "dummy_Kartentisch_LINKS_OBEN");
	b = (D3_OBJECT_VIEW_TL*) d3_FindSceneObject(0, 0x140, 0, "dummy_Kartentisch_RECHTS_UNTEN");
	if (a == 0 || b == 0) {
		return;
	}
	dx = b->positionX.f32 - a->positionX.f32;
	dz = b->positionZ.f32 - a->positionZ.f32;
	for (i = 0; i < 4; i++) {
		pos[0] = 0.0f;
		pos[1] = 0.0f;
		pos[2] = 0.0f;
		pos[3] = 0.0f;
		pos[0] = a->positionX.f32;
		pos[1] = a->positionY.f32;
		z = a->positionZ.f32;
		{
			float tx;
			float tz;
			tx = ((MAP_TABLE_MARKER*) gm_TownBaseBlock.gm_TownTable)[i].a * 0.0014285714f;
			pos[0] += tx * dx;
			tz = ((MAP_TABLE_MARKER*) gm_TownBaseBlock.gm_TownTable)[i].b * 0.0013333333f;
			pos[2] = tz * dz + z;
		}
		o = d3_CreateSceneModelObject(0, pos, ((char*) a) + 0x84, "sp_STADTTURM");
		o[0x215] |= 1;
		o[0x216] = (o[0x216] & ~2) | 1;
		objs[i] = o;
		d3_ApplyObjectAnimation(o, "sonstiges\\wimpel_STADTTURM.baf", 1);
	}
	while (main_RunFrameLoop((int) d3_ShowMapTableTowerMarkers, 0x67fff) != 0) {
		if ((*(int*) ((char*) &io_MouseTable.io_ActiveCursorX + 0x20)) != 0) {
			d2_DialogCloseRequested = 1;
		}
	}
	for (i = 0; i < 4; i++) {
		d3_DestroyObject((D3_OBJECT*) (objs[i]));
	}
}
#endif

/* --- d2_RunStammbaumDialog.c --- */
/* Family tree window builder (0x5d0660..0x5d1785, 0x1125B; frame 0x438, Gold 0x430 at 0x5c4150).
 * Opens tree view, walks family records into 16B entries (entity_id_tmp, -1, text, x, y, 0):
 * gen_mitte (slots 0/1, 4/5), gen_eltern (parents), gen_kinder (+2 < 0xa); draws labels
 * gated by baum_anzeige_flags ehe_flag bits and pumps modal loop until callback returns 0. */

void d2_DispatchTutorialInput(int, int, int, int);

typedef struct TreeRec {
	unsigned short entity_id_tmp; /* +0 */
	unsigned short f2;            /* +2 */
	unsigned int text;            /* +4 */
	unsigned short x;             /* +8 */
	unsigned short y;             /* +10 */
	int f12;                      /* +12 */
} TreeRec;

/* TL0x5d0660 / DE0x5b1ec0 native operand views; no storage is allocated. */
#if defined(REBREW_GOLDDETL)
#endif

/* ADDRESS: GOLDTL 0x005d0660 */
/* ADDRESS: GOLDDETL 0x005b1ec0 */
/* ADDRESS: GOLDDE 0x005c4150 */
void d2_RunStammbaumDialog(int wurzel_entity_id, int baum_anzeige_flags, int titel_text_token, int frame_loop_flags)
{
	char text_eltern[256];
	char text_kinder[256];
	char text_mitte[256];
	TreeRec gen_kinder[5];
	TreeRec gen_mitte[6];
	int pos_kinder[5];
	int pos_mitte[4];
	TreeRec gen_eltern[2];
	int fenster_breite;
	int fenster_id;
	int baum_neu;
	int pos_x[2];
	int ehe_flag;
	int halbe_fenster_breite;
	int kinder_zahl;
	int bild_breite;
	ENTITY_SLOT* wurzel;
	int bild_hoehe;
	int mitte_zahl;

	if (!d2_TutorialAllowsFlag(1)) {
		return;
	}
	d2_DispatchTutorialInput(6, 0, 0, 0);
	wurzel = (ENTITY_SLOT*) gm_LookupEntityRecordById(wurzel_entity_id);
	if (!wurzel) {
		return;
	}
	fenster_id = d2_LoadForm(0, 0, "Special\\Stammbaum");
	d2_SetOverlayAnimation(0, 0);
	d2_CenterDialogWindows(fenster_id);
	d2_SetForm(fenster_id, 2);
	if (titel_text_token) {
		io_AppendText((char*) (titel_text_token));
	}
	else {
		io_AppendText((char*) (0x9f));
	}
	d2_SetForm(fenster_id, 1);
	baum_neu = 1;
	d2_MouseInputTables.d2_DialogButtonAction = -1;
	fenster_breite =
		(((D2_GUI_WINDOW*) ((char*) ((Win_1015f40*) d2_FramePool.d2_Windows) + (d2_CurrentWindowId) *D2_WINDOW_SIZE))
			 ->width);
	for (;;) {
		if (baum_neu) {
			ENTITY_SLOT* verwandter;
			int slot_i;
			int i;
			int x_min;
			int x_max;

			kinder_zahl = 0;
			mitte_zahl = 0;
			ehe_flag = 0;
			halbe_fenster_breite = fenster_breite / 2;
			bild_breite = *(short*) ((char*) d2_FileObjTable + 0x1ec2c);
			bild_hoehe = *(short*) ((char*) d2_FileObjTable + 0x1ec2e);
			memset(gen_eltern, 0xff, sizeof gen_eltern);
			memset(gen_mitte, 0xff, sizeof gen_mitte);
			memset(gen_kinder, 0xff, sizeof gen_kinder);
			baum_neu = 0;
			slot_i = 0;
			gen_mitte[2].entity_id_tmp = wurzel->entity_index.u16;
			verwandter = (ENTITY_SLOT*) gm_LookupEntityRecordById(wurzel->spouse_entity_id);
			if (verwandter) {
				if (!(wurzel->f_1c8.s32 & 0x40000) && !(verwandter->f_1c8.s32 & 0x40000)) {
					ehe_flag = 1;
					gen_mitte[3].entity_id_tmp = verwandter->entity_index.u16;
				}
			}
			verwandter = (ENTITY_SLOT*) gm_LookupEntityRecordById(wurzel->f_64);
			if (verwandter) {
				gen_eltern[1].entity_id_tmp = verwandter->entity_index.u16;
			}
			verwandter = (ENTITY_SLOT*) gm_LookupEntityRecordById(wurzel->f_60);
			if (verwandter) {
				ENTITY_SLOT* geschwister;
				int j;

				gen_eltern[0].entity_id_tmp = verwandter->entity_index.u16;
				for (j = 3; j < 8; j++) {
					if (slot_i >= 6) {
						break;
					}
					if ((((int*) ((char*) (verwandter) + 0x5c))[j]) != -1 &&
						(((int*) ((char*) (verwandter) + 0x5c))[j]) != wurzel->entity_id.s32) {
						geschwister =
							(ENTITY_SLOT*) gm_LookupEntityRecordById((((int*) ((char*) (verwandter) + 0x5c))[j]));
						if (geschwister) {
							gen_mitte[slot_i++].entity_id_tmp = geschwister->entity_index.u16;
							mitte_zahl++;
							if (slot_i == 2) {
								slot_i = 4;
							}
						}
					}
				}
			}
			for (i = 3; i < 8; i++) {
				if (kinder_zahl >= 5) {
					break;
				}
				if ((((int*) ((char*) (wurzel) + 0x5c))[i]) != -1) {
					verwandter = (ENTITY_SLOT*) gm_LookupEntityRecordById((((int*) ((char*) (wurzel) + 0x5c))[i]));
					if (verwandter && verwandter->entity_state.u8 < 0xa) {
						gen_kinder[kinder_zahl].entity_id_tmp = verwandter->entity_index.u16;
						kinder_zahl++;
					}
				}
			}

			d2_SetForm(fenster_id, 1);
			d2_ClearPaintbox();
			d2_ClearWindowChildren(d2_CurrentWindowId, 1);
			/* Each portrait is drawn 2 pixels inside its frame; x keeps the centre of the frame. */
			gen_eltern[0].text =
				d2_AddElementToWindow(halbe_fenster_breite - bild_breite - 0x5a, 0xa, 0x5db, d2_CurrentWindowId);
			gen_eltern[0].x = halbe_fenster_breite - bild_breite - 0x5a + bild_breite / 2;
			gen_eltern[0].y = 0xa;
			if (gen_eltern[0].entity_id_tmp != 0xffff) {
				d2_AddElementToWindow(
					halbe_fenster_breite - bild_breite - 0x5a + 2,
					0xc,
					(*(int*) ((char*) &(
								  (ENTITY_RECORD*) ((char*) spiel_ActorSlots.gm_EntitySlotTable)
							  )[gen_eltern[0].entity_id_tmp] +
							  0x18c)),
					d2_CurrentWindowId
				);
				(((D2_GUI_CONTROL*) d2_GuiElementTable)[gen_eltern[0].text].flags_1d0) = 3;
				(*(int*) &((D2_GUI_CONTROL*) d2_GuiElementTable)[gen_eltern[0].text].associated_object) = (int) ((
					char*
				) &((ENTITY_RECORD*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[gen_eltern[0].entity_id_tmp]);
			}
			else {
				d2_AddElementToWindow(halbe_fenster_breite - bild_breite - 0x5a + 2, 0xc, 0x4fb, d2_CurrentWindowId);
				gen_eltern[0].text = -1;
			}
			gen_eltern[1].text = d2_AddElementToWindow(halbe_fenster_breite + 0x5a, 0xa, 0x5db, d2_CurrentWindowId);
			gen_eltern[1].x = halbe_fenster_breite + 0x5a + bild_breite / 2;
			gen_eltern[1].y = 0xa;
			if (gen_eltern[1].entity_id_tmp != 0xffff) {
				d2_AddElementToWindow(
					halbe_fenster_breite + 0x5a + 2,
					0xc,
					(*(int*) ((char*) &(
								  (ENTITY_RECORD*) ((char*) spiel_ActorSlots.gm_EntitySlotTable)
							  )[gen_eltern[1].entity_id_tmp] +
							  0x18c)),
					d2_CurrentWindowId
				);
				(((D2_GUI_CONTROL*) d2_GuiElementTable)[gen_eltern[1].text].flags_1d0) = 3;
				(*(int*) &((D2_GUI_CONTROL*) d2_GuiElementTable)[gen_eltern[1].text].associated_object) = (int) ((
					char*
				) &((ENTITY_RECORD*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[gen_eltern[1].entity_id_tmp]);
			}
			else {
				d2_AddElementToWindow(halbe_fenster_breite + 0x5a + 2, 0xc, 0x4fb, d2_CurrentWindowId);
				gen_eltern[1].text = -1;
			}

			if (ehe_flag) {
				gen_mitte[2].text =
					d2_AddElementToWindow(halbe_fenster_breite - bild_breite - 0x10, 0x96, 0x5db, d2_CurrentWindowId);
				gen_mitte[2].x = halbe_fenster_breite - bild_breite - 0x10 + bild_breite / 2;
				gen_mitte[2].y = 0x96;
				if (gen_mitte[2].entity_id_tmp != 0xffff) {
					d2_AddElementToWindow(
						halbe_fenster_breite - bild_breite - 0x10 + 2,
						0x98,
						(*(int*) ((char*) &(
									  (ENTITY_RECORD*) ((char*) spiel_ActorSlots.gm_EntitySlotTable)
								  )[gen_mitte[2].entity_id_tmp] +
								  0x18c)),
						d2_CurrentWindowId
					);
					(((D2_GUI_CONTROL*) d2_GuiElementTable)[gen_mitte[2].text].flags_1d0) = 3;
					(*(int*) &((D2_GUI_CONTROL*) d2_GuiElementTable)[gen_mitte[2].text].associated_object) = (int) ((
						char*
					) &((ENTITY_RECORD*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[gen_mitte[2].entity_id_tmp]);
				}
				else {
					d2_AddElementToWindow(
						halbe_fenster_breite - bild_breite - 0x10 + 2,
						0x98,
						0x4fb,
						d2_CurrentWindowId
					);
					gen_mitte[2].text = -1;
				}
				gen_mitte[3].text = d2_AddElementToWindow(halbe_fenster_breite + 0x10, 0x96, 0x5db, d2_CurrentWindowId);
				gen_mitte[3].x = halbe_fenster_breite + 0x10 + bild_breite / 2;
				gen_mitte[3].y = 0x96;
				if (gen_mitte[3].entity_id_tmp != 0xffff) {
					d2_AddElementToWindow(
						halbe_fenster_breite + 0x10 + 2,
						0x98,
						(*(int*) ((char*) &(
									  (ENTITY_RECORD*) ((char*) spiel_ActorSlots.gm_EntitySlotTable)
								  )[gen_mitte[3].entity_id_tmp] +
								  0x18c)),
						d2_CurrentWindowId
					);
					(((D2_GUI_CONTROL*) d2_GuiElementTable)[gen_mitte[3].text].flags_1d0) = 3;
					(*(int*) &((D2_GUI_CONTROL*) d2_GuiElementTable)[gen_mitte[3].text].associated_object) = (int) ((
						char*
					) &((ENTITY_RECORD*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[gen_mitte[3].entity_id_tmp]);
				}
				else {
					d2_AddElementToWindow(halbe_fenster_breite + 0x10 + 2, 0x98, 0x4fb, d2_CurrentWindowId);
					gen_mitte[3].text = -1;
				}
			}
			else {
				gen_mitte[2].text =
					d2_AddElementToWindow(halbe_fenster_breite - bild_breite / 2, 0x96, 0x5db, d2_CurrentWindowId);
				gen_mitte[2].x = halbe_fenster_breite - bild_breite / 2 + bild_breite / 2;
				gen_mitte[2].y = 0x96;
				if (gen_mitte[2].entity_id_tmp != 0xffff) {
					d2_AddElementToWindow(
						halbe_fenster_breite - bild_breite / 2 + 2,
						0x98,
						(*(int*) ((char*) &(
									  (ENTITY_RECORD*) ((char*) spiel_ActorSlots.gm_EntitySlotTable)
								  )[gen_mitte[2].entity_id_tmp] +
								  0x18c)),
						d2_CurrentWindowId
					);
					(((D2_GUI_CONTROL*) d2_GuiElementTable)[gen_mitte[2].text].flags_1d0) = 3;
					(*(int*) &((D2_GUI_CONTROL*) d2_GuiElementTable)[gen_mitte[2].text].associated_object) = (int) ((
						char*
					) &((ENTITY_RECORD*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[gen_mitte[2].entity_id_tmp]);
				}
				else {
					d2_AddElementToWindow(halbe_fenster_breite - bild_breite / 2 + 2, 0x98, 0x4fb, d2_CurrentWindowId);
					gen_mitte[2].text = -1;
				}
			}

			if (mitte_zahl) {
				pos_x[0] = fenster_breite / 5 + 0x10;
				pos_x[1] = fenster_breite * 4 / 5 - bild_breite - 0x10;
				for (i = 0; i < 2; i++) {
					if (gen_mitte[i].entity_id_tmp == 0xffff) {
						break;
					}
					gen_mitte[i].text = d2_AddElementToWindow(pos_x[i], 0x96, 0x5db, d2_CurrentWindowId);
					gen_mitte[i].x = pos_x[i] + bild_breite / 2;
					gen_mitte[i].y = 0x96;
					d2_AddElementToWindow(
						pos_x[i] + 2,
						0x98,
						(*(int*) ((char*) &(
									  (ENTITY_RECORD*) ((char*) spiel_ActorSlots.gm_EntitySlotTable)
								  )[gen_mitte[i].entity_id_tmp] +
								  0x18c)),
						d2_CurrentWindowId
					);
					(((D2_GUI_CONTROL*) d2_GuiElementTable)[gen_mitte[i].text].flags_1d0) = 3;
					(*(int*) &((D2_GUI_CONTROL*) d2_GuiElementTable)[gen_mitte[i].text].associated_object) = (int) ((
						char*
					) &((ENTITY_RECORD*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[gen_mitte[i].entity_id_tmp]);
				}
				pos_x[0] = fenster_breite / 5 - bild_breite - 0x10;
				pos_x[1] = fenster_breite * 4 / 5 + 0x10;
				for (i = 4; i < 6; i++) {
					if (gen_mitte[i].entity_id_tmp == 0xffff) {
						break;
					}
					gen_mitte[i].text = d2_AddElementToWindow(pos_x[i - 4], 0x96, 0x5db, d2_CurrentWindowId);
					gen_mitte[i].x = pos_x[i - 4] + bild_breite / 2;
					gen_mitte[i].y = 0x96;
					d2_AddElementToWindow(
						pos_x[i - 4] + 2,
						0x98,
						(*(int*) ((char*) &(
									  (ENTITY_RECORD*) ((char*) spiel_ActorSlots.gm_EntitySlotTable)
								  )[gen_mitte[i].entity_id_tmp] +
								  0x18c)),
						d2_CurrentWindowId
					);
					(((D2_GUI_CONTROL*) d2_GuiElementTable)[gen_mitte[i].text].flags_1d0) = 3;
					(*(int*) &((D2_GUI_CONTROL*) d2_GuiElementTable)[gen_mitte[i].text].associated_object) = (int) ((
						char*
					) &((ENTITY_RECORD*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[gen_mitte[i].entity_id_tmp]);
				}
			}

			for (i = 0; i < 2; i++) {
				d2_DrawLine(
					gen_eltern[i].x,
					gen_eltern[i].y + bild_hoehe + 5,
					gen_eltern[i].x,
					(gen_mitte[2].y - bild_hoehe - 0xa) / 2 + bild_hoehe + 0xa,
					0x10,
					0x10,
					0x10
				);
			}
			x_min = gen_eltern[0].x;
			x_max = gen_eltern[1].x;
			for (i = 0; i < 6; i++) {
				if (gen_mitte[i].entity_id_tmp != 0xffff && i != 3) {
					d2_DrawLine(
						gen_mitte[i].x,
						gen_mitte[i].y,
						gen_mitte[i].x,
						(gen_mitte[2].y - bild_hoehe - 0xa) / 2 + bild_hoehe + 0xa,
						0x10,
						0x10,
						0x10
					);
					if (gen_mitte[i].x < x_min) {
						x_min = gen_mitte[i].x;
					}
					if (gen_mitte[i].x > x_max) {
						x_max = gen_mitte[i].x;
					}
				}
			}
			d2_DrawLine(
				x_min,
				(gen_mitte[2].y - bild_hoehe - 0xa) / 2 + bild_hoehe + 0xa,
				x_min != x_max ? x_max + 1 : x_max,
				(gen_mitte[2].y - bild_hoehe - 0xa) / 2 + bild_hoehe + 0xa,
				0x10,
				0x10,
				0x10
			);
			gen_kinder[0].y = 0x122;
			if (kinder_zahl) {
				if (kinder_zahl & 1) {
					pos_kinder[0] = halbe_fenster_breite - bild_breite / 2;
					pos_kinder[1] = pos_kinder[0] - bild_breite - 0x28;
					pos_kinder[2] = pos_kinder[0] + bild_breite + 0x28;
					pos_kinder[3] = pos_kinder[1] - bild_breite - 0x28;
					pos_kinder[4] = pos_kinder[2] + bild_breite + 0x28;
					for (i = 0; i < 5; i++) {
						if (gen_kinder[i].entity_id_tmp == 0xffff) {
							break;
						}
						gen_kinder[i].text = d2_AddElementToWindow(pos_kinder[i], 0x122, 0x5db, d2_CurrentWindowId);
						gen_kinder[i].x = pos_kinder[i] + bild_breite / 2;
						gen_kinder[i].y = 0x122;
						d2_AddElementToWindow(
							pos_kinder[i] + 2,
							0x124,
							(*(int*) ((char*) &(
										  (ENTITY_RECORD*) ((char*) spiel_ActorSlots.gm_EntitySlotTable)
									  )[gen_kinder[i].entity_id_tmp] +
									  0x18c)),
							d2_CurrentWindowId
						);
						(((D2_GUI_CONTROL*) (char*) d2_GuiElementTable)[gen_kinder[i].text].flags_1d0) = 3;
						(*(int*) &((D2_GUI_CONTROL*) (char*) d2_GuiElementTable)[gen_kinder[i].text]
							  .associated_object) =
							(int) ((char*) &(
								(ENTITY_RECORD*) ((char*) spiel_ActorSlots.gm_EntitySlotTable)
							)[gen_kinder[i].entity_id_tmp]);
					}
				}
				else {
					pos_mitte[0] = halbe_fenster_breite - bild_breite - 0x14;
					pos_mitte[1] = halbe_fenster_breite + 0x14;
					pos_mitte[2] = pos_mitte[0] - bild_breite - 0x28;
					pos_mitte[3] = pos_mitte[1] + bild_breite + 0x28;
					for (i = 0; i < 4; i++) {
						if (gen_kinder[i].entity_id_tmp == 0xffff) {
							break;
						}
						gen_kinder[i].text = d2_AddElementToWindow(pos_mitte[i], 0x122, 0x5db, d2_CurrentWindowId);
						gen_kinder[i].x = pos_mitte[i] + bild_breite / 2;
						gen_kinder[i].y = 0x122;
						d2_AddElementToWindow(
							pos_mitte[i] + 2,
							0x124,
							(*(int*) ((char*) &(
										  (ENTITY_RECORD*) ((char*) spiel_ActorSlots.gm_EntitySlotTable)
									  )[gen_kinder[i].entity_id_tmp] +
									  0x18c)),
							d2_CurrentWindowId
						);
						(((D2_GUI_CONTROL*) (char*) d2_GuiElementTable)[gen_kinder[i].text].flags_1d0) = 3;
						(*(int*) &((D2_GUI_CONTROL*) (char*) d2_GuiElementTable)[gen_kinder[i].text]
							  .associated_object) =
							(int) ((char*) &(
								(ENTITY_RECORD*) ((char*) spiel_ActorSlots.gm_EntitySlotTable)
							)[gen_kinder[i].entity_id_tmp]);
					}
				}
			}

			x_min = gen_mitte[2].x;
			x_max = gen_mitte[2].x;
			if (ehe_flag) {
				x_max = gen_mitte[3].x;
				for (i = 2; i < 4; i++) {
					d2_DrawLine(
						gen_mitte[i].x,
						gen_mitte[i].y + bild_hoehe + 5,
						gen_mitte[i].x,
						(gen_kinder[0].y - gen_mitte[2].y - bild_hoehe) / 2 + gen_mitte[2].y + bild_hoehe,
						0x10,
						0x10,
						0x10
					);
				}
				d2_DrawLine(
					x_min,
					(gen_kinder[0].y - gen_mitte[2].y - bild_hoehe) / 2 + gen_mitte[2].y + bild_hoehe,
					x_max + 1,
					(gen_kinder[0].y - gen_mitte[2].y - bild_hoehe) / 2 + gen_mitte[2].y + bild_hoehe,
					0x10,
					0x10,
					0x10
				);
			}
			for (i = 0; i < 5; i++) {
				if (gen_kinder[i].entity_id_tmp != 0xffff) {
					d2_DrawLine(
						gen_kinder[i].x,
						gen_kinder[i].y,
						gen_kinder[i].x,
						(gen_kinder[0].y - gen_mitte[2].y - bild_hoehe) / 2 + gen_mitte[2].y + bild_hoehe,
						0x10,
						0x10,
						0x10
					);
					if (gen_kinder[i].x < x_min) {
						x_min = gen_kinder[i].x;
					}
					if (gen_kinder[i].x > x_max) {
						x_max = gen_kinder[i].x;
					}
				}
			}
			if (kinder_zahl) {
				d2_DrawLine(
					x_min,
					(gen_kinder[0].y - gen_mitte[2].y - bild_hoehe) / 2 + gen_mitte[2].y + bild_hoehe,
					x_max + 1,
					(gen_kinder[0].y - gen_mitte[2].y - bild_hoehe) / 2 + gen_mitte[2].y + bild_hoehe,
					0x10,
					0x10,
					0x10
				);
				if (!ehe_flag) {
					d2_DrawLine(
						gen_mitte[2].x,
						gen_mitte[2].y + bild_hoehe + 5,
						gen_mitte[2].x,
						(gen_kinder[0].y - gen_mitte[2].y - bild_hoehe) / 2 + gen_mitte[2].y + bild_hoehe,
						0x10,
						0x10,
						0x10
					);
				}
			}

			for (i = 0; i < 6; i++) {
				if (gen_mitte[i].entity_id_tmp != 0xffff) {
					(((D2_GUI_CONTROL*) (char*) d2_GuiElementTable)[gen_mitte[i].text].value_05c) =
						((baum_anzeige_flags & 1) && !(baum_anzeige_flags & 0xc)) || (baum_anzeige_flags & 0x10);
					io_FormatTextBuffer(text_mitte, (int) "%1N7", gen_mitte[i].entity_id_tmp);
					d2_ShowCenteredText((int) text_mitte, gen_mitte[i].x, gen_mitte[i].y + bild_hoehe + 3, 0x50, 0x56);
					if (gen_mitte[i].entity_id_tmp == wurzel->entity_index.u16) {
						d2_AddElementToWindow(
							gen_mitte[i].x - bild_breite / 2 - 0xa,
							gen_mitte[i].y - 0xa,
							wurzel->f_54,
							d2_CurrentWindowId
						);
					}
				}
			}
			for (i = 0; i < 2; i++) {
				if (gen_eltern[i].entity_id_tmp != 0xffff) {
					(((D2_GUI_CONTROL*) (char*) d2_GuiElementTable)[gen_eltern[i].text].value_05c) =
						!(baum_anzeige_flags & 4) && !(baum_anzeige_flags & 8);
					io_FormatTextBuffer(text_eltern, (int) "%1N7", gen_eltern[i].entity_id_tmp);
					d2_ShowCenteredText(
						(int) text_eltern,
						gen_eltern[i].x,
						gen_eltern[i].y + bild_hoehe + 3,
						0x50,
						0x56
					);
					if (gen_eltern[i].entity_id_tmp == wurzel->entity_index.u16) {
						d2_AddElementToWindow(
							gen_eltern[i].x - bild_breite / 2 - 0xa,
							gen_eltern[i].y - 0xa,
							wurzel->f_54,
							d2_CurrentWindowId
						);
					}
				}
			}
			for (i = 0; i < 5; i++) {
				if (gen_kinder[i].entity_id_tmp != 0xffff) {
					(((D2_GUI_CONTROL*) (char*) d2_GuiElementTable)[gen_kinder[i].text].value_05c) =
						((baum_anzeige_flags & 1) && !(baum_anzeige_flags & 0xc)) ||
						((baum_anzeige_flags & 2) && (baum_anzeige_flags & 8) &&
						 *(unsigned short*) (((char*) &(
												 (ENTITY_RECORD*) ((char*) spiel_ActorSlots.gm_EntitySlotTable)
											 )[gen_kinder[i].entity_id_tmp]) +
											 0xa) > 0xa);
					io_FormatTextBuffer(text_kinder, (int) "%1N7", gen_kinder[i].entity_id_tmp);
					d2_ShowCenteredText(
						(int) text_kinder,
						gen_kinder[i].x,
						gen_kinder[i].y + bild_hoehe + 3,
						0x50,
						0x56
					);
					if (gen_kinder[i].entity_id_tmp == wurzel->entity_index.u16) {
						d2_AddElementToWindow(
							gen_kinder[i].x - bild_breite / 2 - 0xa,
							gen_kinder[i].y - 0xa,
							wurzel->f_54,
							d2_CurrentWindowId
						);
					}
				}
			}
		}
		if ((*(int*) ((char*) &io_MouseTable.io_ActiveCursorX + 0x20)) != 0 && !(baum_anzeige_flags & 8)) {
			d2_DialogCloseRequested = 1;
		}
		if (d2_MouseInputTables.d2_DialogButtonAction != -1) {
			ENTITY_SLOT* auswahl;
			int treffer;
			int i;

			treffer = -1;
			auswahl = 0;
			for (i = 0; i < 6; i++) {
				if (d2_CurrentElementId == gen_mitte[i].text) {
					treffer = i;
					auswahl = (ENTITY_SLOT*) gm_LookupEntityRecordById(
						*(int*) (((char*) &(
									 (ENTITY_RECORD*) ((char*) spiel_ActorSlots.gm_EntitySlotTable)
								 )[gen_mitte[i].entity_id_tmp]) +
								 4)
					);
					break;
				}
			}
			for (i = 0; i < 2; i++) {
				if (treffer != -1) {
					break;
				}
				if (d2_CurrentElementId == gen_eltern[i].text) {
					treffer = i;
					auswahl = (ENTITY_SLOT*) gm_LookupEntityRecordById(
						*(int*) (((char*) &(
									 (ENTITY_RECORD*) ((char*) spiel_ActorSlots.gm_EntitySlotTable)
								 )[gen_eltern[i].entity_id_tmp]) +
								 4)
					);
					break;
				}
			}
			for (i = 0; i < 5; i++) {
				if (treffer != -1) {
					break;
				}
				if (d2_CurrentElementId == gen_kinder[i].text) {
					auswahl = (ENTITY_SLOT*) gm_LookupEntityRecordById(
						*(int*) (((char*) &(
									 (ENTITY_RECORD*) ((char*) spiel_ActorSlots.gm_EntitySlotTable)
								 )[gen_kinder[i].entity_id_tmp]) +
								 4)
					);
					break;
				}
			}
			if (auswahl) {
				d2_SetFormVisibility(fenster_id, 0);
				if (baum_anzeige_flags & 0x10) {
					d2_ShowSpielerInfoDialog((void*) auswahl, 0);
				}
				else if (baum_anzeige_flags & 8) {
					if (wurzel != auswahl) {
						d2_ShowSpielerInfoDialog((void*) auswahl, 1);
					}
					else {
						d2_ShowSpielerInfoDialog((void*) auswahl, 0);
					}
				}
				d2_SetFormVisibility(fenster_id, 1);
			}
			else {
				baum_neu = 1;
			}
		}
		if (!main_RunFrameLoop((int) d2_RunStammbaumDialog, frame_loop_flags)) {
			break;
		}
	}
	d2_DestroyForm(fenster_id);
	d2_DispatchTutorialInput(6, 0, 1, 0);
}

#if defined(REBREW_GOLDDETL)
#endif

/* --- d2_ShowSpielerInfoDialog.c --- */

struct d2_daterec {
	char day;
	char month;
	short year;
	short time_lo;
	short time_hi;
	short rest;
};

int gm_HasActiveMission(int);
void cm_SendChangePlayerIdentity(int, int);
float gm_GetEntityAge(unsigned short);
void gm_GetEntityDate(char*, char*);
int gm_CalcPersonBirthDate(char*, char*);
int gm_AccumulateTyped2(char*);
int d2_ShowGiftDialog(void*, void*);
int __ftol(void);
#if defined(REBREW_GOLD)
/* Repeated from d2_gui.h: the Gold match depends on both coming first. */
int d2_ShowTxt(short, short, char*, int);
#endif
#if defined(REBREW_GOLDDETL)
struct DLG_69_Query;
int gm_CheckPrivilege(int, char*, struct DLG_69_Query*);
#endif

#if defined(REBREW_GOLDDETL) || defined(REBREW_GOLD)
void d2_SetElementEnabled(int, int);
#endif
/* ADDRESS: GOLD 0x005c5460 */
/* ADDRESS: GOLDTL 0x005d1790 */
/* ADDRESS: GOLDDETL 0x005b2ff0 */
/* ADDRESS: GOLDDE 0x005c5310 */
void d2_ShowSpielerInfoDialog(void* raw_person, int read_only)
{
	char bufB[512];
	char bufA[512];
	int msg;
	char buf12[64];
	int r3;
	int r4;
	int r5;
	struct d2_daterec dt;
	int r2;
	int r1;
	int h;
	int ok;
	int t;
#if defined(REBREW_GOLD)
	int y;
#endif
	int inx;
	int i;
	int idx;
	int stamp;
	char* p;
	char* q;
	char* r;
	unsigned short* person;

	person = raw_person;
#if defined(REBREW_GOLD)
	r5 = -1;
	r3 = -1;
	r1 = -1;
	r4 = -1;
	ok = 0;
	r2 = -1;
#else
	r2 = r4 = r1 = r3 = r5 = -1;
	ok = 0;
#endif
	msg = hud_State.main_LoopFlags;
	h = d2_LoadForm(0, 0, "panel\\info_spieler");
	d2_SetOverlayAnimation(0, 0);
	d2_CenterDialogWindows(h);
	d2_SetForm(h, 1);
	io_AppendText((char*) (0x1f53), *person);
	d2_SetForm(h, 2);
	gm_GetEntityDate((char*) person, (char*) &dt);
	io_FormatTextBuffer(buf12, (int) "*%i.%i.%i", dt.day, dt.month, dt.year);
	io_AppendText("$3>$L%s$A$0>", buf12);
	if (gm_CalcPersonBirthDate((char*) person, (char*) &dt) != 0) {
		io_FormatTextBuffer(buf12, (int) "+%i.%i.%i", dt.day, dt.month, dt.year);
		io_AppendText("$3>$L%s$A$0>", buf12);
		ok = 1;
	}
	else {
		io_AppendText("$5<$R%s$0<$3>$L%i$A$0>", 0x1f54, (int) gm_GetEntityAge(*person));
	}
	if (*((unsigned char*) person + 0x164) != 0) {
		int title_base;
		if (*((char*) person + 9) != 0) {
			title_base = 0x18f;
		}
		else {
			title_base = 0x130;
		}
		io_AppendText("$5<$R%s$0<$3>$L%s$A$0>", 0x1f55, title_base + *((unsigned char*) person + 0x164));
	}
	else if (*((unsigned char*) person + 0x165) != 0) {
		int title_base;
		if (*((char*) person + 9) != 0) {
			title_base = 0x230;
		}
		else {
			title_base = 0x20d;
		}
		io_AppendText("$5<$R%s$0<$3>$L%s$A$0>", 0x1f56, title_base + *((unsigned char*) person + 0x165));
	}
	t = *((char*) person + 9) != 0 ? 0x27b : 0x253;
	if (*((char*) person + 0x166) == 0 && *((char*) person + 0x169) == 0) {
		io_FormatTextBuffer(buf12, (int) "%s", "-");
		io_AppendText("$5<$R%s$0<$3>$L%s$A$0>", 0x1f57, buf12);
	}
	if (*((char*) person + 0x166) != 0 && *((char*) person + 0x169) != 0) {
		io_AppendText(
			"$5<$R%s$0<$3>$L%s$A%s$A$0>",
			0x1f57,
			*((unsigned char*) person + 0x166) + t,
			*((unsigned char*) person + 0x169) + t
		);
	}
	else if (*((char*) person + 0x166) != 0) {
		io_AppendText("$5<$R%s$0<$3>$L%s$A$0>", 0x1f57, *((unsigned char*) person + 0x166) + t);
	}
	else if (*((char*) person + 0x169) != 0) {
		io_AppendText("$5<$R%s$0<$3>$L%s$A$0>", 0x1f57, *((unsigned char*) person + 0x169) + t);
	}
	if (ok == 0) {
		io_AppendText("$5<$R%s$0<$3>$L%T$A$0>", 0x1f58, gm_CalcPersonWealth(*person));
	}
	else {
		gm_CalcPersonWealth(*person);
		io_AppendText("$5<$R%s$0<$3>$L%s$A$0>", 0x1f58, (int) "-");
	}
	p = gm_LookupEntityRecordById(*(int*) ((char*) person + 0x5c));
	if (ok != 0) {
		*(unsigned short*) buf12 = *(unsigned short*) "-";
		io_AppendText(
			"$5<$R%s$0<$3>$L%s$A$0>",
			((int) txt_TextTable.txt_TextEntries[TXT_PLAYER_INFO_PARTNER_LABEL]),
			buf12
		);
	}
	else if (p != 0 && *((unsigned char*) p + 8) > 0) {
		io_FormatTextBuffer(buf12, 0x1f5f, *(unsigned short*) p);
		io_AppendText("$5<$R%s$0<$3>$L%s$A$0>", 0x1f59, buf12);
	}
	else {
		q = (void*) he_StartHandlungSearch(1, 0, 0x41);
		while (q != 0) {
			if (*(int*) (q + 0xac) == *(int*) ((char*) person + 4)) {
				r = gm_LookupEntityRecordById(*(int*) (q + 0xb0));
				if (r != 0) {
					io_FormatTextBuffer(buf12, 0x1f5e, *(unsigned short*) r);
					io_AppendText("$5<$R%s$0<$3>$L%s$A$0>", 0x1f59, buf12);
					goto printed;
				}
				break;
			}
			q = (void*) he_fn_Handlung();
		}
		if (p != 0) {
			io_FormatTextBuffer(buf12, 0x1f60, *(unsigned short*) p);
			io_AppendText("$5<$R%s$0<$3>$L%s$A$0>", 0x1f59, buf12);
		}
		else {
			io_AppendText("$5<$R%s$0<$3>$L%s$A$0>", 0x1f59, 0x1f5d);
		}
	printed:;
	}
	io_AppendText(
		"$5<$R%s $0<$3>$L%s$A$0>",
		0x488,
		(gm_ClockTimestampNow.a < 0x75 ? 0x486 : 0x483) + *((unsigned char*) person + 0xc)
	);
	io_AppendText("$5<$R%s$0<", 0x1f5a);
	ok = 0;
	p = (char*) person + 0x68;
	i = 5;
	do {
		q = gm_LookupEntityRecordById(*(int*) p);
		if (q != 0) {
			ok = 1;
			io_AppendText("$3>$L%1N1$A$0>", *(unsigned short*) q);
		}
		p += 4;
		i--;
	} while (i != 0);
	if (ok == 0) {
		io_AppendText("$3>$L-$A$0>");
	}
#if defined(REBREW_GOLD)
	inx = 0;
#endif
	d2_SetForm(h, 3);
	stamp =
		(((D2_GUI_WINDOW*) ((char*) ((Win_1015f40*) d2_FramePool.d2_Windows) + (d2_CurrentWindowId) *D2_WINDOW_SIZE))
			 ->width);
	io_FormatTextBuffer(buf12, 0x1f61);
#if defined(REBREW_GOLD)
	idx = d2_ShowTxt(inx, 1, buf12, d2_CurrentWindowId);
	(((D2_GUI_CONTROL*) d2_GuiElementTable)[idx].value_06c) = 1;
	(((D2_GUI_CONTROL*) d2_GuiElementTable)[idx].width) = stamp;
	y = 2;
	for (i = 0; i < 5; i++) {
		inx++;
		y += 0x18;
		io_FormatTextBuffer(buf12, i + 0x16b7);
		d2_ShowTxt(10, inx * 0x18 + 1, buf12, d2_CurrentWindowId);
		d2_DrawSkillBar(0xaf, y, (char*) person, i, 0x4e5);
	}
	inx++;
	io_FormatTextBuffer(buf12, 0x1f63);
	idx = d2_ShowTxt(0, inx * 0x18 + 10, buf12, d2_CurrentWindowId);
	(((D2_GUI_CONTROL*) d2_GuiElementTable)[idx].value_06c) = 1;
	(((D2_GUI_CONTROL*) d2_GuiElementTable)[idx].width) = stamp;
	inx++;
#else
	idx = d2_ShowTxt(0, 1, buf12, d2_CurrentWindowId);
	(((D2_GUI_CONTROL*) d2_GuiElementTable)[idx].value_06c) = 1;
	(((D2_GUI_CONTROL*) d2_GuiElementTable)[idx].width) = stamp;
	inx = 2;
	i = 0;
	do {
		inx += 0x18;
		io_FormatTextBuffer(buf12, i + 0x16b7);
		d2_ShowTxt(10, inx - 1, buf12, d2_CurrentWindowId);
		d2_DrawSkillBar(0xaf, inx, (char*) person, i, 0x4e5);
		i++;
	} while (i < 5);
	io_FormatTextBuffer(buf12, 0x1f63);
	idx = d2_ShowTxt(0, 0x9a, buf12, d2_CurrentWindowId);
	inx = 7;
	(((D2_GUI_CONTROL*) d2_GuiElementTable)[idx].value_06c) = 1;
	(((D2_GUI_CONTROL*) d2_GuiElementTable)[idx].width) = stamp;
#endif
	if (*(int*) ((char*) person + 0x2c) != 0) {
		if (*(int*) ((char*) person + 0x2c) & 0xf) {
			io_FormatTextBuffer(buf12, 0x161e);
			idx = d2_ShowTxt(0, inx * 0x18 + 10, buf12, d2_CurrentWindowId);
			(((D2_GUI_CONTROL*) d2_GuiElementTable)[idx].value_06c) = 1;
			(((D2_GUI_CONTROL*) d2_GuiElementTable)[idx].width) = stamp;
			inx++;
		}
		if (*(int*) ((char*) person + 0x2c) & 0xf0) {
			io_FormatTextBuffer(buf12, 0x161f);
			idx = d2_ShowTxt(0, inx * 0x18 + 10, buf12, d2_CurrentWindowId);
			(((D2_GUI_CONTROL*) d2_GuiElementTable)[idx].value_06c) = 1;
			(((D2_GUI_CONTROL*) d2_GuiElementTable)[idx].width) = stamp;
			inx++;
		}
		if (*(int*) ((char*) person + 0x2c) & 0xf00) {
			io_FormatTextBuffer(buf12, 0x1620);
			idx = d2_ShowTxt(0, inx * 0x18 + 10, buf12, d2_CurrentWindowId);
			(((D2_GUI_CONTROL*) d2_GuiElementTable)[idx].value_06c) = 1;
			(((D2_GUI_CONTROL*) d2_GuiElementTable)[idx].width) = stamp;
			inx++;
		}
		if (*(int*) ((char*) person + 0x2c) & 0x3000) {
			io_FormatTextBuffer(buf12, 0x1621);
			idx = d2_ShowTxt(0, inx * 0x18 + 10, buf12, d2_CurrentWindowId);
			(((D2_GUI_CONTROL*) d2_GuiElementTable)[idx].value_06c) = 1;
			(((D2_GUI_CONTROL*) d2_GuiElementTable)[idx].width) = stamp;
			inx++;
		}
		if (*(int*) ((char*) person + 0x2c) & 0x1c000) {
			io_FormatTextBuffer(buf12, 0x1622);
			idx = d2_ShowTxt(0, inx * 0x18 + 10, buf12, d2_CurrentWindowId);
			(((D2_GUI_CONTROL*) d2_GuiElementTable)[idx].value_06c) = 1;
			(((D2_GUI_CONTROL*) d2_GuiElementTable)[idx].width) = stamp;
			inx++;
		}
		if (*(int*) ((char*) person + 0x2c) & 0xe0000) {
			io_FormatTextBuffer(buf12, 0x1623);
			idx = d2_ShowTxt(0, inx * 0x18 + 10, buf12, d2_CurrentWindowId);
			(((D2_GUI_CONTROL*) d2_GuiElementTable)[idx].value_06c) = 1;
			(((D2_GUI_CONTROL*) d2_GuiElementTable)[idx].width) = stamp;
			inx++;
		}
		if (*(int*) ((char*) person + 0x2c) & 0x700000) {
			io_FormatTextBuffer(buf12, 0x1624);
			idx = d2_ShowTxt(0, inx * 0x18 + 10, buf12, d2_CurrentWindowId);
			(((D2_GUI_CONTROL*) d2_GuiElementTable)[idx].value_06c) = 1;
			(((D2_GUI_CONTROL*) d2_GuiElementTable)[idx].width) = stamp;
			inx++;
		}
		if (*(int*) ((char*) person + 0x2c) & 0x1800000) {
			io_FormatTextBuffer(buf12, 0x1625);
			idx = d2_ShowTxt(0, inx * 0x18 + 10, buf12, d2_CurrentWindowId);
			(((D2_GUI_CONTROL*) d2_GuiElementTable)[idx].value_06c) = 1;
			(((D2_GUI_CONTROL*) d2_GuiElementTable)[idx].width) = stamp;
			inx++;
		}
		if (*(int*) ((char*) person + 0x2c) & 0x1e000000) {
			io_FormatTextBuffer(buf12, 0x1626);
			idx = d2_ShowTxt(0, inx * 0x18 + 10, buf12, d2_CurrentWindowId);
			(((D2_GUI_CONTROL*) d2_GuiElementTable)[idx].value_06c) = 1;
			(((D2_GUI_CONTROL*) d2_GuiElementTable)[idx].width) = stamp;
		}
	}
	if (read_only != 0) {
		d2_SetForm(h, 4);
		r5 = d2_GetWindowListItem(h, 4, io_AppendText((char*) (0x1f50), *person));
	}
	else {
		if ((*(((char*) spiel_ActorSlots.gm_EntitySlotTable) + 540 * gm_LocalPlayerSlot + 9) == 0 &&
			 *(int*) ((char*) person + 0x60) ==
				 *(int*) (((char*) spiel_ActorSlots.gm_EntitySlotTable) + 540 * gm_LocalPlayerSlot + 4)) ||
			(*(((char*) spiel_ActorSlots.gm_EntitySlotTable) + 540 * gm_LocalPlayerSlot + 9) == 1 &&
			 *(int*) ((char*) person + 0x64) ==
				 *(int*) (((char*) spiel_ActorSlots.gm_EntitySlotTable) + 540 * gm_LocalPlayerSlot + 4))) {
			if (!(*((char*) person + 0x164) != 0)) {
				if (he_StartHandlungSearch(2, 2, *person, 0, 0x5e) == 0) {
					if (person[5] + 4 >= *(float*) ((char*) person + 0x20)) {
						if ((*((unsigned char*) ((char*) spiel_ActorSlots.gm_EntitySlotTable) +
							   540 * gm_LocalPlayerSlot + 0x1c8) &
							 0x20) == 0) {
							int buttons[2];
							io_FormatTextBuffer(bufA, 0x1f4b, *person);
							io_FormatTextBuffer(bufB, 0x1a96);
							d2_SetForm(h, 4);
							d2_CreateButtonRow(d2_CurrentWindowId, 0, buttons, 2, (int) bufA, (int) bufB);
							r1 = buttons[0];
							r2 = buttons[1];
						}
						goto run_dialog_event_loop;
					}
				}
				if ((*((unsigned char*) ((char*) spiel_ActorSlots.gm_EntitySlotTable) + 540 * gm_LocalPlayerSlot +
					   0x1c8) &
					 0x20) == 0) {
					io_FormatTextBuffer(bufA, 0x1f4b, *person);
					d2_SetForm(h, 4);
					r1 = d2_GetWindowListItem(h, 4, io_AppendText("%ia[%s]", bufA));
				}
			}
			else {
				if ((*(int*) ((char*) person + 0x1c8) & 0x10000) == 0) {
					if ((*((unsigned char*) ((char*) spiel_ActorSlots.gm_EntitySlotTable) + 540 * gm_LocalPlayerSlot +
						   0x1c8) &
						 0x20) == 0) {
						int buttons[2];
						io_FormatTextBuffer(bufB, 0x1f4b, *person);
						io_FormatTextBuffer(bufA, 0x1a97);
						d2_SetForm(h, 4);
						d2_CreateButtonRow(d2_CurrentWindowId, 0, buttons, 2, (int) bufB, (int) bufA);
						r1 = buttons[0];
						r4 = buttons[1];
					}
				}
				else if (
					(*((unsigned char*) ((char*) spiel_ActorSlots.gm_EntitySlotTable) + 540 * gm_LocalPlayerSlot +
					   0x1c8) &
					 0x20) == 0
				) {
					io_FormatTextBuffer(bufA, 0x1f4b, *person);
					d2_SetForm(h, 4);
					r1 = d2_GetWindowListItem(h, 4, io_AppendText("%ia[%s]", bufA));
				}
			}
		}
		else if (
			*(int*) (((char*) spiel_ActorSlots.gm_EntitySlotTable) + 540 * gm_LocalPlayerSlot + 4) ==
				*(int*) ((char*) person + 4) &&
			gm_HasActiveMission(*(int*) ((char*) person + 4)) != 0
		) {
			d2_SetForm(h, 4);
			r3 = d2_GetWindowListItem(h, 4, io_AppendText((char*) (0x1f49)));
		}
	}
run_dialog_event_loop:
	d2_MouseInputTables.d2_DialogButtonAction = -1;
	d2_CurrentElementId = -1;
	do {
		if (r1 != -1) {
			if (gm_AccumulateTyped2(((char*) spiel_ActorSlots.gm_EntitySlotTable) + 540 * gm_LocalPlayerSlot) <= 0) {
				d2_SetElementEnabled(r1, 0);
			}
			else {
				d2_SetElementEnabled(r1, 1);
			}
		}
		if ((*(int*) ((char*) &io_MouseTable.io_ActiveCursorX + 0x20)) != 0) {
			d2_DialogCloseRequested = 1;
		}
		if (d2_MouseInputTables.d2_DialogButtonAction != -1) {
			d2_SetFormVisibility(h, 0);
			if (d2_CurrentElementId == r5) {
				io_FormatTextBuffer(bufB, 0x1f51, *person, *person);
				if (d2_ShowModalMessageBox(bufB, 1) != 0) {
					cm_SendChangePlayerIdentity(
						*(int*) (((char*) spiel_ActorSlots.gm_EntitySlotTable) + 540 * gm_LocalPlayerSlot + 4),
						*(int*) ((char*) person + 4)
					);
					d2_DialogCloseRequested = 2;
				}
			}
			else if (d2_CurrentElementId == r1) {
				if (d2_ShowGiftDialog(
						((char*) spiel_ActorSlots.gm_EntitySlotTable) + 540 * gm_LocalPlayerSlot,
						person
					) != 0) {
					d2_SetElementEnabled(r1, 0);
				}
			}
			else if (d2_CurrentElementId == r2) {
				if (d2_ShowChooseProfessionDialog2(
						((char*) spiel_ActorSlots.gm_EntitySlotTable) + 540 * gm_LocalPlayerSlot,
						person
					) != 0) {
					d2_SetElementEnabled(r2, 0);
				}
			}
			else if (d2_CurrentElementId == r4) {
#if defined(REBREW_GOLD)
				if (d2_RunStudiumDialog(
						(int) ((char*) spiel_ActorSlots.gm_EntitySlotTable) + 540 * gm_LocalPlayerSlot,
						person
					) != 0) {
#else
				if (d2_RunStudiumOfferDialog(
						(int) ((char*) spiel_ActorSlots.gm_EntitySlotTable) + 540 * gm_LocalPlayerSlot,
						person
					) != 0) {
#endif
					d2_SetElementEnabled(r4, 0);
				}
			}
			else if (d2_CurrentElementId == r3) {
				d2_ShowMissionForEntity(*(int*) ((char*) person + 4));
			}
			d2_SetFormVisibility(h, 1);
		}
	} while (main_RunFrameLoop((int) d2_ShowSpielerInfoDialog, msg) != 0);
	d2_DestroyForm(h);
}

/* --- d2_ShowGiftDialog.c --- */
int gm_AmountToUnits(int, unsigned char);
void cm_RequestMoveCredits(int, int, char, int);
int d2_GetControlValue(int);
/* ADDRESS: GOLDTL 0x005d2470 */
/* ADDRESS: GOLDDETL 0x005b3cd0 */
/* ADDRESS: GOLDDE 0x005c6050 */
/* ADDRESS: GOLD 0x005c61a0 */
int d2_ShowGiftDialog(void* arg2Arg, void* target)
{
	ENTITY_SLOT* arg2 = (ENTITY_SLOT*) arg2Arg;
	unsigned char _mk_26 = -1;
	int minGift = _mk_26;
	int ebp;
	int gm_CalcPersonWealth(unsigned short);
	int gm_ConvertUnitsToAmount(int, unsigned char);
	int gm_CheckEntityStock(void*, int, signed char);
	int flag;
	int dlg;
	int confirm = -1;
	int vc = -1;
	int hv;
	int uv;
	int slider;
	slider = -1;
	minGift =
		MAX(0x640,
			(int) (gm_CalcPersonWealth((*(unsigned short*) &(
					   (ENTITY_RECORD*) ((char*) spiel_ActorSlots.gm_EntitySlotTable)
				   )[gm_LocalPlayerSlot])) *
				   0.005f));
	ebp =
		MAX(0xc80,
			(int)
				MIN((float) (gm_CalcPersonWealth((*(unsigned short*) &(
								 (ENTITY_RECORD*) ((char*) spiel_ActorSlots.gm_EntitySlotTable)
							 )[gm_LocalPlayerSlot])) *
							 0.05f),
					gm_AccumulateTyped2(
						((char*) &((ENTITY_RECORD*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[gm_LocalPlayerSlot])
					)));
	if (ebp <= 0) {
		return 0;
	}
	flag = (arg2->f_1c8.u32 >> 5) & 1;
	dlg = d2_LoadForm(0, 0, "misc\\geschenck");
	d2_SetOverlayAnimation(0, 0);
	d2_CenterDialogWindows(dlg);
	d2_SetForm((int) dlg, 1);
	io_AppendText((char*) (0x1f4c));
	if (flag != 0) {
		io_AppendText((char*) (0x1f4f));
	}
	else {
		slider = d2_GetWindowListItem(
			dlg,
			1,
			io_AppendText((char*) (0x1f4d), *(unsigned short*) target, *&gm_ActiveTownIndex)
		);
		hv = io_AppendText((char*) (0x1f4e));
		confirm = d2_GetWindowListItem(dlg, 1, hv);
		vc = d2_GetWindowListItem(dlg, 1, hv + 1);
		d2_SetElementValue(
			slider,
			gm_AmountToUnits(minGift, *&gm_ActiveTownIndex),
			gm_AmountToUnits(ebp, *&gm_ActiveTownIndex),
			gm_AmountToUnits(minGift, *&gm_ActiveTownIndex)
		);
	}
	ebp = 0;
	*&d2_MouseInputTables.d2_DialogButtonAction = -1;
	do {
		if ((*(int*) ((char*) &io_MouseTable.io_ActiveCursorX + 0x20)) != 0) {
			d2_DialogCloseRequested = 1;
		}
		if (*&d2_MouseInputTables.d2_DialogButtonAction == -1 || flag != 0) {
			continue;
		}
		if (d2_CurrentElementId == confirm) {
			uv = gm_ConvertUnitsToAmount(d2_GetControlValue(slider), *&gm_ActiveTownIndex);
			if (gm_CheckEntityStock(
					(void*) ((char*) &((ENTITY_RECORD*) ((char*)
															 spiel_ActorSlots.gm_EntitySlotTable))[gm_LocalPlayerSlot]),
					uv,
					*&gm_ActiveTownIndex
				) != 0) {
				int flags;
				flags = arg2->f_1c8.u32;
				flags |= 0x20;
				cm_SendLogAction((int) "gift");
				cm_RequestMoveCredits(
					((ENTITY_SLOT*) target)->entity_id.s32,
					arg2->entity_id.s32,
					*&gm_ActiveTownIndex,
					uv
				);
				cm_BeginPacketFieldDelta((char*) arg2, arg2->entity_id.s32);
				cm_AppendPacketFieldDelta(4, 1, 0x1c8, (char*) &flags);
				cm_RequestChangeAttribute();
				cm_SendTraceEnd((int) "gift");
			}
			d2_DialogCloseRequested = 1;
			ebp = 1;
		}
		else if (d2_CurrentElementId == vc) {
			d2_DialogCloseRequested = 1;
		}
	} while (main_RunFrameLoop((int) d2_ShowGiftDialog, 0x677c7) != 0);
	d2_DestroyForm(dlg);
	return ebp;
}

/* --- gm_FindWerbungCandidates.c --- */

/* ADDRESS: GOLDDETL 0x005b4140 */
/* ADDRESS: GOLDDE 0x005c64c0 */
void gm_FindWerbungCandidates(char* e, int* count, int* out)
{
	unsigned short ids[10];
	int i;
	int type;

	type = (e[9] != 0 ? -1 : 0) + 0xc0540a;
	*count = gm_FindSimilarEntities((unsigned short*) e, 9, type, 0, 100.0f, ids);
	for (i = 0; i < *count; i++) {
		out[i] = *&((ENTITY_RECORD_VIEW*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[ids[i]].entity_id;
	}
}

/* --- gm_CanCourtEntity.c --- */

/* ADDRESS: GOLDDETL 0x005b41b0 */
/* ADDRESS: GOLDDE 0x005c6530 */
int gm_CanCourtEntity(int actorId, int targetId)
{
	ENTITY_SLOT* actor;
	ENTITY_SLOT* target;

	actor = (ENTITY_SLOT*) gm_LookupEntityRecordById(actorId);
	target = (ENTITY_SLOT*) gm_LookupEntityRecordById(targetId);
	if (actor == 0 || target == 0) {
		return -0x400;
	}
	if (!(actor->health.u8 > 0)) {
		return -0x401;
	}
	if (!(target->health.u8 > 0)) {
		return -0x402;
	}
	if (target->spouse_entity_id != -1 && target->spouse_entity_id != actorId) {
		return -0x403;
	}
	if (actor->spouse_entity_id != -1 && actor->spouse_entity_id != targetId) {
		return -0x404;
	}
	if (actor->f_1b1.u8 > 0) {
		return -0x405;
	}
	if (target->f_1b1.u8 > 0) {
		return -0x406;
	}
	return abs(amt_GetEffectiveRoleLevel(actor->entity_index.u16, 0) -
			   amt_GetEffectiveRoleLevel(target->entity_index.u16, 0)) < 6;
}

/* --- gm_CalcWerbungSteps.c --- */

#if !defined(REBREW_GOLDDETL)
struct DLG_69_Query;
int gm_CheckPrivilege(int, char*, struct DLG_69_Query*);
#endif

/* ADDRESS: GOLDTL 0x005d2a40 */
/* ADDRESS: GOLDDETL 0x005b42a0 */
/* ADDRESS: GOLD 0x005c6770 */
/* ADDRESS: GOLDDE 0x005c6620 */
int gm_CalcWerbungSteps(int actorId, int targetId)
{
	float f60;
	float f64;
	float w;
	int buf[136];
	int* obj1;
	int* obj2;
	int* p;
	int tmp;
	int i;
	float sel;
	float ratio;
	float favor;
	float steps;
	int flag;

	f64 = 0.0f;
	f60 = 0.0f;
	for (i = 0; i < 136; i++) {
		buf[i] = 0;
	}
	buf[0] = 1;
	obj1 = (int*) gm_LookupEntityRecordById(actorId);
	obj2 = (int*) gm_LookupEntityRecordById(targetId);
	if (obj1 == 0 || obj2 == 0) {
		return 0;
	}
	p = (int*) gm_LookupEntityRecordById(*(int*) ((char*) obj2 + 0x60));
	if (p != 0) {
		f60 = (float) (gm_CalcPersonWealth(*(unsigned short*) p) / 2);
	}
	p = (int*) gm_LookupEntityRecordById(*(int*) ((char*) obj2 + 0x64));
	if (p != 0) {
		f64 = (float) (gm_CalcPersonWealth(*(unsigned short*) p) / 2);
	}
	w = (float) gm_CalcPersonWealth(*(unsigned short*) obj2) > 0.0f
			? (float) gm_CalcPersonWealth(*(unsigned short*) obj2)
			: 0.0f;
	w = w > (f60 > f64 ? f60 : f64) ? w : (f60 > f64 ? f60 : f64);
	tmp = gm_CalcPersonWealth(*(unsigned short*) obj1);
	ratio = (float) tmp > w ? 1.0f : ((w - (float) tmp) / w) * 5.0f + 1.0f;
	favor = (100.0f - gm_CalcEntityFavor(*(unsigned short*) obj1, *(unsigned short*) obj2, 1)) * 0.05f + 1.0f;
	sel =
		(30.0f < (gm_GetEntityAge(*(unsigned short*) obj2) > 15.0f ? gm_GetEntityAge(*(unsigned short*) obj2) : 15.0f)
			 ? 30.0f
			 : (gm_GetEntityAge(*(unsigned short*) obj2) > 15.0f ? gm_GetEntityAge(*(unsigned short*) obj2) : 15.0f));
	w = (1.0f - sel * 0.0666666701f) * 4.0f + 1.0f;
	steps = w + favor + ratio;
	for (i = 0; i < 5; i++) {
		tmp = ((unsigned char*) obj2)[0x80 + i];
		steps += (float) tmp * 0.0039682542f;
	}
	flag = gm_CheckPrivilege(16, (char*) obj1, (struct DLG_69_Query*) buf);
	if ((flag & 2) != 0) {
		steps *= 0.5f;
	}
	steps = ((steps > 2.0f ? steps : 2.0f) < 15.0f ? (steps > 2.0f ? steps : 2.0f) : 15.0f);
	return (int) steps;
}

/* --- d2_RunWerbungDialog.c --- */

/* SIZE 0xe */

typedef struct {
	int x0;
	unsigned char type;
	char pad5[3];
	int x8;
	int xc;
	char pad10[0x18];
	pos14_7f4c00 name;
	unsigned char x36;
	char pad37[0x21];
	int x58;
	int x5c;
	char pad60[0x98];
} DLG_59_Packet;
/* SIZE 0xf8 */

void cm_StepCommandQueue(void);

/* ADDRESS: GOLDDETL 0x005b4590 */
/* ADDRESS: GOLDDE 0x005c6910 */
int d2_RunWerbungDialog(unsigned short* target)
{
	DLG_59_Packet pkt;
	int cost;
	int dlg;
	int r;
	int h;

	cost = gm_CalcWerbungSteps(
		*&((ENTITY_RECORD_VIEW*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[gm_LocalPlayerSlot].entity_id,
		*(int*) (target + 2)
	);
	dlg = d2_LoadForm(0, 0, "privillegien\\werbung2");
	d2_CenterDialogWindows(dlg);
	d2_SetForm((int) dlg, 1);
	io_AppendText((char*) (0x1ce5), *target, cost);
	d2_MouseInputTables.d2_DialogButtonAction = -1;
	r = 0;
	do {
		if ((*(int*) ((char*) &io_MouseTable.io_ActiveCursorX + 0x20)) != 0) {
			d2_DialogCloseRequested = 1;
		}
		if (d2_MouseInputTables.d2_DialogButtonAction != -1) {
			if (d2_MouseInputTables.d2_DialogButtonAction == D2_ACTION_CONFIRM) {
				memset(&pkt, 0, sizeof(pkt));
				pkt.type = 0x41;
				pkt.x8 = *&((ENTITY_RECORD_VIEW*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[gm_LocalPlayerSlot]
							   .entity_id;
				pkt.xc = pkt.x8;
				pkt.name = (*&gm_ClockTimestampNow);
				pkt.x36 = 2;
				pkt.x5c = *(int*) (target + 2);
				pkt.x58 = pkt.x8;
				h = ((int (*)(void*)) cm_SendCopyEntityData)(&pkt);
				while (cm_GetCommandStatus(h) == 0) {
					cm_StepCommandQueue();
				}
				r = 1;
				d2_DialogCloseRequested = 1;
			}
			else if (d2_MouseInputTables.d2_DialogButtonAction == 1) {
				d2_DialogCloseRequested = 1;
			}
		}
	} while (main_RunFrameLoop((int) d2_RunWerbungDialog, 0x657c7) != 0);
	d2_DestroyForm(dlg);
	d2_MouseInputTables.d2_DialogButtonAction = -1;
	io_ClearInputButtonFlags(0x11);
	return r;
}

/* --- d2_RunWerbungSelectDialog.c --- */

typedef struct {
	char* e;
	int btn;
	char pad8[8];
	int x;
	int y;
	char pad18[0x14];
	int val;
	int flag;
	char pad34[4];
} WERBUNG_SEL_ITEM;
/* SIZE 0x38 */

#if defined(REBREW_GOLD)
#define WERBUNG_WINDOW_WIDTH (*(short*) (d2_CurrentWindow + 8))
#else
#define WERBUNG_WINDOW_WIDTH (((int*) d2_CurrentWindow)[3])
#endif

void d2_SetFormControlsEnabled(int, int);

/* ADDRESS: GOLD 0x005c6bf0 */
/* ADDRESS: GOLDTL 0x005d2ec0 */
/* ADDRESS: GOLDDETL 0x005b4720 */
/* ADDRESS: GOLDDE 0x005c6aa0 */
int d2_RunWerbungSelectDialog(char* sourceEntity)
{
	int count;
	int res;
	int dlg;
	int off;
	int ids[9];
	char buf[0x80];
	WERBUNG_SEL_ITEM items[9];
	int w;
	int i;

	res = 2;
	gm_FindWerbungCandidates(sourceEntity, &count, ids);
	dlg = d2_LoadForm(0, 0, "privillegien\\werbung1");
	d2_CenterDialogWindows(dlg);
	d2_SetForm(dlg, 1);
	io_AppendText((char*) (0x1ce3));
	d2_SetForm(dlg, 2);
	w = (WERBUNG_WINDOW_WIDTH - *(short*) (d2_FileObjTable + 0x1ebd8) * 3) / 4;
	off = (WERBUNG_WINDOW_WIDTH - *(short*) (d2_FileObjTable + 0x1ebd8) * 3) % 4 / 2;
	for (i = 0; i < count; i++) {
		items[i].x = off + (*(short*) (d2_FileObjTable + 0x1ebd8) + 10) * (i % 3) + (i % 3 + 1) * w - 10;
		items[i].y = i / 3 * 0x41 * 2 + 5;
		items[i].e = (char*) gm_LookupEntityRecordById(ids[i]);
		items[i].flag = 1;
		d2_BuildPersonStatusDesc((DLG_11_Sel*) &items[i]);
		items[i].val = gm_CalcWerbungSteps(
			(&((ENTITY_RECORD_VIEW*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[gm_LocalPlayerSlot])->entity_id,
			*(int*) (items[i].e + 4)
		);
		io_FormatTextBuffer(buf, 0x1ce4, items[i].val);
		d2_DrawPersonCard(items[i].x, items[i].y, d2_CurrentWindowId, 0x56, (int*) &items[i], 1);
		d2_ShowCenteredText(
			(int) buf,
			items[i].x + *(short*) (d2_FileObjTable + 0x1ebd8) / 2,
			*(short*) (d2_FileObjTable + 0x1ebda) + items[i].y + 0x2b,
			0xca,
			0x56
		);
	}
	d2_MouseInputTables.d2_DialogButtonAction = -1;
	do {
		if ((*(int*) ((char*) &io_MouseTable.io_ActiveCursorX + 0x20)) != 0) {
			d2_DialogCloseRequested = 1;
		}
		else if (
			d2_MouseInputTables.d2_DialogButtonAction != -1 &&
			(*(int*) ((char*) &io_MouseTable.io_ActiveCursorX + 0x18)) != 0
		) {
			for (i = 0; i < count; i++) {
				if (items[i].btn == d2_CurrentElementId) {
					d2_SetFormControlsEnabled(dlg, 0);
					if (d2_RunWerbungDialog((unsigned short*) items[i].e) != 0) {
						res = 0x92;
						d2_DialogCloseRequested = 1;
						break;
					}
					d2_SetFormControlsEnabled(dlg, 1);
				}
			}
		}
	} while (main_RunFrameLoop((int) d2_RunWerbungSelectDialog, 0x657c7) != 0);
	d2_DestroyForm(dlg);
	return res;
}

/* --- d2_RunCourtshipDialog.c --- */

unsigned short gm_RandomMod(unsigned short n);
void cm_RequestMoveCredits(int destination_entity_id, int source_entity_id, char slot_kind, int amount);
void gm_AddTime(char*, int, int, int);

/* ADDRESS: GOLDTL 0x005d3120 */
/* ADDRESS: GOLDDETL 0x005b4980 */
/* ADDRESS: GOLDDE 0x005c6d00 */
int d2_RunCourtshipDialog(int entity, int* request)
{
	register int mode;
	int id;
	int h;
	int base;
	int q;
	int d;
	int kind[3];
	int lv[3];
	int ids[9];
	char* s;
	char buf2[0x200];
	char buf3[0x200];
	char n;
	char* e;
	ENTITY_SLOT* p;
	int i;
	int v;

	mode = 1;
	base = 0;
	id = -1;
	e = (void*) he_StartHandlungSearch(1, 0, 0x41);
	while (e != 0) {
		if (((HE_ACTION_RECORD*) e)->f_ac.s32 == *(int*) (entity + 4)) {
			mode = 2;
			id = ((HE_ACTION_RECORD*) e)->f_b0;
			if (e[0xbb] == 1) {
				mode = 3;
			}
			if (e[0xba] == 1) {
				mode = 4;
			}
			break;
		}
		e = (void*) he_fn_Handlung();
	}
	if (*(char*) (entity + 2) != 6) {
		if (e != 0) {
			return 0x20;
		}
		p = (ENTITY_SLOT*) gm_LookupEntityRecordById(*(int*) ((char*) request + 0x214));
		if (p == 0 || p->health.c == 0) {
			return 0x20;
		}
		{
			char buf[0xf8];

			memset(buf, 0, 0xf8);
			buf[0x04] = 0x41;
			((HE_MESSAGE_HEADER*) buf)->f_8.s32 = *(int*) (entity + 4);
			((HE_MESSAGE_HEADER*) buf)->f_c.s32 = ((HE_MESSAGE_HEADER*) buf)->f_8.s32;
			buf[0x36] = 2;
			*(pos14_7f4c00*) (buf + 0x28) = gm_ClockTimestampNow;
			*(int*) (buf + 0x5c) = p->entity_id.s32;
			*(int*) (buf + 0x58) = ((HE_MESSAGE_HEADER*) buf)->f_8.s32;
			cm_SendCopyEntityData(buf);
		}
		return 0x10;
	}
	if (mode == 1) {
		return ((int (*)(char*, int*)) d2_RunWerbungSelectDialog)((char*) entity, request);
	}
	h = d2_LoadForm(0, 0, "privillegien\\werbung2");
	d2_CenterDialogWindows(h);
	d2_SetOverlayAnimation(0, 0);
	d2_SetForm(h, 1);
	io_AppendText((char*) (0x1cf3));
	if (mode == 2) {
		p = (ENTITY_SLOT*) gm_LookupEntityRecordById(id);
		io_AppendText(
			(char*) (0x1ce7),
			*(unsigned short*) entity,
			p->entity_index.u16,
			0 > e[0xb9] - e[0xb8] ? 0 : e[0xb9] - e[0xb8],
			0x5d
		);
	}
	else if (mode == 3) {
		p = (ENTITY_SLOT*) gm_LookupEntityRecordById(id);
		io_AppendText((char*) (0x1ce3));
		io_AppendText((char*) (0x1d31), p->entity_index.u16);
	}
	else if (mode == 4) {
		p = (ENTITY_SLOT*) gm_LookupEntityRecordById(id);
		base = p->is_active.u8;
		s = e + 0xbc;
		lv[0] = ((HE_ACTION_RECORD*) e)->f_c0;
		lv[1] = ((HE_ACTION_RECORD*) e)->f_c4.s32;
		lv[2] = ((HE_ACTION_RECORD*) e)->f_c8.s32;
		for (i = 0; i < 0xc; i += 4) {
			d = *(unsigned char*) s;
			*(int*) ((char*) kind + i) = d;
			s++;
		}
		io_AppendText((char*) (0x1cf4), p->entity_index.u16, 0x5d, e[0xb9] - e[0xb8], 0x5d);
		ids[0] = d2_GetWindowListItem(h, 1, io_AppendText((char*) (0x1cf5), kind[0] + 0x1d11, lv[0]));
		ids[1] = d2_GetWindowListItem(h, 1, io_AppendText((char*) (0x1cf6), kind[1] + 0x1d11, lv[1]));
		ids[2] = d2_GetWindowListItem(h, 1, io_AppendText((char*) (0x1cf7), kind[2] + 0x1d11, lv[2]));
		ids[3] = d2_GetWindowListItem(h, 1, io_AppendText((char*) (0x1cf8)));
	}
	d2_MouseInputTables.d2_DialogButtonAction = -1;
	do {
		if ((*(int*) ((char*) &io_MouseTable.io_ActiveCursorX + 0x20)) != 0) {
			d2_DialogCloseRequested = 1;
		}
		if (d2_MouseInputTables.d2_DialogButtonAction != -1 && mode == 4) {
			for (i = 0; i < 4; i++) {
				if (d2_CurrentElementId == ids[i]) {
					break;
				}
			}
			if (i < 3) {
				if (gm_CheckEntityStock(
						(char*) ((char*) spiel_ActorSlots.gm_EntitySlotTable) + gm_LocalPlayerSlot * 540,
						lv[i],
						gm_ActiveTownIndex
					) != 0) {
					n = 0;
					p = (ENTITY_SLOT*) gm_LookupEntityRecordById(id);
					q = lv[i];
					d = kind[i] - base;
					{
						float f;

						f = (float) d * (1.0f / 9.0f);
						if (!(f > 0.0f)) {
							f = 0.0f;
						}
						v = (f * 3.0f + 0.5f);
					}
					if (v > 0) {
						if (v < 3) {
							n = v;
						}
						else {
							n = 3;
						}
					}
					if (v <= 0) {
						v = gm_RandomMod(5) & 0xffff;
					}
					else if (v == 1) {
						v = (gm_RandomMod(5) & 0xffff) + 5;
					}
					else if (v == 2) {
						v = (gm_RandomMod(4) & 0xffff) + 9;
					}
					else {
						v = (gm_RandomMod(3) & 0xffff) + 0xc;
					}
					v += 0x1d02;
					io_FormatTextBuffer(buf2, 0x1cf9, p->entity_index.u16, v);
					e[0xb8] += n;
					if (e[0xb8] >= e[0xb9]) {
						*(pos14_7f4c00*) (e + 0x52) = gm_ClockTimestampNow;
						gm_AddTime(e + 0x52, 0, 1, 0);
					}
					e[0xba] = 0;
					((HE_ACTION_RECORD*) e)->pending_command_id = cm_SendSetHE(0, (unsigned char*) e);
					cm_RequestMoveCredits(-1, *(int*) (entity + 4), gm_ActiveTownIndex, q);
					d2_ShowModalMessageBox(buf2, 0);
					mode = mode;
					d2_DialogCloseRequested = 1;
				}
			}
			else if (i == 3) {
				p = (ENTITY_SLOT*) gm_LookupEntityRecordById(id);
				io_FormatTextBuffer(buf3, 0x1cfa, p->entity_index.u16);
				e[0xba] = 0;
				((HE_ACTION_RECORD*) e)->pending_command_id = cm_SendSetHE(0, (unsigned char*) e);
				d2_ShowModalMessageBox(buf3, 0);
				d2_DialogCloseRequested = 1;
			}
		}
	} while (main_RunFrameLoop((int) d2_RunCourtshipDialog, 0x657c7) != 0);
	d2_DestroyForm(h);
	return 2;
}

/* --- d2_DrawHistoryGraph.c --- */
typedef struct {
	int f[10];
} Arg5d36;
/* SIZE 0x28 */

extern GRAPH_SAMPLE gm_CityHistorySamples[16];

/* ADDRESS: GOLDDETL 0x005b4f50 */
/* ADDRESS: GOLDDE 0x005c72d0 */
int d2_DrawHistoryGraph(Arg5d36 s, int w, int h)
{
	int steps[9];
	int step;
	int i;
	int m;
	int x0;
	int x1;
	float sy;
	float by;

	step = (w - 0x69) / 16;
	m = -1;
	steps[0] = 500;
	steps[1] = 1000;
	steps[2] = 2000;
	steps[3] = 4000;
	steps[4] = 8000;
	steps[5] = 10000;
	steps[6] = 15000;
	steps[7] = 20000;
	steps[8] = 50000;
	for (i = 0; i < 16; i++) {
		if (gm_CityHistorySamples[i].city_population > m) {
			m = gm_CityHistorySamples[i].city_population;
		}
	}
	m = (gm_CityPopulation > (float) m ? gm_CityPopulation : (float) m);
	for (i = 0; i < 8; i++) {
		if (m < steps[i]) {
			m = steps[i];
			break;
		}
	}
	sy = (float) (h - 0x1e) / m;
	by = (h - 0x16);
	x0 = 0x2d;
	for (i = 0; i < 15; i++) {
		x1 = x0 + step;
		d2_DrawLine(
			x0,
			(by - gm_CityHistorySamples[i].city_population * sy),
			x1,
			(by - gm_CityHistorySamples[i + 1].city_population * sy),
			0x33,
			0x33,
			0x33
		);
		x0 = x1;
	}
	d2_DrawLine(
		step * 15 + 0x2d,
		(int) (by - gm_CityHistorySamples[15].city_population * sy),
		step * 16 + 0x2d,
		(by - gm_CityPopulation * sy),
		0x33,
		0x33,
		0x33
	);
	return m;
}

/* --- d2_DrawMoodHistoryGraph.c --- */
typedef struct {
	float v;
	float pad[4];
} MOOD_GRAPH_SAMPLE;
/* SIZE 0x14 */

typedef struct {
	float f[10];
} MOOD_GRAPH_VALUES;
/* SIZE 0x28 */

/* ADDRESS: GOLDDETL 0x005b50e0 */
/* ADDRESS: GOLDDE 0x005c7460 */
void d2_DrawMoodHistoryGraph(MOOD_GRAPH_VALUES s, int w, int h)
{
	int step;
	int i;
	int x0;
	int x1;
	float m;
	float sy;
	float by;
	float t;
	float u;

	step = (w - 0x69) / 16;
	m = (-1.0f);
	for (i = 0; i < 16; i++) {
		if (m < gm_CityHistorySamples[i].d) {
			m = gm_CityHistorySamples[i].d;
		}
	}
	x0 = 0x2d;
	sy = (h - 0x1e);
	by = (float) (h - 0x20) + 10.0f;
	for (i = 0; i < 15; i++) {
		x1 = x0 + step;
		t = gm_CityHistorySamples[i].d;
		u = gm_CityHistorySamples[i + 1].d;
		d2_DrawLine(x0, (by - t * sy), x1, (by - u * sy), 0x10, 0xee, 0x10);
		x0 = x1;
	}
	d2_DrawLine(
		step * 15 + 0x2d,
		(by - gm_CityHistorySamples[15].d * sy),
		step * 16 + 0x2d,
		(by - s.f[9] * sy),
		0x10,
		0xee,
		0x10
	);
}

/* --- d2_DrawYellowHistoryGraph.c --- */
/* SIZE 0x14 */
typedef GRAPH_SAMPLE Sample;

extern GRAPH_SAMPLE gm_CityHistorySamples[16];

/* ADDRESS: GOLDDETL 0x005b51e0 */
/* ADDRESS: GOLDDE 0x005c7560 */
void d2_DrawYellowHistoryGraph(GRAPH_VALUE cur, int w, int h)
{
	int step;
	float scale;
	float base;
	int x;
	int nx;
	int i;
	float previous;
	float sample;

	step = (w - 0x69) / 16;
	scale = (h - 0x1e);
	base = (h - 0x16);
	x = 0x2d;
	for (i = 1; i < 16; i++) {
		previous = (((gm_CityHistorySamples[i - 1].a) > 0.0 ? (gm_CityHistorySamples[i - 1].a) : 0.0));
		sample = (((gm_CityHistorySamples[i].a) > 0.0 ? (gm_CityHistorySamples[i].a) : 0.0));
		nx = x + step;
		d2_DrawLine(x, (base - previous * scale), nx, (base - sample * scale), 0xee, 0xee, 0x10);
		x = nx;
	}
	previous = (((gm_CityHistorySamples[15].a) > 0.0 ? (gm_CityHistorySamples[15].a) : 0.0));
	sample = (((cur.a) > 0.0 ? (cur.a) : 0.0));
	d2_DrawLine(
		step * 15 + 0x2d,
		(base - previous * scale),
		step * 16 + 0x2d,
		(base - sample * scale),
		0xee,
		0xee,
		0x10
	);
}

/* --- d2_DrawMagentaHistoryGraph.c --- */
/* SIZE 0x14 */
typedef GRAPH_SAMPLE Sample;

/* ADDRESS: GOLDDETL 0x005b5330 */
/* ADDRESS: GOLDDE 0x005c76b0 */
void d2_DrawMagentaHistoryGraph(GRAPH_VALUE cur, int w, int h)
{
	int step;
	float scale;
	float base;
	int x;
	int nx;
	int i;
	float prevValue;
	float nextValue;

	step = (w - 0x69) / 16;
	scale = (h - 0x1e);
	base = (h - 0x16);
	x = 0x2d;
	for (i = 1; i < 16; i++) {
		prevValue =
			(((gm_CityHistorySamples[i - 1].missing_residence_rate) > 0.0
				  ? (gm_CityHistorySamples[i - 1].missing_residence_rate)
				  : 0.0));
		nextValue =
			(((gm_CityHistorySamples[i].missing_residence_rate) > 0.0
				  ? (gm_CityHistorySamples[i].missing_residence_rate)
				  : 0.0));
		nx = x + step;
		d2_DrawLine(x, (base - prevValue * scale), nx, (base - nextValue * scale), 0xee, 0x10, 0xee);
		x = nx;
	}
	prevValue =
		(((gm_CityHistorySamples[15].missing_residence_rate) > 0.0 ? (gm_CityHistorySamples[15].missing_residence_rate)
																   : 0.0));
	nextValue = (((cur.c) > 0.0 ? (cur.c) : 0.0));
	d2_DrawLine(
		step * 15 + 0x2d,
		(base - prevValue * scale),
		step * 16 + 0x2d,
		(base - nextValue * scale),
		0xee,
		0x10,
		0xee
	);
}

/* --- d2_DrawRedHistoryGraph.c --- */
/* SIZE 0x14 */
typedef GRAPH_SAMPLE Sample;

/* ADDRESS: GOLDDETL 0x005b5480 */
/* ADDRESS: GOLDDE 0x005c7800 */
void d2_DrawRedHistoryGraph(GRAPH_VALUE cur, int w, int h)
{
	int step;
	float scale;
	float base;
	int x;
	int nx;
	int i;
	float prevValue;
	float nextValue;
	float maxValue;

	step = (w - 0x69) / 16;
	maxValue = -1.0f;
	for (i = 0; i < 16; i++) {
		if (gm_CityHistorySamples[i].d > maxValue) {
			maxValue = gm_CityHistorySamples[i].d;
		}
	}
	scale = (h - 0x1e);
	base = (h - 0x16);
	x = 0x2d;
	for (i = 1; i < 16; i++) {
		prevValue = (((gm_CityHistorySamples[i - 1].b) > 0.0 ? (gm_CityHistorySamples[i - 1].b) : 0.0));
		nextValue = (((gm_CityHistorySamples[i].b) > 0.0 ? (gm_CityHistorySamples[i].b) : 0.0));
		nx = x + step;
		d2_DrawLine(x, (base - prevValue * scale), nx, (base - nextValue * scale), 0xee, 0x10, 0x10);
		x = nx;
	}
	prevValue = (((gm_CityHistorySamples[15].b) > 0.0 ? (gm_CityHistorySamples[15].b) : 0.0));
	nextValue = (((cur.b) > 0.0 ? (cur.b) : 0.0));
	d2_DrawLine(
		step * 15 + 0x2d,
		(base - prevValue * scale),
		step * 16 + 0x2d,
		(base - nextValue * scale),
		0xee,
		0x10,
		0x10
	);
}

/* --- d2_DrawCityHistoryCharts.c --- */
/* Native chart code updates only the low byte of the plot radius. */

typedef struct {
	int f[10];
} Arg;

typedef struct {
	float f[10];
} DLG_66_Gfx;

typedef struct {
	char out[12];
	int src[4];
	char buf[0x10];
} Loc;

int d2_MeasureTextWidth(char*, int);
void gm_PackGameTime(int*, char*);

/* ADDRESS: GOLD 0x005c7ac0 */
/* ADDRESS: GOLDTL 0x005d3d90 */
/* ADDRESS: GOLDDETL 0x005b55f0 */
/* ADDRESS: GOLDDE 0x005c7970 */
void d2_DrawCityHistoryCharts(unsigned short flags, DLG_66_Gfx g, int win)
{
	unsigned char saved;
	int m;
	int h;
	Loc loc;
	int w;
	int step;
	int i;
	int n;
	int id;
	int x1;
	int x2;
	int d;
	float y;

	m = 0;
	saved = (*(unsigned char*) &d2_PlotRadius);
	d2_ClearPaintbox();
	d2_ClearWindowChildren(win, 1);
	(*(unsigned char*) &d2_PlotRadius) = 1;
	w = (((D2_GUI_WINDOW*) ((char*) ((Win_1015f40*) d2_FramePool.d2_Windows) + (win) *D2_WINDOW_SIZE))->width);
	h = (((D2_GUI_WINDOW*) ((char*) ((Win_1015f40*) d2_FramePool.d2_Windows) + (win) *D2_WINDOW_SIZE))->height);
	step = (w - 0x69) / 16;
	if (flags & 1) {
		m = d2_DrawHistoryGraph(*(Arg5d36*) &g, w - 1, h);
	}
	(*(unsigned char*) &d2_PlotRadius) = 1;
	if (flags & 2) {
		d2_DrawMoodHistoryGraph(*(MOOD_GRAPH_VALUES*) &g, w - 1, h);
	}
	if (flags & 4) {
		d2_DrawRedHistoryGraph(*(GRAPH_VALUE*) &g, w - 1, h);
	}
	if (flags & 8) {
		d2_DrawYellowHistoryGraph(*(GRAPH_VALUE*) &g, w - 1, h);
	}
	if (flags & 0x10) {
		d2_DrawMagentaHistoryGraph(*(GRAPH_VALUE*) &g, w - 1, h);
	}
	(*(unsigned char*) &d2_PlotRadius) = 0;
	d2_DrawLine(0x2d, 8, 0x2d, h - 0x13, 0x10, 0x10, 0x10);
	d2_DrawLine(0x2d, h - 0x13, w - 0x3b, h - 0x13, 0x10, 0x10, 0x10);
	y = (float) h - 30.0f;
	for (i = 0; i < 4; i++) {
		float t = (float) i * 0.25f;
		n = (t * y + 8.0f);
		d2_DrawLine(0x28, n, 0x2d, n, 0x10, 0x10, 0x10);
	}
	for (i = 0, n = 0x64; n > 0; i++, n -= 0x19) {
		float t = (float) i * 0.25f;
		io_FormatTextBuffer(loc.buf, (int) "%i%", n);
		id = d2_ShowTxt(3, (t * y + 5.0f), loc.buf, d2_CurrentWindowId);
		(((D2_GUI_CONTROL*) d2_GuiElementTable)[id].width) = 0x23;
		(((D2_GUI_CONTROL*) d2_GuiElementTable)[id].value_070) = 1;
	}
	if (m != 0) {
		x1 = w - 0x3c;
		d2_DrawLine(x1, 8, x1, h - 0x13, 0x10, 0x10, 0x10);
		x2 = w - 0x37;
		d2_DrawLine(x2, 8, x1, 8, 0x10, 0x10, 0x10);
		d2_DrawLine(x2, (h - 0x1e) / 2 + 8, x1, (h - 0x1e) / 2 + 8, 0x10, 0x10, 0x10);
		io_FormatTextBuffer(loc.buf, (int) "%i", m);
		d = d2_MeasureTextWidth(loc.buf, 0x55) + 2;
		id = d2_ShowTxt(w - 0x3c, 5, loc.buf, d2_CurrentWindowId);
		(((D2_GUI_CONTROL*) d2_GuiElementTable)[id].width) = d;
		(((D2_GUI_CONTROL*) d2_GuiElementTable)[id].value_070) = 1;
		io_FormatTextBuffer(loc.buf, (int) "%i", m / 2);
		id = d2_ShowTxt(w - 0x3c, (h - 0x1e) / 2 + 5, loc.buf, d2_CurrentWindowId);
		(((D2_GUI_CONTROL*) d2_GuiElementTable)[id].width) = d;
		(((D2_GUI_CONTROL*) d2_GuiElementTable)[id].value_070) = 1;
	}
	loc.src[0] = gm_ClockTimestampNow.a;
	loc.src[1] = *(int*) ((char*) &gm_ClockTimestampNow + 0x4);
	loc.src[2] = (*(int*) ((char*) &gm_ClockTimestampNow + 0x8));
	*(short*) ((char*) loc.src + 0xc) = (*(short*) ((char*) &gm_ClockTimestampNow + 0xc));
	gm_PackGameTime(loc.src, loc.out);
	if (loc.out[1] == 1) {
		io_FormatTextBuffer(loc.buf, (int) "%i", *(short*) (loc.out + 2));
		d = d2_MeasureTextWidth(loc.buf, 0x55);
		id = d2_ShowTxt(step * 16 + 0x2d, h - 0xd, loc.buf, d2_CurrentWindowId);
		(((D2_GUI_CONTROL*) d2_GuiElementTable)[id].width) = d;
	}
	loc.src[0]--;
	gm_PackGameTime(loc.src, loc.out);
	for (i = 0xf; i > 0; i--) {
		n = step * i + 0x2d;
		d2_DrawLine(n, h - 0x13, n, h - 0x10, 0x10, 0x10, 0x10);
		if (loc.out[1] == 1) {
			io_FormatTextBuffer(loc.buf, (int) "%i", *(short*) (loc.out + 2));
			d = d2_MeasureTextWidth(loc.buf, 0x55);
			id = d2_ShowTxt(step * i + 0x2d, h - 0xd, loc.buf, d2_CurrentWindowId);
			(((D2_GUI_CONTROL*) d2_GuiElementTable)[id].width) = d;
			d2_DrawLine(n, h - 0x13, n, h - 0xd, 0x10, 0x10, 0x10);
		}
		loc.src[0]--;
		gm_PackGameTime(loc.src, loc.out);
	}
	if (loc.out[1] == 1) {
		io_FormatTextBuffer(loc.buf, (int) "%i", *(short*) (loc.out + 2));
		d = d2_MeasureTextWidth(loc.buf, 0x55);
		id = d2_ShowTxt(0x2d, h - 0xd, loc.buf, d2_CurrentWindowId);
		(((D2_GUI_CONTROL*) d2_GuiElementTable)[id].width) = d;
	}
	(*(unsigned char*) &d2_PlotRadius) = saved;
}

/* --- d2_RunStadtStatistikDialog.c --- */
#if defined(REBREW_GOLD)
typedef struct DLG_67_Gfx {
	float f[10];
} DLG_67_Gfx;

typedef struct Ctrl {
	char pad0[0x48];
	int value_048;
	int disabled;
	char pad50[0x29c];
} Ctrl;

typedef struct CityEntry {
	char pad[0x2f4];
} CityEntry;

typedef short D2_TEXT_COORD;

extern unsigned char gm_ActiveTownIndex;

int d2_TutorialAllowsFlag(int a1);
void d2_DispatchTutorialInput(int a, int b, int c, int d);
void d2_SetOverlayAnimation(int unused_arg, int resource_id);
float gm_GetCityStatsSummary(char* p);
int d2_ShowTxt(D2_TEXT_COORD x, D2_TEXT_COORD y, char* text, int win);
void d2_SetElementValue(int id, ...);
int d2_GetControlValue(int slot);
/* ADDRESS: GOLD 0x005c8050 */
/* ADDRESS: GOLDDE 0x005c7f00 */
void d2_RunStadtStatistikDialog(void)
{
	unsigned char colors[15];
	int y;
	unsigned char* cp;
	int dlg;
	DLG_67_Gfx gfx;
	int items[5];
	char buf[256];
	int row;
	int n;
	int flag;
	int j;
	int count;
	int i;

	colors[0] = 0x33;
	colors[1] = 0x33;
	colors[2] = 0x33;
	colors[3] = 0x10;
	colors[4] = 0xee;
	colors[5] = 0x10;
	colors[6] = 0xee;
	colors[7] = 0x10;
	colors[8] = 0x10;
	colors[9] = 0xee;
	colors[10] = 0xee;
	colors[11] = 0x00;
	colors[12] = 0xee;
	colors[13] = 0x10;
	colors[14] = 0xee;
	if (d2_CityStatsSeriesMask == 0) {
		d2_CityStatsSeriesMask = 1;
	}
	if (!d2_TutorialAllowsFlag(0x10)) {
		return;
	}
	d2_DispatchTutorialInput(0x0c, 0, 0, 0);
	dlg = d2_LoadForm(0, 0, "panel\\statistik_stadt");
	d2_SetOverlayAnimation(0, 0);
	d2_CenterDialogWindows((int) dlg);
	d2_SetForm((int) dlg, 1);
	io_AppendText(
		(char*) 0x1f0e,
		(char*) &((struct CityEntry*) ((char*) &gm_TownBaseBlock + 0x20))[gm_ActiveTownIndex],
		&(*(int*) (&gm_ClockTimestampNow))
	);
	gm_GetCityStatsSummary((char*) gfx.f);
	d2_SetForm((int) dlg, 2);
	io_AppendText((char*) 0x1f14, (int) gm_CityPopulation);
	n = (int) ((gfx.f[9] + 1.0) * 2.5);
	if (n > 4) {
		n = 4;
	}
	io_AppendText((char*) 0x1f15, n + 0x1f16);
	n = (int) (gfx.f[2] * 5.0f);
	if (n > 4) {
		n = 4;
	}
	io_AppendText((char*) 0x1f1b, n + 0x1f1c);
	io_AppendText((char*) 0x1f21, (int) (gfx.f[1] * 100.0f > 0.0 ? gfx.f[1] * 100.0f : 0.0));
	n = (int) ((gfx.f[3] > 0.0 ? gfx.f[3] : 0.0) * 100.0);
	io_AppendText((char*) 0x1f22, n);
	d2_SetForm((int) dlg, 3);
	d2_DrawCityHistoryCharts(d2_CityStatsSeriesMask, *(DLG_66_Gfx*) &gfx, d2_CurrentWindowId);
	d2_SetForm((int) dlg, 4);
	for (row = 0; row < 5; row++) {
		flag = (1 << row) & (unsigned short) (*(int*) &d2_CityStatsSeriesMask);
		flag = flag != 0;
		n = d2_AddElementToWindow(5, row * 30 + 5, 0, d2_CurrentWindowId);
		items[row] = n;
		io_FormatTextBuffer(buf, row + 0x1f25);
		d2_ShowTxt(0x19, row * 30 + 4, buf, d2_CurrentWindowId);
		((struct Ctrl*) d2_GuiElementTable)[n].disabled = 1;
		((struct Ctrl*) d2_GuiElementTable)[n].value_048 = 1;
		d2_SetElementValue(n, flag);
		for (j = 0; j < 10; j++) {
			d2_DrawLine(
				((GOLD_GUI_WINDOW*) d2_FramePool.d2_Windows)[d2_CurrentWindowId].width - 1,
				row * 30 + 9 + j,
				((GOLD_GUI_WINDOW*) d2_FramePool.d2_Windows)[d2_CurrentWindowId].width - 0xb,
				row * 30 + 9 + j,
				colors[row * 3],
				colors[row * 3 + 1],
				colors[row * 3 + 2]
			);
		}
	}
	d2_MouseInputTables.d2_DialogButtonAction = -1;
	do {
		if (d2_MouseInputTables.d2_DialogButtonAction != -1) {
			d2_CityStatsSeriesMask = 0;
			for (i = 0; i < 5; i++) {
				d2_CityStatsSeriesMask |= d2_GetControlValue(items[i]) ? (1 << i) : 0;
			}
			d2_SetForm((int) dlg, 3);
			d2_DrawCityHistoryCharts(d2_CityStatsSeriesMask, *(DLG_66_Gfx*) &gfx, d2_CurrentWindowId);
		}
		if ((*(int*) ((char*) &io_MouseTable + 0x40)) != 0) {
			d2_DialogCloseRequested = 1;
		}
	} while (main_RunFrameLoop((int) d2_RunStadtStatistikDialog, 0x657c7) != 0);
	d2_DestroyForm((int) dlg);
	d2_DispatchTutorialInput(0x0c, 0, 1, 0);
}
#else
/* Float block handed to d2_DrawCityHistoryCharts and filled by gm_GetCityStatsSummary. */
typedef struct DLG_67_Gfx {
	float f[10];
} DLG_67_Gfx;
/* SIZE 0x28 */

/* Draw entity: 0x2f4 bytes in the g_1015ea0 table. */
typedef struct DLG_67_Ent {
	char pad0[0x58];
	int x58; /* 0x058 */
	int x5c; /* 0x05c */
	char pad60[0x294];
} DLG_67_Ent;
/* SIZE 0x2f4 */

extern unsigned short d2_CityStatsSeriesMask;

int d2_TutorialAllowsFlag(int a);
void d2_DispatchTutorialInput(int a, int b, int c, int d);
void d2_SetOverlayAnimation(int a, int b);
float gm_GetCityStatsSummary(DLG_67_Gfx* g);
int d2_GetControlValue(int id);
/* ADDRESS: GOLDTL 0x005d42e0 */
/* ADDRESS: GOLDDETL 0x005b5b40 */
void d2_RunStadtStatistikDialog(void)
{
	unsigned char colors[15];
	char* dlg;
	DLG_67_Gfx gfx;
	int items[5];
	char buf[256];
	int row;
	int i;
	int n;
	int j;
	int mask;

	colors[0] = 0x33;
	colors[1] = 0x33;
	colors[2] = 0x33;
	colors[3] = 0x10;
	colors[4] = 0xee;
	colors[5] = 0x10;
	colors[6] = 0xee;
	colors[7] = 0x10;
	colors[8] = 0x10;
	colors[9] = 0xee;
	colors[10] = 0xee;
	colors[11] = 0x00;
	colors[12] = 0xee;
	colors[13] = 0x10;
	colors[14] = 0xee;
	if (d2_CityStatsSeriesMask == 0) {
		d2_CityStatsSeriesMask = 1;
	}
	if (!d2_TutorialAllowsFlag(0x10)) {
		return;
	}
	d2_DispatchTutorialInput(0xc, 0, 0, 0);
	dlg = (char*) d2_LoadForm(0, 0, "panel\\statistik_stadt");
	d2_SetOverlayAnimation(0, 0);
	d2_CenterDialogWindows((int) dlg);
	d2_SetForm((int) dlg, 1);
	io_AppendText(
		(char*) (0x1f0e),
		(int) gm_ActiveTownIndex * 0x2f4 + (int) ((char*) gm_TownBaseBlock.gm_TownTable + 0x20),
		(int) &gm_ClockTimestampNow
	);
	gm_GetCityStatsSummary(&gfx);
	d2_SetForm((int) dlg, 2);
	io_AppendText((char*) (0x1f14), (int) gm_CityPopulation);
	n = ((gfx.f[9] + 1.0) * 2.5);
	if (n > 4) {
		n = 4;
	}
	io_AppendText((char*) (0x1f15), n + 0x1f16);
	n = (gfx.f[2] * 5.0f);
	if (n > 4) {
		n = 4;
	}
	io_AppendText((char*) (0x1f1b), n + 0x1f1c);
	io_AppendText((char*) (0x1f21), (int) (gfx.f[1] * 100.0f > 0.0 ? gfx.f[1] * 100.0f : 0.0));
	n = ((gfx.f[3] > 0.0 ? gfx.f[3] : 0.0) * 100.0);
	io_AppendText((char*) (0x1f22), n);
	d2_SetForm((int) dlg, 3);
	d2_DrawCityHistoryCharts(d2_CityStatsSeriesMask, *(DLG_66_Gfx*) &gfx, d2_CurrentWindowId);
	d2_SetForm((int) dlg, 4);
	for (row = 0; row < 5; row++) {
		mask = (1 << row) & (unsigned short) *(int*) &d2_CityStatsSeriesMask;
		mask = mask != 0;
		n = (int) d2_AddElementToWindow(5, row * 30 + 5, 2, d2_CurrentWindowId);
		items[row] = n;
		io_FormatTextBuffer(buf, row + 0x1f25);
		d2_ShowTxt(0x19, row * 30 + 4, buf, d2_CurrentWindowId);
		(((D2_GUI_CONTROL*) d2_GuiElementTable)[n].value_05c) = 1;
		(((D2_GUI_CONTROL*) d2_GuiElementTable)[n].value_058) = 1;
		d2_SetElementValue(n, mask);
		for (j = 0; j < 10; j++) {
			((void (*)(int, int, int, int, unsigned char, unsigned char, unsigned char)) d2_DrawLine)(
				(((D2_GUI_WINDOW*) ((char*) ((Win_1015f40*) d2_FramePool.d2_Windows) +
									(d2_CurrentWindowId) *D2_WINDOW_SIZE))
					 ->width) -
					1,
				row * 30 + 9 + j,
				(((D2_GUI_WINDOW*) ((char*) ((Win_1015f40*) d2_FramePool.d2_Windows) +
									(d2_CurrentWindowId) *D2_WINDOW_SIZE))
					 ->width) -
					0xb,
				row * 30 + 9 + j,
				colors[row * 3],
				colors[row * 3 + 1],
				colors[row * 3 + 2]
			);
		}
	}
	d2_MouseInputTables.d2_DialogButtonAction = -1;
	for (;;) {
		if (d2_MouseInputTables.d2_DialogButtonAction != -1) {
			d2_CityStatsSeriesMask = 0;
			for (i = 0; i < 5; i++) {
				d2_CityStatsSeriesMask |= d2_GetControlValue(items[i]) ? (1 << i) : 0;
			}
			d2_SetForm((int) dlg, 3);
			d2_DrawCityHistoryCharts(d2_CityStatsSeriesMask, *(DLG_66_Gfx*) &gfx, d2_CurrentWindowId);
		}
		if ((*(int*) ((char*) &io_MouseTable.io_ActiveCursorX + 0x20)) != 0) {
			d2_DialogCloseRequested = 1;
		}
		if (!main_RunFrameLoop((int) d2_RunStadtStatistikDialog, 0x657c7)) {
			break;
		}
	}
	d2_DestroyForm((int) dlg);
	d2_DispatchTutorialInput(0xc, 0, 1, 0);
}
#endif

#if !defined(REBREW_GOLD)
/* --- d2_RunPlayerRankingDialog.c --- */

/* SIZE 0x24 */
typedef struct {
	unsigned short id;
	char pad2[0x1a];
	float f1c;
	int f20;
} DLG_68_Entry;

/* SIZE 0x21c */
typedef struct {
	char pad0[0x54];
	int f54;
	char pad58[0x1c4];
} DLG_68_House;

/* SIZE 0x2f4 */
typedef struct {
	char pad0[0x5c];
	int shown;
	char pad60[0x170];
	int style;
	char pad1d4[0x11c];
	DLG_68_House* house;
} DLG_68_Slot;

void gm_RankPlayers(int*, DLG_68_Entry*);
int d2_TutorialAllowsFlag(int);

/* ADDRESS: GOLDDETL 0x005b5f30 */
void d2_RunPlayerRankingDialog(void)
{
	int count;
	int dlg;
	int cols[8];
	char text[0x100];
	DLG_68_Entry list[8];
	int i;
	int fl;
	int h;
	int v;

	cols[0] = 0x8f;
	cols[1] = 0x95;
	cols[2] = 0x9b;
	cols[3] = 0xa1;
	cols[4] = 0xa7;
	cols[5] = 0xad;
	cols[6] = 0xb3;
	cols[7] = 0xb9;
	gm_RankPlayers(&count, list);
	if (count == 0) {
		return;
	}
	if (!d2_TutorialAllowsFlag(4)) {
		return;
	}
	d2_DispatchTutorialInput(10, 0, 0, 0);
	if (count <= 6) {
		dlg = d2_LoadForm(0, 0, "panel\\pcompare4plus6");
	}
	else {
		dlg = d2_LoadForm(0, 0, "panel\\pcompare8");
	}
	d2_SetOverlayAnimation(0, 0);
	d2_CenterDialogWindows(dlg);
	d2_SetForm((int) dlg, 1);
	io_AppendText((char*) (0x1f35));
	d2_SetForm((int) dlg, 2);
	for (i = 0; i < count; i++) {
		fl = (list[i].f1c * 100.0f);
		h = d2_AddElementToWindow(
			0x28,
			(count <= 4 ? 0x50 : 0x3a) * i + (count <= 4 ? 0x14 : 2),
			((DLG_68_House*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[list[i].id].f54,
			d2_CurrentWindowId
		);
		(*&((D2_CONTROL_TL*) d2_GuiElementTable)[h].value_05c) = 1;
		(*&((D2_CONTROL_TL*) d2_GuiElementTable)[h].flags_1d0) = 3;
		(*(DLG_68_House**) &((D2_CONTROL_TL*) d2_GuiElementTable)[h].associated_object) =
			&((DLG_68_House*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[list[i].id];
		io_FormatTextBuffer(text, (int) "%1N3", list[i].id);
		d2_ShowCenteredText(
			(int) text,
			0x36,
			(count <= 4 ? 0x50 : 0x3a) * i + (count <= 4 ? 0x14 : 2) + 0x22,
			0x12c,
			0x56
		);
		v = MIN(MAX(((DLG_68_House*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[list[i].id].f54 - 0x59a, 0), 7);
		h = d2_AddWindowValueGauge(
			0x5a,
			(count <= 4 ? 0x50 : 0x3a) * i + (count <= 4 ? 0x14 : 2) + 7,
			0x12c,
			0,
			0x64,
			cols[v],
			0x42,
			d2_CurrentWindowId
		);
		d2_SetElementValue(h, 0, 0x64, fl);
		io_FormatTextBuffer(text, (int) "%i", list[i].f20);
		d2_ShowCenteredText((int) text, 0x1f4, (count <= 4 ? 0x50 : 0x3a) * i + (count <= 4 ? 0x14 : 2), 0xc8, 0x55);
	}
	d2_MouseInputTables.d2_DialogButtonAction = -1;
	do {
		if ((*(int*) ((char*) &io_MouseTable.io_ActiveCursorX + 0x20)) != 0) {
			d2_DialogCloseRequested = 1;
		}
	} while (main_RunFrameLoop((int) d2_RunPlayerRankingDialog, 0x657c7) != 0);
	d2_DestroyForm(dlg);
	d2_DispatchTutorialInput(10, 0, 1, 0);
}

#endif

/* --- d2_ShowPrivilegien.c --- */
/* Handler control block handed to the privilege callbacks. */
typedef struct DLG_69_Query {
	int kind;         /* 0x000 */
	char pad4[0x10];  /* 0x004 */
	char name[0x208]; /* 0x014 */
	char* p;          /* 0x21c */
} DLG_69_Query;
/* SIZE 0x220 */

/* DLG_69_House record in the g_7f4ca0 slot table. */
typedef struct DLG_69_House {
	char pad0[4];               /* 0x000 */
	int f4;                     /* 0x004 */
	char pad8[0x1b1 - 8];       /* 0x008 */
	unsigned char f1b1;         /* 0x1b1 */
	char pad1b2[0x1c8 - 0x1b2]; /* 0x1b2 */
	int f1c8;                   /* 0x1c8 */
	char pad1cc[0x21c - 0x1cc]; /* 0x1cc */
} DLG_69_House;
/* SIZE 0x21c */

/* Display record in the g_1015ea0 table. */
typedef struct DLG_69_Slot {
	char pad0[0x4c];          /* 0x000 */
	int f4c;                  /* 0x04c */
	char pad50[0x60 - 0x50];  /* 0x050 */
	int f60;                  /* 0x060 */
	char pad64[0x2f4 - 0x64]; /* 0x064 */
} DLG_69_Slot;
/* SIZE 0x2f4 */

#if defined(REBREW_GOLD)
/* SIZE 0x24 */
typedef struct {
	unsigned short id;
	char pad2[0x1a];
	float f1c;
	int f20;
} D2_COMPARE_ENTRY;

/* SIZE 0x21c */
typedef struct {
	char pad0[0x54];
	int f54;
	char pad58[0x1c4];
} D2_COMPARE_HOUSE;

/* SIZE 0x2ec */
typedef struct {
	char pad0[0x4c];
	int shown;
	char pad50[0x170];
	int style;
	char pad1c4[0x124];
	D2_COMPARE_HOUSE* house;
} D2_COMPARE_SLOT;

void gm_RankPlayers(int* pn, void* rowsArg);
int d2_AddWindowValueGauge(int x, int y, int barLength, int value, int maxValue, int resourceId, int flags, int win);

/* ADDRESS: GOLD 0x005c8440 */
/* ADDRESS: GOLDDE 0x005c82f0 */
void d2_RunCompareDialog(void)
{
	int count;
	int dlg;
	int cols[8];
	char text[0x100];
	D2_COMPARE_ENTRY list[8];
	int i;
	int fl;
	int h;
	int v;

	cols[0] = 0x8f;
	cols[1] = 0x95;
	cols[2] = 0x9b;
	cols[3] = 0xa1;
	cols[4] = 0xa7;
	cols[5] = 0xad;
	cols[6] = 0xb3;
	cols[7] = 0xb9;
	gm_RankPlayers(&count, list);
	if (count == 0) {
		return;
	}
	if (!d2_TutorialAllowsFlag(4)) {
		return;
	}
	d2_DispatchTutorialInput(10, 0, 0, 0);
	if (count <= 6) {
		dlg = d2_LoadForm(0, 0, "panel\\pcompare4plus6");
	}
	else {
		dlg = d2_LoadForm(0, 0, "panel\\pcompare8");
	}
	d2_SetOverlayAnimation(0, 0);
	d2_CenterDialogWindows(dlg);
	d2_SetForm(dlg, 1);
	io_AppendText((char*) (0x1f35));
	d2_SetForm(dlg, 2);
	for (i = 0; i < count; i++) {
		fl = (list[i].f1c * 100.0f);
		h = d2_AddElementToWindow(
			0x28,
			(count <= 4 ? 0x50 : 0x3a) * i + (count <= 4 ? 0x14 : 2),
			((D2_COMPARE_HOUSE*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[list[i].id].f54,
			d2_CurrentWindowId
		);
		((D2_COMPARE_SLOT*) d2_GuiElementTable)[h].shown = 1;
		((D2_COMPARE_SLOT*) d2_GuiElementTable)[h].style = 3;
		((D2_COMPARE_SLOT*) d2_GuiElementTable)[h].house =
			&((D2_COMPARE_HOUSE*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[list[i].id];
		io_FormatTextBuffer(text, (int) "%1N3", list[i].id);
		d2_ShowCenteredText(
			(int) text,
			0x36,
			(count <= 4 ? 0x50 : 0x3a) * i + (count <= 4 ? 0x14 : 2) + 0x22,
			0x12c,
			0x56
		);
		v = ((((((D2_COMPARE_HOUSE*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[list[i].id].f54 - 0x59a) > 0)
				  ? (((D2_COMPARE_HOUSE*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[list[i].id].f54 - 0x59a)
				  : 0) < 7)
				? (((((D2_COMPARE_HOUSE*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[list[i].id].f54 - 0x59a) > 0)
					   ? (((D2_COMPARE_HOUSE*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[list[i].id].f54 - 0x59a)
					   : 0)
				: 7;
		h = d2_AddWindowValueGauge(
			0x5a,
			(count <= 4 ? 0x50 : 0x3a) * i + (count <= 4 ? 0x14 : 2) + 7,
			0x12c,
			0,
			0x64,
			cols[v],
			0x42,
			d2_CurrentWindowId
		);
		d2_SetElementValue(h, 0, 0x64, fl);
		io_FormatTextBuffer(text, (int) "%i", list[i].f20);
		d2_ShowCenteredText((int) text, 0x1f4, (count <= 4 ? 0x50 : 0x3a) * i + (count <= 4 ? 0x14 : 2), 0xc8, 0x55);
	}
	d2_MouseInputTables.d2_DialogButtonAction = -1;
	do {
		if ((*(int*) ((char*) &io_MouseTable.io_ActiveCursorX + 0x20)) != 0) {
			d2_DialogCloseRequested = 1;
		}
	} while (main_RunFrameLoop((int) d2_RunCompareDialog, 0x657c7) != 0);
	d2_DestroyForm(dlg);
	d2_DispatchTutorialInput(10, 0, 1, 0);
}
#endif

int gm_CheckPrivilege(int, char*, DLG_69_Query*);
void d2_ShowPrivilegMessage(char*, int, int);
/* ADDRESS: GOLDTL 0x005d4a20 */
/* ADDRESS: GOLDDETL 0x005b6280 */
/* ADDRESS: GOLD 0x005c8790 */
/* ADDRESS: GOLDDE 0x005c8640 */
void d2_ShowPrivilegien(void)
{
	int mode;
	char* dlg;
	int i;
	char* prev;
	int r;
	int h;
	int win;
	HE_ACTION_RECORD* e;
	int changed;
	int count;
	ENTITY_SLOT* ptr;
	int sel;
	unsigned now;
	char fmt[8] = "%ia[%s]";
	DLG_69_Query q;
	int state[0x3a];
	int keys[0x3a];

	/* gold */
	sel = -1;
	mode = 2;
	ptr = 0;
	if (((DLG_69_House*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[gm_LocalPlayerSlot].f1b1 != 0) {
		d2_ShowPrivilegMessage((*(char**) ((char*) txt_TextTable.txt_TextEntries + 0x737c)), 0, 0x657c7);
		return;
	}
	if (!d2_TutorialAllowsFlag(2)) {
		return;
	}
	d2_DispatchTutorialInput(8, 0, 0, 0);
	for (i = 0; i < 0x88; i++) {
		((int*) &q)[i] = 0;
	}
	q.kind = 1;
	dlg = (char*) d2_LoadForm(0, 0, "panel\\privilegien");
	d2_SetOverlayAnimation(0, 0);
	d2_CenterDialogWindows((int) dlg);
	changed = 1;
	for (i = 0; i < 0x3a; i++) {
		state[i] = 1;
	}
	d2_MouseInputTables.d2_DialogButtonAction = -1;
	now = gm_GameTicks;
	do {
		count = 0;
		if (now <= (unsigned) gm_GameTicks || changed) {
			now = (unsigned) gm_GameTicks + 500;
			prev = (char*) ptr;
			if (((((DLG_69_House*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[gm_LocalPlayerSlot].f1c8) & 0x100) !=
					0 ||
				ptr != 0) {
				e = (void*) he_StartHandlungSearch(1, 0, 0x45);
				while (e != 0) {
					if (e->f_ac.s32 ==
						((DLG_69_House*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[gm_LocalPlayerSlot].f4) {
						ptr = gm_LookupEntityRecordById(e->f_b0);
						goto have;
					}
					e = (void*) he_fn_Handlung();
				}
				ptr = 0;
			}
		have:
			q.p = (char*) ptr;
			if (ptr != prev || (ptr == 0 && (q.kind == 2 || sel != -1))) {
				changed = 1;
				mode = 2;
			}
			if (mode == 2) {
				q.kind = 1;
			}
			else {
				q.kind = 2;
			}
			for (i = 0; i < 0x3a; i++) {
				r = gm_CheckPrivilege(
					i,
					(char*) &((DLG_69_House*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[gm_LocalPlayerSlot],
					&q
				);
				if (r != state[i]) {
					changed = 1;
				}
				state[i] = r;
			}
			if (changed) {
				changed = 0;
				d2_SetForm((int) dlg, 2);
				io_AppendText((char*) ((int) str_dollar_C));
				sel = -1;
				win = d2_CurrentWindowId * D2_WINDOW_SIZE;
#if defined(REBREW_GOLD)
				*(int*) (win + (int) ((char*) ((GOLD_GUI_WINDOW*) d2_FramePool.d2_Windows) + 0x244)) = 0;
				*(int*) (win + (int) ((char*) ((GOLD_GUI_WINDOW*) d2_FramePool.d2_Windows) + 0x248)) = 0;
#else
				*(int*) (win + (int) ((GOLD_GUI_WINDOW*) d2_FramePool.d2_Windows) + 0x254) = 0;
				*(int*) (win + (int) ((GOLD_GUI_WINDOW*) d2_FramePool.d2_Windows) + 0x258) = 0;
#endif
				if (mode == 2) {
					d2_SetForm((int) dlg, 1);
					io_AppendText((char*) (0x1cdd));
					if (ptr != 0) {
						d2_SetForm((int) dlg, 3);
						sel =
							d2_GetWindowListItem((int) dlg, 3, io_AppendText((char*) (0x1cdc), ptr->entity_index.u16));
					}
				}
				else if (mode == 10) {
					if (ptr != 0) {
						d2_SetForm((int) dlg, 1);
						io_AppendText((char*) (0x1cde));
						d2_SetForm((int) dlg, 3);
						sel =
							d2_GetWindowListItem((int) dlg, 3, io_AppendText((char*) (0x1cdb), ptr->entity_index.u16));
					}
					else {
						d2_SetForm((int) dlg, 1);
						io_AppendText((char*) (0x1cdd));
						mode = 2;
					}
				}
				d2_SetForm((int) dlg, 2);
				q.kind = mode == 2 ? 1 : 2;
				for (i = 0; i < 0x3a; i++) {
					keys[i] = -1;
					r = gm_CheckPrivilege(
						i,
						(char*) &((DLG_69_House*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[gm_LocalPlayerSlot],
						&q
					);
					state[i] = r;
					if (r == mode) {
						if (count) {
							io_AppendText("$A");
						}
						keys[i] = d2_GetWindowListItem((int) dlg, 2, io_AppendText((char*) ((int) fmt), q.name));
						count++;
					}
					else if (mode == 2 && r == 9) {
						if (count) {
							io_AppendText("$A");
						}
						h = d2_GetWindowListItem((int) dlg, 2, io_AppendText((char*) ((int) fmt), q.name));
						keys[i] = -1;
						(((D2_GUI_CONTROL*) d2_GuiElementTable)[h].disabled) = 1;
						(((D2_GUI_CONTROL*) d2_GuiElementTable)[h].value_060) = 1;
						count++;
					}
				}
				if (count > 9) {
					d2_SetForm((int) dlg, 2);
					win = d2_CurrentWindowId;
					d2_SetForm((int) dlg, 4);
					io_AppendText((char*) ((int) str_dollar_C));
					d2_AddWindowScrollButtons(-1, -1, d2_CurrentWindowId, win, 0x767);
				}
				else {
					d2_SetForm((int) dlg, 4);
					io_AppendText((char*) ((int) str_dollar_C));
				}
			}
		}
		if (d2_MouseInputTables.d2_DialogButtonAction != -1) {
			if (d2_CurrentElementId == sel) {
				changed = 1;
				mode = (mode == 2) ? 10 : 2;
			}
			else {
				for (i = 0; i < 0x3a; i++) {
					if (d2_CurrentElementId == keys[i]) {
						d2_SetFormVisibility((int) dlg, 0);
						q.kind = mode == 2 ? 3 : 4;
						r = gm_CheckPrivilege(
							i,
							(char*) &(
								(DLG_69_House*) ((char*) spiel_ActorSlots.gm_EntitySlotTable)
							)[gm_LocalPlayerSlot],
							&q
						);
						if (r & 0x80) {
							changed = 1;
							state[i] = r & 0xa;
						}
						q.kind = mode == 2 ? 1 : 2;
						d2_SetFormVisibility((int) dlg, 1);
						break;
					}
				}
			}
		}
		if ((*(int*) ((char*) &io_MouseTable.io_ActiveCursorX + 0x20)) != 0) {
			d2_DialogCloseRequested = 1;
		}
	} while (main_RunFrameLoop((int) d2_ShowPrivilegien, 0x657c7) != 0);
	d2_DestroyForm((int) dlg);
	d2_DispatchTutorialInput(8, 0, 1, 0);
}

/* --- d2_ShowMedicusDialog.c --- */

int cm_RequestChangeBits(int, int, int, int, int);
int gm_CureRandomAffliction(unsigned char*);
int d2_CheckActionBlocker(unsigned char*, int);

/* ADDRESS: GOLDDETL 0x005b6800 */
/* ADDRESS: GOLDDE 0x005c8bc0 */
int d2_ShowMedicusDialog(unsigned char* e)
{
	int money;
	int result;
	int dlg;
	char tmp[0x100];
	char text[0x400];
	int half;
	int id;
	int ok;
	int cancel;
	int h;

	result = 2;
	if (e[2] != 6 && e[2] != 7) {
		if (*(int*) (e + 0x194) < 2) {
			return 0;
		}
		half = abs(*(int*) (e + 0x24)) / 2;
		money = (gm_CalcPersonWealth(*(unsigned short*) e) * 0.02f);
		cm_RequestModifyHealth(*(int*) (e + 4), -2);
		cm_RequestChangeBits(*(int*) (e + 4), 0x1c8, 4, 0x40, 0);
		if (gm_RandomMod(2)) {
			cm_RequestMoveCredits(-1, *(int*) (e + 4), gm_ActiveTownIndex, money);
			gm_ApplyEntityHealthDelta(*(unsigned short*) e, half);
			gm_CureRandomAffliction(e);
		}
		return 0x11;
	}
	money = (gm_CalcPersonWealth(*(unsigned short*) e) * 0.02f);
	dlg = d2_LoadForm(0, 0, "privillegien\\medicus");
	d2_SetOverlayAnimation(0, 0);
	d2_CenterDialogWindows(dlg);
	d2_SetForm((int) dlg, 1);
	id = io_AppendText((char*) (0x1d3b), 2, money);
	ok = d2_GetWindowListItem(dlg, 1, id);
	cancel = d2_GetWindowListItem(dlg, 1, id + 1);
	d2_MouseInputTables.d2_DialogButtonAction = -1;
	do {
		if (d2_MouseInputTables.d2_DialogButtonAction != -1) {
			if (d2_CurrentElementId == ok) {
				if (d2_CheckActionBlocker((unsigned char*) e, 2) && gm_CheckEntityStock(e, money, gm_ActiveTownIndex)) {
					cm_RequestModifyHealth(*(int*) (e + 4), -2);
					io_FormatTextBuffer(text, 0x1d3c);
					if (gm_RandomMod(2)) {
						io_FormatTextBuffer(tmp, (int) "%s", 0x1d3d);
						strcat(text, tmp);
						cm_RequestMoveCredits(-1, *(int*) (e + 4), gm_ActiveTownIndex, money);
						gm_CureRandomAffliction(e);
					}
					else {
						io_FormatTextBuffer(tmp, (int) "%s", 0x1d3e);
						strcat(text, tmp);
					}
					ok = -1;
					cancel = -1;
					result = 0x81;
					h = cm_RequestChangeBits(*(int*) (e + 4), 0x1c8, 4, 0x40, 0);
					while (cm_GetCommandStatus(h) == 0) {
						cm_StepCommandQueue();
					}
					d2_ShowModalMessageBox(text, 0);
					d2_DialogCloseRequested = 1;
				}
			}
			else if (d2_CurrentElementId == cancel) {
				d2_DialogCloseRequested = 1;
			}
		}
		if ((*(int*) ((char*) &io_MouseTable.io_ActiveCursorX + 0x20)) != 0) {
			d2_DialogCloseRequested = 1;
		}
	} while (main_RunFrameLoop((int) d2_ShowMedicusDialog, 0x657c7) != 0);
	d2_DestroyForm(dlg);
	return result;
}

/* --- d2_RunDivorceAction.c --- */

int cm_AppendCommandSyncField(unsigned char, unsigned char, short, void*);
void cm_BeginPacketFieldDelta(char*, int);
void cm_RequestModifyHealth(int, int);
int cm_GetCommandStatus(int);

typedef struct {
	int sel;
	int mode;
	int n;
} DivorceDlgSel;

/* ADDRESS: GOLDTL 0x005d52d0 */
/* ADDRESS: GOLDDETL 0x005b6b30 */
/* ADDRESS: GOLDDE 0x005c8ef0 */
int d2_RunDivorceAction(char* p)
{
	float w;
	DivorceDlgSel s;
	ENTITY_SLOT* obj;
	int dlg;
	int m;
	int x;
	int base;

	s.sel = -1;
	s.mode = 0;
	if (((ENTITY_SLOT*) p)->entity_state.u8 != 6 && ((ENTITY_SLOT*) p)->entity_state.u8 != 7) {
		if (((ENTITY_SLOT*) p)->f_194.s32 < 8) {
			return 0x22;
		}
		w = gm_CalcPersonWealth(((ENTITY_SLOT*) p)->entity_index.u16);
		s.n = gm_AccumulateTyped2(p);
		if ((float) s.n / w < 0.12) {
			return 0x22;
		}
		obj = gm_LookupEntityRecordById(((ENTITY_SLOT*) p)->spouse_entity_id);
		cm_RequestModifyHealth(((ENTITY_SLOT*) p)->entity_id.s32, -8);
		cm_BeginPacketFieldDelta(p, ((ENTITY_SLOT*) p)->entity_id.s32);
		cm_AppendCommandSyncField(4, 1, 0x5c, &s.sel);
		cm_RequestChangeAttribute();
		cm_BeginPacketFieldDelta((char*) obj, obj->entity_id.s32);
		cm_AppendCommandSyncField(4, 1, 0x5c, &s.sel);
		cm_AppendCommandSyncField(2, 1, 0x50, &s.sel);
		cm_RequestChangeAttribute();
		m = (w * 0.08);
		x = ((int (*)(int, int, char, int))
				 cm_RequestMoveCredits)(obj->entity_id.s32, ((ENTITY_SLOT*) p)->entity_id.s32, gm_ActiveTownIndex, m);
		while (cm_GetCommandStatus(x) == 0) {
			cm_StepCommandQueue();
		}
		return 0x11;
	}
	w = gm_CalcPersonWealth(((ENTITY_SLOT*) p)->entity_index.u16);
	s.n = (w * 0.08);
	obj = gm_LookupEntityRecordById(((ENTITY_SLOT*) p)->spouse_entity_id);
	dlg = d2_LoadForm(0, 0, "privillegien\\scheidung");
	d2_SetOverlayAnimation(0, 0);
	d2_CenterDialogWindows(dlg);
	d2_SetForm((int) dlg, 1);
	base = 0x114 + (((ENTITY_SLOT*) p)->gender.u8 ? 0xa : 0);
	x = io_AppendText(
		(char*) (0x1d8f),
		base + ((ENTITY_SLOT*) p)->is_active.u8,
		8,
		s.n - (int) (w * -0.04),
		obj->entity_index.u16,
		obj->entity_index.u16
	);
	d2_GetWindowListItem(dlg, 1, x);
	d2_GetWindowListItem(dlg, 1, x + 1);
	d2_MouseInputTables.d2_DialogButtonAction = -1;
	for (;;) {
		if (d2_MouseInputTables.d2_DialogButtonAction != -1) {
			if (d2_MouseInputTables.d2_DialogButtonAction == D2_ACTION_CONFIRM) {
				if (d2_CheckActionBlocker((unsigned char*) p, 8) == 0 ||
					gm_CheckEntityStock(p, s.n, gm_ActiveTownIndex) == 0) {
					goto tail;
				}
				cm_RequestModifyHealth(((ENTITY_SLOT*) p)->entity_id.s32, -8);
				cm_BeginPacketFieldDelta(p, ((ENTITY_SLOT*) p)->entity_id.s32);
				cm_AppendCommandSyncField(4, 1, 0x5c, &s.sel);
				x = ((int (*)(void)) cm_SendSetAttribute)();
				while (cm_GetCommandStatus(x) == 0) {
					cm_StepCommandQueue();
				}
				cm_BeginPacketFieldDelta((char*) obj, obj->entity_id.s32);
				cm_AppendCommandSyncField(4, 1, 0x5c, &s.sel);
				cm_AppendCommandSyncField(2, 1, 0x50, &s.sel);
				x = ((int (*)(void)) cm_SendSetAttribute)();
				while (cm_GetCommandStatus(x) == 0) {
					cm_StepCommandQueue();
				}
				x = ((int (*)(int, int, char, int)) cm_RequestMoveCredits)(
					obj->entity_id.s32,
					((ENTITY_SLOT*) p)->entity_id.s32,
					gm_ActiveTownIndex,
					s.n
				);
				while (cm_GetCommandStatus(x) == 0) {
					cm_StepCommandQueue();
				}
				io_AppendText((char*) ((int) str_dollar_C));
				io_AppendText((char*) (0x1d90));
				d2_DialogCloseRequested = 1;
				s.mode = 0x81;
			}
			else if (d2_MouseInputTables.d2_DialogButtonAction == 1) {
				d2_DialogCloseRequested = 1;
				s.mode = 2;
			}
		}
	tail:
		if ((*(int*) ((char*) &io_MouseTable.io_ActiveCursorX + 0x20)) != 0) {
			d2_DialogCloseRequested = 1;
			s.mode = 2;
		}
		if (main_RunFrameLoop((int) d2_RunDivorceAction, 0x657c7) == 0) {
			break;
		}
	}
	d2_DestroyForm(dlg);
	return s.mode;
}

/* --- gm_HandleErpressung.c --- */
/* SIZE 0xf8 */
struct gm_ErpressungMsg {
	int f0;
	char b4;
	char pad5[3];
	int f8;
	int fc;
	char pad10[0x18];
	pos14_7f4c00 pos;
	char b36;
	char pad37[0x21];
	int f58;
	int f5c;
	char pad60[0x98];
};

void d2_CenterDialogWindows(int);
unsigned short gm_RandomMod(unsigned short);
char* cm_GetCommandResult(int);
void io_FormatTextBuffer(char*, int, ...);
void cm_RequestCopyEntityData(int, int, int, int);
void d2_DestroyForm(int);

/* ADDRESS: GOLDDETL 0x005b6ed0 */
/* ADDRESS: GOLDDE 0x005c9290 */
int gm_HandleErpressung(unsigned char* e, ENTITY_SLOT* o)
{
	int chance;
	int dlg;
	pos14_7f4c00 pos;
	struct gm_ErpressungMsg m;
	char text[0x100];
	char buf[0x80];
	int result;
	int h;
	char* p;

	if (e == 0 || o == 0) {
		return 0;
	}
	if (e[2] != 6 && e[2] != 7) {
		return 0;
	}
	chance = gs_CollectEvidenceForTarget(o->entity_id.s32, (int*) buf, *(unsigned short*) e);
	dlg = d2_LoadForm(0, 0, "privillegien\\erpressung2");
	d2_SetOverlayAnimation(0, 0);
	d2_CenterDialogWindows(dlg);
	d2_SetForm(dlg, 1);
	io_AppendText(
		(char*) (0x1d57),
		o->entity_index.u16,
		o->entity_index.u16,
		o->entity_index.u16,
		o->entity_index.u16,
		2
	);
	io_AppendText((char*) (0x1d58));
	d2_MouseInputTables.d2_DialogButtonAction = -1;
	result = 0;
	do {
		if (d2_MouseInputTables.d2_DialogButtonAction != -1) {
			if (d2_MouseInputTables.d2_DialogButtonAction == D2_ACTION_CONFIRM) {
				if (chance >= gm_RandomMod(8)) {
					pos = gm_ClockTimestampNow;
					gm_AddTime((char*) &pos, 0x60, 0, 0);
					memset(&m, 0, sizeof(m));
					m.b4 = 0x45;
					m.b36 = 2;
					m.f8 = *(int*) (e + 4);
					m.pos = gm_ClockTimestampNow;
					m.fc = *(int*) (e + 4);
					m.f58 = *(int*) (e + 4);
					m.f5c = o->entity_id.s32;
					h = ((int (*)(void*)) cm_SendCopyEntityData)(&m);
					while (h != -1 && cm_GetCommandStatus(h) == 0) {
						cm_StepCommandQueue();
					}
					p = cm_GetCommandResult(h);
					while (!(*(int*) (e + 0x1c8) & 0x100) && *(int*) (p + 0x70) != -1) {
						cm_StepCommandQueue();
					}
					if (*(int*) (e + 0x1c8) & 0x100) {
						io_FormatTextBuffer(text, 0x1d5a, o->entity_index.u16, &pos);
						d2_ShowModalMessageBox(text, 0);
					}
					result = 1;
					d2_DialogCloseRequested = 1;
				}
				else {
					cm_RequestCopyEntityData(*(int*) (e + 4), o->entity_id.s32, -0x1a, 1);
					cm_RequestModifyHealth(*(int*) (e + 4), -2);
					io_FormatTextBuffer(text, 0x1d59, o->entity_index.u16);
					d2_ShowModalMessageBox(text, 0);
					result = 0;
					d2_DialogCloseRequested = 1;
				}
			}
			else if (d2_MouseInputTables.d2_DialogButtonAction == 1) {
				result = 0;
				d2_DialogCloseRequested = 1;
			}
		}
		if ((*(int*) ((char*) &io_MouseTable.io_ActiveCursorX + 0x20)) != 0) {
			d2_DialogCloseRequested = 1;
		}
	} while (main_RunFrameLoop((int) gm_HandleErpressung, 0x657c7) != 0);
	d2_DestroyForm(dlg);
	return result;
}

/* --- d2_RunErpressungDialog.c --- */
/* SIZE 0xf8 */
typedef struct {
	int f0;
	char b4;
	char pad5[3];
	int f8;
	int fc;
	char pad10[0x18];
	pos14_7f4c00 pos;
	char b36;
	char pad37[0x21];
	int f58;
	int f5c;
	char pad60[0x98];
} D2_ERPRESSUNG_MSG;

/* SIZE 0x38 */
typedef struct {
	int p0;
	int f4;
	char pad8[8];
	int x10;
	int x14;
	char pad18[0x14];
	int x2c;
	int x30;
	unsigned int x34;
} D2_ERPRESSUNG_CRIME_REC;

int gm_CollectEntityCrimesByGroup(int*, int*, int*, unsigned short);

/* ADDRESS: GOLDTL 0x005d5930 */
/* ADDRESS: GOLDDETL 0x005b7190 */
/* ADDRESS: GOLD 0x005c96a0 */
/* ADDRESS: GOLDDE 0x005c9550 */
int d2_RunErpressungDialog(void* entity, void* request)
{
	unsigned char* p = entity;
	int* q = request;
	D2_ERPRESSUNG_CRIME_REC recs[0x20];
	char buf[0x200];
	int c[0x20];
	int ids[0x20];
	char text[0x40];
	int b[0x20];
	int cnt;
	int dlg;
	ENTITY_SLOT* e;
	char* obj;
	int n;
	int i;
	int y;
	int k;
	int result;
	int* rp;
	D2_ERPRESSUNG_CRIME_REC* r;

	if (p[2] != 6 && p[2] != 7) {
		e = (ENTITY_SLOT*) gm_LookupEntityRecordById(q[0x85]);
		if (e == 0) {
			return 0x60;
		}
		b[0] = gs_CollectEvidenceForTarget(e->entity_id.s32, ids, *(unsigned short*) p);
		if (b[0] >= gm_RandomMod(8)) {
			D2_ERPRESSUNG_MSG m;
			pos14_7f4c00 pos;
			int sender;
			pos = gm_ClockTimestampNow;
			gm_AddTime((char*) &pos, 0x60, 0, 0);
			memset(&m, 0, sizeof(m));
			sender = *(int*) (p + 4);
			m.f8 = sender;
			m.fc = sender;
			m.pos.a = gm_ClockTimestampNow.a;
			m.pos.b = gm_ClockTimestampNow.b;
			m.pos.c = gm_ClockTimestampNow.c;
			m.f58 = sender;
			m.b4 = 0x45;
			m.b36 = 2;
			m.pos.d = gm_ClockTimestampNow.d;
			m.f5c = e->entity_id.s32;
			cm_SendCopyEntityData(&m);
			return 0x10;
		}
		else {
			cm_RequestCopyEntityData(*(int*) (p + 4), e->entity_id.s32, -0x1a, 1);
			return 0x10;
		}
	}
	dlg = d2_LoadForm(0, 0, "privillegien\\erpressung");
	d2_CenterDialogWindows(dlg);
	d2_SetForm((int) dlg, 1);
	io_AppendText((char*) (0x1d55));
	d2_SetForm((int) dlg, 2);
	k = d2_CurrentWindowId;
	d2_SetForm((int) dlg, 3);
	d2_AddWindowScrollButtons(-1, -1, d2_CurrentWindowId, k, 0x767);
	n = gm_CollectEntityCrimesByGroup(ids, b, c, *(unsigned short*) p);
	cnt = i = 0;
	for (; i < n; i++) {
		obj = gm_LookupEntityRecordById(ids[i]);
		if (obj != 0) {
			recs[cnt].p0 = (int) obj;
			recs[cnt].x2c = c[i];
			recs[cnt].x34 = b[i];
			d2_BuildPersonStatusDesc((DLG_11_Sel*) &recs[cnt]);
			recs[cnt].x30 = 1;
			cnt++;
		}
	}
	d2_SetForm((int) dlg, 2);
	if (cnt != 0) {
		if (cnt > 0) {
			y = 0xa;
			k = cnt;
			r = recs;
			do {
				io_FormatTextBuffer(text, (int) "%i (%i) %s", r->x2c, r->x34, (r->x2c != 1) + 0x1748);
				r->x10 = 0x32;
				r->x14 = y;
				d2_DrawPersonCard(0x32, y, d2_CurrentWindowId, 0x56, (int*) r, 1);
				d2_CreateRightAlignedText(
					(int) text,
					(((D2_GUI_WINDOW*) ((char*) ((Win_1015f40*) d2_FramePool.d2_Windows) +
										(d2_CurrentWindowId) *D2_WINDOW_SIZE))
						 ->width) -
						0xf,
					y + 0x2d,
					200,
					0x55
				);
				r++;
				y += 0x69;
			} while (--k != 0);
		}
	}
	else {
		io_AppendText((char*) (0x1d50));
	}
	result = 0x20;
	d2_MouseInputTables.d2_DialogButtonAction = -1;
	do {
		if (d2_MouseInputTables.d2_DialogButtonAction != -1) {
			for (i = 0, rp = (int*) recs; i < cnt; i++, rp += 0xe) {
				if (d2_CurrentElementId == rp[1]) {
					if (d2_CheckActionBlocker((unsigned char*) p, 2) != 0) {
						if ((*(unsigned int*) (recs[i].p0 + 0x1c8) & 0x200) != 0) {
							io_FormatTextBuffer(buf, 0x1d52, *(unsigned short*) recs[i].p0);
							d2_ShowModalMessageBox(buf, 0);
						}
						else if (recs[i].x34 < 3) {
							d2_ShowModalMessageBox(txt_TextTable.txt_TextEntries[7505], 0);
						}
						else {
							obj = gm_LookupEntityRecordById(ids[i]);
							if (gm_HandleErpressung(p, (ENTITY_SLOT*) obj) != 0) {
								d2_DialogCloseRequested = 1;
							}
							result = 0x92;
						}
					}
					break;
				}
			}
		}
		if ((*(int*) ((char*) &io_MouseTable.io_ActiveCursorX + 0x20)) != 0) {
			d2_DialogCloseRequested = 1;
		}
	} while (main_RunFrameLoop((int) d2_RunErpressungDialog, 0x657c7) != 0);
	d2_DestroyForm(dlg);
	return result;
}

/* --- d2_ShowDuelChallengeDialog.c --- */
#if defined(REBREW_GOLD)

typedef struct {
	int f0;
	char b4;
	char pad5[3];
	int f8;
	int fc;
	char pad10[0x18];
	int p28;
	int p2c;
	int p30;
	unsigned short p34;
	char b36;
	char pad37[0x21];
	int f58;
	int f5c;
	unsigned short w60;
	unsigned short w62;
	char pad64[0x94];
} Msg;

extern unsigned short gm_LocalPlayerSlot;

unsigned short gm_RandomMod(unsigned short n);
int cm_GetCommandStatus(int i);
void cm_StepCommandQueue(void);
void cm_RequestModifyHealth(int entityId, int delta);
/* ADDRESS: GOLD 0x005c9ae0 */
/* ADDRESS: GOLDDE 0x005c9990 */
int d2_ShowDuelChallengeDialog(unsigned char* e)
{
	int dlg;
	char text[0x100];
	int result;
	int kind;
	unsigned short a;
	unsigned short b;
	int h;

	result = 0;
	if (*(int*) (e + 0x1c8) & 0x400) {
		io_FormatTextBuffer(text, 0x1d7f, *(unsigned short*) e);
		d2_ShowModalMessageBox(text, 0);
		return 0;
	}
	kind = (e[9] != 0) + 0x1d68;
	dlg = d2_LoadForm(0, 0, "misc\\perga_rolle");
	d2_SetOverlayAnimation(0, 0);
	d2_CenterDialogWindows(dlg);
	d2_SetForm((int) dlg, 1);
	io_AppendText((char*) (0x1d67), *(unsigned short*) e, 2, *(unsigned short*) e, kind, *(unsigned short*) e);
	{
		int arr[6];

		memset(arr, 0xff, sizeof(arr));
		arr[0] = dlg;
		arr[1] = 2;
		arr[2] = 3;
		arr[3] = 4;
		arr[4] = 4;
		arr[5] = 4;
		d2_DrawLawCandidateStatus(arr);
	}
	d2_MouseInputTables.d2_DialogButtonAction = -1;
	do {
		if (d2_MouseInputTables.d2_DialogButtonAction != -1) {
			if (d2_MouseInputTables.d2_DialogButtonAction == 0) {
				if (d2_CheckActionBlocker((spiel_ActorSlots.gm_EntitySlotTable + (gm_LocalPlayerSlot) * 0x21c), 2)) {
					Msg m;

					a = gm_RandomMod(9) + 0x1d76;
					b = gm_RandomMod(9) + 0x1d6d;
					memset(&m, 0, sizeof(m));
					m.f8 = *(int*) ((spiel_ActorSlots.gm_EntitySlotTable + (gm_LocalPlayerSlot) * 0x21c) + 4);
					m.p28 = (*(int*) (&gm_ClockTimestampNow));
					m.p2c = (*(int*) ((char*) &gm_ClockTimestampNow + 0x4));
					m.p30 = (*(int*) ((char*) &gm_ClockTimestampNow + 0x8));
					m.p34 = (*(short*) ((char*) &gm_ClockTimestampNow + 0xc));
					m.b4 = 0x47;
					m.b36 = 2;
					m.w60 = b;
					m.w62 = a;
					m.f5c = *(int*) (e + 4);
					m.fc = *(int*) ((spiel_ActorSlots.gm_EntitySlotTable + (gm_LocalPlayerSlot) * 0x21c) + 4);
					m.f58 = *(int*) ((spiel_ActorSlots.gm_EntitySlotTable + (gm_LocalPlayerSlot) * 0x21c) + 4);
					h = ((int (*)(char*)) cm_SendCopyEntityData)((char*) &m);
					while (cm_GetCommandStatus(h) == 0) {
						cm_StepCommandQueue();
					}
					cm_RequestModifyHealth(
						*(int*) ((spiel_ActorSlots.gm_EntitySlotTable + (gm_LocalPlayerSlot) * 0x21c) + 4),
						-2
					);
					io_FormatTextBuffer(text, 0x1d6a, b, *(unsigned short*) e, a);
					d2_ShowModalMessageBox(text, 0);
					d2_DialogCloseRequested = 3;
					result = 1;
				}
			}
			else if (d2_MouseInputTables.d2_DialogButtonAction == 1) {
				d2_DialogCloseRequested = 2;
			}
		}
		if ((*(int*) ((char*) &io_MouseTable + 0x40)) != 0) {
			d2_DialogCloseRequested = 1;
		}
	} while (main_RunFrameLoop((int) d2_ShowDuelChallengeDialog, 0x657c7) != 0);
	d2_DestroyForm(dlg);
	return result;
}
#else

/* SIZE 0xf8 */
struct msg {
	int f0;
	char b4;
	char pad5[3];
	int f8;
	int fc;
	char pad10[0x18];
	pos14_7f4c00 pos;
	char b36;
	char pad37[0x21];
	int f58;
	int f5c;
	unsigned short w60;
	unsigned short w62;
	char pad64[0x94];
};

/* SIZE 0x21c */

void d2_SetOverlayAnimation(int, int);
void cm_StepCommandQueue(void);

/* ADDRESS: GOLDDETL 0x005b75d0 */
int d2_ShowDuelChallengeDialog(unsigned char* e)
{
	int dlg;
	char text[0x100];
	int result;
	int kind;
	unsigned short a;
	unsigned short b;
	int h;

	result = 0;
	if (*(int*) (e + 0x1c8) & 0x400) {
		io_FormatTextBuffer(text, 0x1d7f, *(unsigned short*) e);
		d2_ShowModalMessageBox(text, 0);
		return 0;
	}
	kind = (e[9] != 0) + 0x1d68;
	dlg = d2_LoadForm(0, 0, "misc\\perga_rolle");
	d2_SetOverlayAnimation(0, 0);
	d2_CenterDialogWindows(dlg);
	d2_SetForm((int) dlg, 1);
	io_AppendText((char*) (0x1d67), *(unsigned short*) e, 2, *(unsigned short*) e, kind, *(unsigned short*) e);
	{
		int arr[6];

		memset(arr, 0xff, sizeof(arr));
		arr[0] = dlg;
		arr[1] = 2;
		arr[2] = 3;
		arr[3] = 4;
		arr[4] = 4;
		arr[5] = 4;
		d2_DrawLawCandidateStatus(arr);
	}
	d2_MouseInputTables.d2_DialogButtonAction = -1;
	do {
		if (d2_MouseInputTables.d2_DialogButtonAction != -1) {
			if (d2_MouseInputTables.d2_DialogButtonAction == D2_ACTION_CONFIRM) {
				if (d2_CheckActionBlocker(
						((unsigned char*) &(
							(ENTITY_RECORD_VIEW*) ((char*) spiel_ActorSlots.gm_EntitySlotTable)
						)[gm_LocalPlayerSlot]),
						2
					)) {
					struct msg m;

					a = gm_RandomMod(9) + 0x1d76;
					b = gm_RandomMod(9) + 0x1d6d;
					memset(&m, 0, sizeof(m));
					m.f8 = ((ENTITY_RECORD_VIEW*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[gm_LocalPlayerSlot]
							   .entity_id;
					m.pos = gm_ClockTimestampNow;
					m.b4 = 0x47;
					m.b36 = 2;
					m.w60 = b;
					m.w62 = a;
					m.f5c = *(int*) (e + 4);
					m.fc = ((ENTITY_RECORD_VIEW*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[gm_LocalPlayerSlot]
							   .entity_id;
					m.f58 = ((ENTITY_RECORD_VIEW*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[gm_LocalPlayerSlot]
								.entity_id;
					h = ((int (*)(void*)) cm_SendCopyEntityData)(&m);
					while (cm_GetCommandStatus(h) == 0) {
						cm_StepCommandQueue();
					}
					cm_RequestModifyHealth(
						((ENTITY_RECORD_VIEW*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[gm_LocalPlayerSlot]
							.entity_id,
						-2
					);
					io_FormatTextBuffer(text, 0x1d6a, b, *(unsigned short*) e, a);
					d2_ShowModalMessageBox(text, 0);
					d2_DialogCloseRequested = 3;
					result = 1;
				}
			}
			else if (d2_MouseInputTables.d2_DialogButtonAction == 1) {
				d2_DialogCloseRequested = 2;
			}
		}
		if ((*(int*) ((char*) &io_MouseTable.io_ActiveCursorX + 0x20)) != 0) {
			d2_DialogCloseRequested = 1;
		}
	} while (main_RunFrameLoop((int) d2_ShowDuelChallengeDialog, 0x657c7) != 0);
	d2_DestroyForm(dlg);
	return result;
}
#endif

/* --- gm_RunDuelChallengeAction.c --- */

int d2_ShowDuelChallengeDialog(unsigned char* e);

/* Two dialog outcomes: the shop path builds a 0xf8-byte request record from
 * the owner id and four random-range globals; the quest path fills a
 * five-dword descriptor and looks up the record for id 0x1d66. */

typedef struct {
	unsigned char pad00[4];
	char type;
	unsigned char pad05[3];
	int actor_a;
	int actor_b;
	unsigned char pad10[0x18];
	pos14_7f4c00 time;
	char flag36;
	unsigned char pad37[0x21];
	int actor_c;
	int target_id;
	unsigned short id;
	unsigned short owner;
	unsigned char pad64[0x94];
} DuelRec;
/* ADDRESS: GOLDTL 0x005d6030 */
/* ADDRESS: GOLDDETL 0x005b7890 */
/* ADDRESS: GOLDDE 0x005c9c50 */
int gm_RunDuelChallengeAction(char* actor, char* request)
{
	unsigned int init[20];
	char name[64];
	unsigned short owner;
	int found;
	unsigned short id;
	int ret;
	int actor_id;

	ret = 2;
	if (*(unsigned char*) (actor + 2) != 6 && *(unsigned char*) (actor + 2) != 7) {
		found = (int) gm_LookupEntityRecordById(*(unsigned int*) (request + 0x214));
		if (found == 0) {
			return 0x60;
		}
		{
			DuelRec rec;

			owner = gm_RandomMod(9);
			owner += 0x1d76;
			id = gm_RandomMod(9);
			id += 0x1d6d;
			memset(&rec, 0, sizeof(rec));
			actor_id = *(int*) (actor + 4);
			rec.type = 0x47;
			rec.flag36 = 2;
			rec.time = gm_ClockTimestampNow;
			rec.actor_a = actor_id;
			rec.actor_b = actor_id;
			rec.actor_c = actor_id;
			rec.id = id;
			rec.owner = owner;
			rec.target_id = *(int*) (found + 4);
			cm_SendCopyEntityData(&rec);
			cm_RequestModifyHealth(*(int*) (actor + 4), -2);
			return 0x10;
		}
	}
	memset(init, 0, sizeof(init));
	init[1] = 0x400;
	init[4] = 6;
	init[2] = *(int*) &gm_TargetPersonTypeMask;
	init[3] = ((int*) &gm_TargetPersonTypeMask)[1];
	io_FormatTextBuffer(name, 0x1d66);
	found = d2_OpenTargetPicker((char*) init, (int) name, 0, (void*) d2_ShowDuelChallengeDialog);
	if (found != 0 && (*(unsigned int*) (found + 0x1c8) & 0x400) != 0) {
		ret = 0x81;
	}
	return ret;
}

/* --- d2_ShowIntimidationDialog.c --- */
#if defined(REBREW_GOLD)

typedef struct {
	int year;
	int hour;
	int slice;
	short tail;
	short pad;
} Time;

typedef struct {
	unsigned int field0;
	unsigned char field4;
	unsigned char pad5[3];
	int field8;
	int fieldc;
	unsigned char pad10[0x18];
	int field28;
	int field2c;
	int field30;
	short field34;
	unsigned char field36;
	unsigned char pad37;
	unsigned char pad38[0x20];
	int field58;
	int field5c;
	unsigned char rest[0x98];
} EntityData;

/* ADDRESS: GOLD 0x005c9f40 */
/* ADDRESS: GOLDDE 0x005c9df0 */
int d2_ShowIntimidationDialog(unsigned short* targetEntity)
{
	int form;
	Time time;
	EntityData data;
	char buffer[256];
	int result;

	result = 0;
	form = d2_LoadForm(0, 0, "privillegien\\furcht_einfloessen");
	d2_SetOverlayAnimation(0, 0);
	d2_CenterDialogWindows(form);
	d2_SetForm(form, 1);

	io_AppendText((char*) 0x1d62, *targetEntity, *targetEntity, 2, *targetEntity);

	d2_MouseInputTables.d2_DialogButtonAction = -1;
	for (;;) {
		if (d2_MouseInputTables.d2_DialogButtonAction != -1) {
			if (d2_MouseInputTables.d2_DialogButtonAction == 0) {
				if (d2_CheckActionBlocker(
						spiel_ActorSlots.gm_EntitySlotTable + (unsigned int) gm_LocalPlayerSlot * 0x21c,
						2
					) != 0) {
					cm_RequestModifyHealth(
						*(int*) (((char*) spiel_ActorSlots.gm_EntitySlotTable + 0x4) +
								 (unsigned int) gm_LocalPlayerSlot * 0x21c),
						-2
					);

					memset(&data, 0, sizeof(data));
					data.field8 = *(int*) (((char*) spiel_ActorSlots.gm_EntitySlotTable + 0x4) +
										   (unsigned int) gm_LocalPlayerSlot * 0x21c);
					data.field28 = (*(int*) (&gm_ClockTimestampNow));
					data.field2c = *(int*) ((char*) &gm_ClockTimestampNow + 0x4);
					data.field30 = (*(int*) ((char*) &gm_ClockTimestampNow + 0x8));
					data.field34 = (*(short*) ((char*) &gm_ClockTimestampNow + 0xc));
					data.field4 = 0x4b;
					data.field36 = 2;
					data.field5c = *(int*) (targetEntity + 2);
					data.fieldc = *(int*) (((char*) spiel_ActorSlots.gm_EntitySlotTable + 0x4) +
										   (unsigned int) gm_LocalPlayerSlot * 0x21c);
					data.field58 = *(int*) (((char*) spiel_ActorSlots.gm_EntitySlotTable + 0x4) +
											(unsigned int) gm_LocalPlayerSlot * 0x21c);

					cm_SendCopyEntityData((char*) &data);

					time.year = (*(int*) (&gm_ClockTimestampNow));
					time.hour = *(int*) ((char*) &gm_ClockTimestampNow + 0x4);
					time.slice = (*(int*) ((char*) &gm_ClockTimestampNow + 0x8));
					time.tail = (*(short*) ((char*) &gm_ClockTimestampNow + 0xc));

					gm_AddTime((char*) &time, 0x18, 0, 0);
					io_FormatTextBuffer(buffer, 0x1d63, &time, *targetEntity);
					d2_ShowModalMessageBox(buffer, 0);

					d2_DialogCloseRequested = 4;
					result = 1;
				}
			}
			else if (d2_MouseInputTables.d2_DialogButtonAction == 1) {
				d2_DialogCloseRequested = 2;
			}
		}

		if ((*(int*) ((char*) &io_MouseTable.io_ActiveCursorX + 0x20)) != 0) {
			d2_DialogCloseRequested = 1;
		}

		if (main_RunFrameLoop((int) d2_ShowIntimidationDialog, 0x657c7) == 0) {
			break;
		}
	}

	d2_DestroyForm(form);
	return result;
}
#else

/* SIZE 0xe */

typedef struct {
	int x0;
	unsigned char type;
	char pad5[3];
	int x8;
	int xc;
	char pad10[0x18];
	pos14_7f4c00 name;
	unsigned char x36;
	char pad37[0x21];
	int x58;
	int x5c;
	char pad60[0x98];
} DLG_74_Packet;
/* SIZE 0xf8 */

/* ADDRESS: GOLDDETL 0x005b7a30 */
int d2_ShowIntimidationDialog(unsigned short* target)
{
	int dlg;
	pos14_7f4c00 nm;
	DLG_74_Packet pkt;
	char buf[0x100];
	int r;

	r = 0;
	dlg = d2_LoadForm(0, 0, "privillegien\\furcht_einfloessen");
	d2_SetOverlayAnimation(0, 0);
	d2_CenterDialogWindows(dlg);
	d2_SetForm((int) dlg, 1);
	io_AppendText((char*) (0x1d62), *target, *target, 2, *target);
	d2_MouseInputTables.d2_DialogButtonAction = -1;
	do {
		if (d2_MouseInputTables.d2_DialogButtonAction != -1) {
			if (d2_MouseInputTables.d2_DialogButtonAction == 2) {
				if (d2_CheckActionBlocker(
						((char*) &(
							(ENTITY_RECORD_VIEW*) ((char*) spiel_ActorSlots.gm_EntitySlotTable)
						)[gm_LocalPlayerSlot]),
						2
					) != 0) {
					cm_RequestModifyHealth(
						*&((ENTITY_RECORD_VIEW*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[gm_LocalPlayerSlot]
							  .entity_id,
						-2
					);
					memset(&pkt, 0, sizeof(pkt));
					pkt.type = 0x4b;
					pkt.x8 = *&((ENTITY_RECORD_VIEW*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[gm_LocalPlayerSlot]
								   .entity_id;
					pkt.xc = pkt.x8;
					pkt.name = (*&gm_ClockTimestampNow);
					pkt.x36 = 2;
					pkt.x5c = *(int*) (target + 2);
					pkt.x58 = pkt.x8;
					cm_SendCopyEntityData(&pkt);
					nm = (*&gm_ClockTimestampNow);
					gm_AddTime((char*) &nm, 0x18, 0, 0);
					io_FormatTextBuffer(buf, 0x1d63, &nm, *target);
					d2_ShowModalMessageBox(buf, 0);
					d2_DialogCloseRequested = 4;
					r = 1;
				}
			}
			else if (d2_MouseInputTables.d2_DialogButtonAction == 1) {
				d2_DialogCloseRequested = 2;
			}
		}
		if ((*(int*) ((char*) &io_MouseTable.io_ActiveCursorX + 0x20)) != 0) {
			d2_DialogCloseRequested = 1;
		}
	} while (main_RunFrameLoop((int) d2_ShowIntimidationDialog, 0x657c7) != 0);
	d2_DestroyForm(dlg);
	return r;
}
#endif

/* --- gm_RunIntimidationAction.c --- */
/* SIZE 0xf8 */
struct gm_IntimidationMsg {
	int f0;
	char b4;
	char pad5[3];
	int f8;
	int fc;
	char pad10[0x18];
	pos14_7f4c00 pos;
	char b36;
	char pad37[0x21];
	int f58;
	int f5c;
	char pad60[0x98];
};

/* SIZE 0x50 */
typedef struct {
	int a;
	int size;
	__int64 cd;
	int kind;
	int pad[15];
} gm_IntimidationReq;

int d2_ShowIntimidationDialog(unsigned short* target);

/* The message struct is local to the branch that sends it: with it at function
   scope the header stores before the e+4 load issue ahead of the push. */
/* ADDRESS: GOLDDETL 0x005b7c40 */
/* ADDRESS: GOLD 0x005ca140 */
/* ADDRESS: GOLDDE 0x005c9ff0 */
int gm_RunIntimidationAction(unsigned char* obj, char* request)
{
	gm_IntimidationReq req;
	char text[0x40];
	ENTITY_SLOT* e;
	int result;

	result = 0;
	if (obj[2] != 6 && obj[2] != 7) {
		e = (ENTITY_SLOT*) gm_LookupEntityRecordById(*(int*) (request + 0x214));
		if (e == 0) {
			return 0x60;
		}
		{
			struct gm_IntimidationMsg m;

			cm_RequestModifyHealth(*(int*) (obj + 4), -2);
			memset(&m, 0, sizeof(m));
			m.b4 = 0x4b;
			m.f8 = *(int*) (obj + 4);
			m.fc = *(int*) (obj + 4);
			m.pos = gm_ClockTimestampNow;
			m.b36 = 2;
			m.f5c = e->entity_id.s32;
			m.f58 = *(int*) (obj + 4);
			cm_SendCopyEntityData(&m);
			return 0x10;
		}
	}
	memset(&req, 0, sizeof(req));
	req.size = 0x400;
	req.kind = 6;
	req.cd = gm_TargetPersonTypeMask;
	io_FormatTextBuffer(text, 0x1d61);
	if (d2_OpenTargetPicker((char*) &req, (int) text, 0, d2_ShowIntimidationDialog)) {
		result = 1;
	}
	return result;
}

/* --- d2_ShowGesetzDialog.c --- */
#pragma intrinsic(memset)

/* ADDRESS: GOLDTL 0x005d6540 */
/* ADDRESS: GOLDDETL 0x005b7da0 */
/* ADDRESS: GOLD 0x005ca2a0 */
/* ADDRESS: GOLDDE 0x005ca150 */
int d2_ShowGesetzDialog(char* entity, int* request)
{
	GM_LAW_ENTRY rec;
	int r;
	int limit;
	char* recp;
	int add;
	int keep;
	int ctl;
	int box;
	int action;
	int id;
	int delta;
	int dlg;

	r = 0;
	if (request[0] == 3) {
		recp = entity;
	}
	else if (request[0] == 4) {
		if (request[0x87] == 0) {
			return 0x60;
		}
		recp = (char*) request[0x87];
	}
	else {
		return 0x60;
	}
	if (request[0x85] == 1) {
		limit = 0x80000;
	}
	else if (request[0x85] == 2) {
		limit = 0x100000;
	}
	else {
		return 0x60;
	}
	if (entity[2] != 6) {
		if (*(int*) (entity + 0x194) < 2) {
			return 0x20;
		}
		if (gm_GetLawEntry(request[1], &rec) == 0) {
			return 0x60;
		}
		if (request[2] == rec.value) {
			return 0x60;
		}
		if (request[2] > rec.maximum) {
			return 0x60;
		}
		if (request[2] < rec.minimum) {
			return 0x60;
		}
		gm_SetLawValue((unsigned short*) entity, rec.id & 0xff, request[2]);
		cm_RequestModifyHealth(*(int*) (entity + 4), -2);
		cm_RequestChangeBits(*(int*) (recp + 4), 0x1c8, 4, limit, 0);
	}
	if (entity[2] == 6) {
		add = 0;
		keep = 1;
		box = -1;
		rec.id = 0;
		memset((char*) &rec + 1, 0, 35);
		if (gm_GetLawEntry(request[1], &rec) == 0) {
			return 0;
		}
		id = 0x13fd + rec.id * 5;
		dlg = d2_LoadForm(0, 0, "privillegien\\gesetz");
		d2_SetOverlayAnimation(0, 0);
		d2_CenterDialogWindows(dlg);
		d2_SetForm((int) dlg, 1);
		io_AppendText((char*) (0x1ba9));
		switch (rec.category) {
		case 0:
			id = io_AppendText((char*) (0x13d0), id, 0x13d3);
			ctl = d2_GetWindowListItem(dlg, 1, id);
			box = d2_GetWindowListItem(dlg, 1, id + 1);
			d2_SetElementValue(ctl, rec.minimum, rec.maximum, rec.value);
			add = 0;
			break;
		case 1:
			id = io_AppendText((char*) (0x13da), id, 0x13dd, rec.value + 0x13dd);
			ctl = d2_GetWindowListItem(dlg, 1, id);
			box = d2_GetWindowListItem(dlg, 1, id + 1);
			add = 0x13dd;
			break;
		case 2:
			ctl = d2_GetWindowListItem(dlg, 1, io_AppendText((char*) (0x13e3), id, id, 0x13e7 - rec.value));
			keep = 0;
			break;
		case 3:
			id = io_AppendText((char*) (0x13e9), 0x13ec, rec.value + 0x13ec);
			ctl = d2_GetWindowListItem(dlg, 1, id);
			box = d2_GetWindowListItem(dlg, 1, id + 1);
			add = 0x13ec;
			break;
		default:
			return 0;
		}
		d2_MouseInputTables.d2_DialogButtonAction = -1;
		do {
			if (keep) {
				if (d2_GetControlValue(ctl) - add != rec.value && box != -1) {
					d2_SetElementEnabled(box, 1);
				}
				else {
					d2_SetElementEnabled(box, 0);
				}
			}
			if ((*(int*) ((char*) &io_MouseTable.io_ActiveCursorX + 0x20)) != 0) {
				d2_DialogCloseRequested = 1;
			}
			/* Read again after the store above: a cached copy costs a register. */
			action = *(volatile int*) &d2_MouseInputTables.d2_DialogButtonAction;
			if (action != -1) {
				if (action == D2_ACTION_CONFIRM) {
					if (d2_CheckActionBlocker((unsigned char*) entity, 2) != 0) {
						if (rec.category == 2) {
							delta = 1 - rec.value;
						}
						else {
							delta = d2_GetControlValue(ctl) - add;
						}
						r = 0x80;
						id = gm_SetLawValue((unsigned short*) entity, rec.id & 0xff, delta);
						if (id != -1) {
							while (cm_GetCommandStatus(id) == 0) {
								cm_StepCommandQueue();
							}
							cm_RequestModifyHealth(*(int*) (entity + 4), -2);
							cm_RequestChangeBits(*(int*) (recp + 4), 0x1c8, 4, limit, 0);
						}
						d2_DialogCloseRequested = 1;
					}
				}
				else if (action == 1) {
					d2_DialogCloseRequested = 1;
				}
			}
		} while (main_RunFrameLoop((int) d2_ShowGesetzDialog, 0x657c7) != 0);
		d2_DestroyForm(dlg);
	}
	return r;
}

/* --- d2_ShowAbsetzenDialog.c --- */

/* SIZE 0x50 */
typedef struct {
	int a;
	int size;
	__int64 cd;
	int kind;
	int f14;
	int pad18;
	unsigned short ids[16];
	int pad3c[5];
} Req;

/* SIZE 0x18 */
typedef struct {
	int f0;
	int f4;
	char pad8[8];
	char b10;
	char pad11[7];
} Info;

int amt_GetRoleTemplate(int, Info*);

/* ADDRESS: GOLDDETL 0x005b81b0 */
/* ADDRESS: GOLDDE 0x005ca560 */
int d2_ShowAbsetzenDialog(unsigned char* e, int* o)
{
	Info x;
	Req req;
	Info info;
	Info y;
	char text3[0x100];
	char text2[0x100];
	char text1[0x100];
	unsigned char* t;
	int v;
	unsigned char* q;
	unsigned short* g;
	int h1;
	int h;

	if (o[0] == 3) {
		t = e;
		v = e[0x166];
	}
	else if (o[0] == 4 && (t = (unsigned char*) o[0x87]) != 0) {
		v = t[0x166];
	}
	else {
		return 0x60;
	}
	if (!amt_GetRoleTemplate(v, &info)) {
		return 0x60;
	}
	if (e[2] != 6) {
		q = gm_LookupEntityRecordById(o[0x85]);
		if (q == 0) {
			return 0x60;
		}
		if (!srv_GetEntityOfficeSlot(q, &x, &y)) {
			return 0x60;
		}
		if (info.f4 != x.f4) {
			return 0x60;
		}
		cm_SendLogAction((int) "absetzen");
		amt_AssignEntityOfficeDefault(q, t);
		cm_RequestChangeBits(*(int*) (t + 4), 0x1c8, 4, 0x200000, 0);
		cm_RequestCopyEntityData(*(int*) (e + 4), ((ENTITY_SLOT*) q)->entity_id.s32, -0x28, 1);
		cm_SendTraceEnd((int) "absetzen");
		return 0x10;
	}
	memset(&req, 0, sizeof(req));
	memset(req.ids, 0xff, sizeof(req.ids));
	req.ids[0] = *(unsigned short*) e;
	if ((unsigned char*) o[0x87] == t) {
		req.ids[1] = *(unsigned short*) t;
	}
	req.kind = 6;
	req.f14 = 3;
	req.size = 0x400;
	req.cd = gm_TargetPersonTypeMask;
	io_FormatTextBuffer(text1, 0x1d98);
	io_FormatTextBuffer(text2, 0x1d99);
	g = (unsigned short*) d2_RunOfficeListDialog(info.f4, (int) &req, (int) text1, (int) text2, 0);
	if (g != 0) {
		if (!srv_GetEntityOfficeSlot((unsigned char*) g, &y, &x)) {
			return 0x60;
		}
		if (x.b10 != 1) {
			goto refused;
		}
		cm_SendLogAction((int) "absetzen");
		amt_AssignEntityOfficeDefault((unsigned char*) g, t);
		h1 = cm_RequestChangeBits(*(int*) (t + 4), 0x1c8, 4, 0x200000, 0);
		cm_RequestCopyEntityData(*(int*) (e + 4), *(int*) (g + 2), -0x14, 1);
		h = ((int (*)(char*)) cm_SendTraceEnd)("absetzen");
		while (cm_GetCommandStatus(h) == 0) {
			cm_StepCommandQueue();
		}
		if (cm_GetCommandStatus(h) == 2) {
		refused:
			io_FormatTextBuffer(text3, 0x1d9a, *g);
			d2_ShowModalMessageBox(text3, 0);
			return 0x20;
		}
		while (cm_GetCommandStatus(h1) == 0) {
			cm_StepCommandQueue();
		}
		io_FormatTextBuffer(text3, 0x1d9b, *g, *g);
		d2_ShowModalMessageBox(text3, 0);
		return 0x90;
	}
	return 0x20;
}

/* --- d2_RunUnterschlagungDialog.c --- */

typedef unsigned char u8;
typedef unsigned short u16;

int cm_RequestChangeBits(int entityId, int offset, int size, int setMask, int clearMask);
int d2_ShowModalMessageBox(char* text, int a);

typedef struct {
	char kind;
	char pad[3];
	int total;
	int unk[2];
} INCOME;
typedef struct {
	u16 id;
	u8 kind;
	u8 pad;
	int key;
} ENT;
/* ADDRESS: GOLDTL 0x005d6c50 */
/* ADDRESS: GOLD 0x005ca9b0 */
/* ADDRESS: GOLDDETL 0x005b84b0 */
/* ADDRESS: GOLDDE 0x005ca860 */
int d2_RunUnterschlagungDialog(char* entity, int* request)
{
	char text[0x100];
	ENT* q;
	int v;
	ENT* p;
	INCOME out = {0};
	int amount;
	int dlg;
	ENT* en = (ENT*) entity;
	int result = 0;

	if (*request == 3) {
		p = (ENT*) en;
	}
	else if (*request == 4) {
		q = *(ENT**) ((char*) request + 0x21c);
		if (q == 0) {
			return 0x60;
		}
		p = q;
	}
	else {
		return 0x60;
	}
	amt_ProcessPrivilegeIncome(p->id, 0, &out);
	amount = out.total * (((gm_RandomMod(0xb0) & 0xffff) + 0x19) * 0.005f);
	if (en->kind != 6) {
		if (*(int*) ((char*) en + 0x194) < 4) {
			return 0x20;
		}
		cm_RequestTransferCurrencyNoKill(*(int*) ((char*) en + 4), -1, 0, amount);
		cm_RequestModifyHealth(*(int*) ((char*) en + 4), -4);
		cm_RequestChangeBits(p->key, 0x1c8, 4, 0x400000, 0);
	}
	else {
		dlg = (int) d2_LoadForm(0, 0, "privillegien\\unterschlagung");
		d2_SetOverlayAnimation(0, 0);
		d2_CenterDialogWindows(dlg);
		d2_SetForm((int) dlg, 1);
		io_AppendText((char*) 0x1dc2, en->id);
		d2_MouseInputTables.d2_DialogButtonAction = -1;
		do {
			if (d2_MouseInputTables.d2_DialogButtonAction != -1) {
				if (d2_MouseInputTables.d2_DialogButtonAction == D2_ACTION_CONFIRM) {
					if (d2_CheckActionBlocker((unsigned char*) en, 4) != 0) {
						cm_RequestTransferCurrencyNoKill(*(int*) ((char*) en + 4), -1, 0, amount);
						cm_RequestModifyHealth(*(int*) ((char*) en + 4), -4);
						v = cm_RequestChangeBits(p->key, 0x1c8, 4, 0x400000, 0);
						while (cm_GetCommandStatus(v) == 0) {
							cm_StepCommandQueue();
						}
						io_FormatTextBuffer(text, 0x1dc3, amount);
						d2_ShowModalMessageBox(text, 0);
						result = 0x90;
						d2_DialogCloseRequested = 1;
					}
				}
				else if (d2_MouseInputTables.d2_DialogButtonAction == 1) {
					d2_DialogCloseRequested = 1;
				}
			}
			if ((*(int*) ((char*) &io_MouseTable.io_ActiveCursorX + 0x20)) != 0) {
				d2_DialogCloseRequested = 1;
			}
		} while (main_RunFrameLoop((int) d2_RunUnterschlagungDialog, 0x657c7) != 0);
		d2_DestroyForm(dlg);
	}
	return result;
}

/* --- d2_ShowBecircenDialog.c --- */
typedef unsigned char u8;
typedef unsigned short u16;

int d2_GetControlValue(int h);
int gm_CalcBecircenFavor(void* tbl, int second_entity, int player);
void cm_RequestCopyEntityData(int targetId, int sourceId, int value, int mode);

/* ADDRESS: GOLDTL 0x005d6ea0 */
/* ADDRESS: GOLDDETL 0x005b8700 */
/* ADDRESS: GOLD 0x005cac00 */
/* ADDRESS: GOLDDE 0x005caab0 */
int d2_ShowBecircenDialog(unsigned short* target)
{
#if defined(REBREW_GOLD)
	int dlg;
	int wnd;
	char buf[0x100];
	int player;
	int result;
	int t;
	u8 v;

	result = 0;
	v = *(u8*) (spiel_ActorSlots.gm_EntitySlotTable + 540 * *(u16*) &gm_LocalPlayerSlot + 9);
	if (v == *(u8*) ((char*) target + 9)) {
		if (v == 0) {
			io_FormatTextBuffer(buf, 0x1db1, 0x1db2);
		}
		else {
			io_FormatTextBuffer(buf, 0x1db1, 0x1db3);
		}
		d2_ShowModalMessageBox(buf, 0);
		return 0;
	}
	dlg = (int) d2_LoadForm(0, 0, "privillegien\\becircen");
	d2_SetOverlayAnimation(0, 0);
	d2_CenterDialogWindows(dlg);
	d2_SetForm((int) dlg, 1);
	wnd = d2_GetWindowListItem(dlg, 1, io_AppendText((char*) (0x1db4), *target, *target));
	d2_SetElementValue(wnd, 1, 5, 1);
	d2_MouseInputTables.d2_DialogButtonAction = -1;
	for (;;) {
		if (d2_MouseInputTables.d2_DialogButtonAction != -1) {
			if (d2_MouseInputTables.d2_DialogButtonAction == D2_ACTION_CONFIRM) {
				player = d2_GetControlValue(wnd);
				if (d2_CheckActionBlocker(
						(void*) (spiel_ActorSlots.gm_EntitySlotTable + 540 * *(u16*) &gm_LocalPlayerSlot),
						player
					) != 0) {
					t = gm_CalcBecircenFavor(
						(void*) (spiel_ActorSlots.gm_EntitySlotTable + 540 * *(u16*) &gm_LocalPlayerSlot),
						(int) target,
						player
					);
					cm_RequestModifyHealth(
						*(int*) (spiel_ActorSlots.gm_EntitySlotTable + 540 * *(u16*) &gm_LocalPlayerSlot + 4),
						-player
					);
					cm_RequestCopyEntityData(
						*(int*) (spiel_ActorSlots.gm_EntitySlotTable + 540 * *(u16*) &gm_LocalPlayerSlot + 4),
						*(int*) ((char*) target + 4),
						t,
						1
					);
					io_FormatTextBuffer(buf, 0x1db5, *target, *target);
					d2_ShowModalMessageBox(buf, 0);
					d2_DialogCloseRequested = 4;
					result = 1;
				}
			}
			else if (d2_MouseInputTables.d2_DialogButtonAction == 1) {
				d2_DialogCloseRequested = 2;
			}
		}
		if ((*(int*) ((char*) &io_MouseTable.io_ActiveCursorX + 0x20)) != 0) {
			d2_DialogCloseRequested = 1;
		}
		if (main_RunFrameLoop((int) d2_ShowBecircenDialog, 0x657c7) == 0) {
			break;
		}
	}
	d2_DestroyForm(dlg);
	return result;
#else
	int entity = (int) target;
	int dlg;
	int wnd;
	char buf[0x100];
	int player;
	int result;
	int t;
	u8 v;

	result = 0;
	v = *(u8*) (((int) ((char (*)[])(&spiel_ActorSlots.gm_EntitySlotTable)) + 0x9) + 540 * *(u16*) &gm_LocalPlayerSlot);
	if (v == *(u8*) ((char*) entity + 9)) {
		if (v == 0) {
			io_FormatTextBuffer(buf, 0x1db1, 0x1db2);
		}
		else {
			io_FormatTextBuffer(buf, 0x1db1, 0x1db3);
		}
		d2_ShowModalMessageBox(buf, 0);
		return 0;
	}
	dlg = (int) d2_LoadForm(0, 0, "privillegien\\becircen");
	d2_SetOverlayAnimation(0, 0);
	d2_CenterDialogWindows(dlg);
	d2_SetForm((int) dlg, 1);
	wnd = d2_GetWindowListItem(dlg, 1, io_AppendText((char*) (0x1db4), *(u16*) entity, *(u16*) entity));
	d2_SetElementValue(wnd, 1, 5, 1);
	d2_MouseInputTables.d2_DialogButtonAction = -1;
	for (;;) {
		if (d2_MouseInputTables.d2_DialogButtonAction != -1) {
			if (d2_MouseInputTables.d2_DialogButtonAction == D2_ACTION_CONFIRM) {
				player = d2_GetControlValue(wnd);
				if (d2_CheckActionBlocker(
						(void*) ((int) ((char (*)[])(&spiel_ActorSlots.gm_EntitySlotTable)) +
								 540 * *(u16*) &gm_LocalPlayerSlot),
						player
					) != 0) {
					t = gm_CalcBecircenFavor(
						(void*) ((int) ((char (*)[])(&spiel_ActorSlots.gm_EntitySlotTable)) +
								 540 * *(u16*) &gm_LocalPlayerSlot),
						entity,
						player
					);
					cm_RequestModifyHealth(
						*(int*) (((int) ((char (*)[])(&spiel_ActorSlots.gm_EntitySlotTable)) + 0x4) +
								 540 * *(u16*) &gm_LocalPlayerSlot),
						-player
					);
					cm_RequestCopyEntityData(
						*(int*) (((int) ((char (*)[])(&spiel_ActorSlots.gm_EntitySlotTable)) + 0x4) +
								 540 * *(u16*) &gm_LocalPlayerSlot),
						*(int*) ((char*) entity + 4),
						t,
						1
					);
					io_FormatTextBuffer(buf, 0x1db5, *(u16*) entity, *(u16*) entity);
					d2_ShowModalMessageBox(buf, 0);
					d2_DialogCloseRequested = 4;
					result = 1;
				}
			}
			else if (d2_MouseInputTables.d2_DialogButtonAction == 1) {
				d2_DialogCloseRequested = 2;
			}
		}
		if ((*(int*) ((char*) &io_MouseTable.io_ActiveCursorX + 0x20)) != 0) {
			d2_DialogCloseRequested = 1;
		}
		if (main_RunFrameLoop((int) d2_ShowBecircenDialog, 0x657c7) == 0) {
			break;
		}
	}
	d2_DestroyForm(dlg);
	return result;
#endif
}

/* --- gm_HandleBecircen.c --- */
typedef struct {
	int x0;
	int x4;
	__int64 mask;
	int x10;
	char pad14[0x3c];
} gm_BecircenQuery;
/* SIZE 0x50 */

int d2_ShowBecircenDialog(unsigned short* target);

/* ADDRESS: GOLDDETL 0x005b8920 */
/* ADDRESS: GOLDDE 0x005cacd0 */
int gm_HandleBecircen(char* e, char* o)
{
	int r;
	int n;
	int v;
	char* p;

	r = 0;
	if (e[2] != 6 && e[2] != 7) {
		n = *(int*) (o + 4);
		if (*(int*) (e + 0x194) < n || n < 1 || n > 5) {
			return 0x60;
		}
		p = (char*) gm_LookupEntityRecordById(*(int*) (o + 0x214));
		if (p == 0) {
			return 0x60;
		}
		n = *(int*) (o + 4);
		v = gm_CalcBecircenFavor(e, (int) p, n);
		cm_RequestModifyHealth(*(int*) (e + 4), -n);
		cm_RequestCopyEntityData(*(int*) (e + 4), ((ENTITY_SLOT*) p)->entity_id.s32, v, 1);
		return 0x10;
	}
	else {
		gm_BecircenQuery q;
		char buf[0x40];

		memset(&q, 0, sizeof(q));
		q.x4 = 0x400;
		q.x10 = 6;
		q.mask = gm_TargetPersonTypeMask;
		if (e[9] == 0) {
			io_FormatTextBuffer(buf, 0x1dae, 0x1daf);
		}
		else {
			io_FormatTextBuffer(buf, 0x1dae, 0x1db0);
		}
		if (d2_OpenTargetPicker((char*) &q, (int) buf, 0, (void*) d2_ShowBecircenDialog) != 0) {
			r = 1;
		}
	}
	return r;
}

/* --- gm_HandleGegenspionage.c --- */
/* SIZE 0xf8 */
struct gm_GegenspionageMsg {
	int f0;
	char b4;
	char pad5[3];
	int f8;
	int fc;
	char pad10[0x18];
	pos14_7f4c00 pos;
	char b36;
	char pad37[0x39];
	int f70;
	char pad74[0x84];
};

#pragma pack(2)
/* SIZE 0xd6 */
typedef struct {
	char pad0[8];
	unsigned short w8;
	char pada[0x48];
	pos14_7f4c00 pos52;
	char pad60[0x10];
	int f70;
	char pad74[0x50];
	int fc4;
	pos14_7f4c00 posc8;
} gm_GegenspionageObj;
#pragma pack()

/* ADDRESS: GOLDDETL 0x005b8a50 */
/* ADDRESS: GOLDDE 0x005cae00 */
int gm_HandleGegenspionage(unsigned char* e)
{
	int cancel;
	int ok;
	int dlg;
	struct gm_GegenspionageMsg m;
	char text[0x200];
	int result;
	int found;
	int id;
	gm_GegenspionageObj* p;
	char* t;

	result = 2;
	if (e[2] != 6 && e[2] != 7) {
		if (*(int*) (e + 0x194) < 4) {
			return 0x20;
		}
		memset(&m, 0, sizeof(m));
		m.b4 = 0x18;
		m.f8 = *(int*) (e + 4);
		m.fc = *(int*) (e + 4);
		m.b36 = 2;
		m.pos = gm_ClockTimestampNow;
		cm_RequestModifyHealth(*(int*) (e + 4), -4);
		for (p = (gm_GegenspionageObj*) he_StartHandlungSearch(1, 0, 0x18); p != 0;
			 p = (gm_GegenspionageObj*) he_fn_Handlung()) {
			if (p->fc4 == *(int*) (e + 4)) {
				result |= 0x10;
				p->pos52 = gm_ClockTimestampNow;
				p->posc8 = gm_ClockTimestampNow;
				((int (*)(int, void*)) cm_SendSetHE)(p->f70, p);
				m.f70 = ((ENTITY_RECORD*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[p->w8].entity_id;
				cm_SendCopyEntityData(&m);
			}
		}
		return result;
	}
	dlg = d2_LoadForm(0, 0, "privillegien\\gegenspionage");
	d2_SetOverlayAnimation(0, 0);
	d2_CenterDialogWindows(dlg);
	d2_SetForm(dlg, 1);
	id = io_AppendText((char*) (0x1db7), 4);
	ok = d2_GetWindowListItem(dlg, 1, id);
	cancel = d2_GetWindowListItem(dlg, 1, id + 1);
	d2_MouseInputTables.d2_DialogButtonAction = -1;
	do {
		if (d2_MouseInputTables.d2_DialogButtonAction != -1) {
			if (d2_CurrentElementId == ok) {
				if (d2_CheckActionBlocker(e, 4)) {
					found = 0;
					io_FormatTextBuffer(text, 0x1db8);
					t = text + strlen(text);
					memset(&m, 0, sizeof(m));
					m.b4 = 0x18;
					m.f8 = *(int*) (e + 4);
					m.fc = *(int*) (e + 4);
					m.b36 = 2;
					m.pos = gm_ClockTimestampNow;
					cm_RequestModifyHealth(*(int*) (e + 4), -4);
					for (p = (gm_GegenspionageObj*) he_StartHandlungSearch(1, 0, 0x18); p != 0;
						 p = (gm_GegenspionageObj*) he_fn_Handlung()) {
						if (p->fc4 == *(int*) (e + 4)) {
							p->pos52 = gm_ClockTimestampNow;
							found |= 1;
							cm_SendSetHE(0, (unsigned char*) p);
							m.f70 = ((ENTITY_RECORD*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[p->w8].entity_id;
							cm_SendCopyEntityData(&m);
							io_FormatTextBuffer(t, 0x1db9, p->w8);
							t = text + strlen(text);
						}
					}
					if (!found) {
						io_FormatTextBuffer(text, 0x1dba);
					}
					d2_ShowModalMessageBox(text, 0);
					d2_DialogCloseRequested = 1;
				}
			}
			else if (d2_CurrentElementId == cancel) {
				d2_DialogCloseRequested = 1;
			}
		}
		if ((*(int*) ((char*) &io_MouseTable.io_ActiveCursorX + 0x20)) != 0) {
			d2_DialogCloseRequested = 1;
		}
	} while (main_RunFrameLoop((int) gm_HandleGegenspionage, 0x657c7) != 0);
	d2_DestroyForm(dlg);
	return 2;
}

/* --- amt_SendAndWaitOfficeCommand.c --- */
int amt_SendSameOfficeCommand(char*, int, int);

/* ADDRESS: GOLDDETL 0x005b8e30 */
/* ADDRESS: GOLDDE 0x005cb1e0 */
int amt_SendAndWaitOfficeCommand(char* entity, int firstEntity, int secondEntity)
{
	int handle;

	handle = amt_SendSameOfficeCommand(entity, firstEntity, secondEntity);
	if (handle != -1) {
		if (entity[2] == 6) {
			while (cm_GetCommandStatus(handle) == 0) {
				cm_StepCommandQueue();
			}
			return cm_GetCommandStatus(handle) != 2;
		}
		return 1;
	}
	return 0;
}

/* --- d2_RunGegenspionageDialog.c --- */

typedef struct Cmd_ge {
	int type;
	char pad4[0x21c - 4];
	ENTITY_RECORD* target;
} Cmd_ge;

/* ADDRESS: GOLDDETL 0x005b8ea0 */
/* ADDRESS: GOLDDE 0x005cb250 */
int d2_RunGegenspionageDialog(ENTITY_RECORD* ent, Cmd_ge* cmd)
{
	ENTITY_RECORD* pa;
	char text[0x200];
	ENTITY_RECORD* pb;
	int i;
	int left;
	int rank;
	int want_a;
	int want_b;
	int h;
	int s;
	int yes;
	int no;

	pb = 0;
	left = 2;
	pa = 0;
	if (cmd->type == 3) {
		rank = ent->role_flags[1];
	}
	else if (cmd->type == 4 && cmd->target != 0) {
		rank = cmd->target->role_flags[1];
	}
	else {
		return 0x60;
	}
	if (rank == 15) {
		want_b = 14;
		want_a = 13;
	}
	else if (rank == 21) {
		want_b = 20;
		want_a = 19;
	}
	else if (rank == 27) {
		want_b = 26;
		want_a = 25;
	}
	else {
		return 0x20;
	}
	for (i = 0; i < 768; i++) {
		if (left == 0) {
			break;
		}
		if (((ENTITY_RECORD*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[i].role_flags[1] == want_a) {
			pa = &((ENTITY_RECORD*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[i];
			left--;
		}
		else if (((ENTITY_RECORD*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[i].role_flags[1] == want_b) {
			pb = &((ENTITY_RECORD*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[i];
			left--;
		}
	}
	if (ent->entity_state != 6 && ent->entity_state != 7) {
		if (ent->role_threshold < 6 || left > 0) {
			return 0x20;
		}
		return amt_SendAndWaitOfficeCommand((char*) ent, (int) pb, (int) pa) ? 0x10 : 0x20;
	}
	if (left > 0) {
		io_FormatTextBuffer(text, (int) "$Z%s", 0x1dcb);
		d2_ShowModalMessageBox(text, 0);
		return 0;
	}
	h = d2_LoadForm(0, 0, "privillegien\\sessel_vertauschen");
	d2_SetOverlayAnimation(0, 0);
	d2_CenterDialogWindows(h);
	d2_SetForm(h, 1);
	s = io_AppendText((char*) (0x1dc9), 6, pb->entity_index, pa->entity_index);
	yes = d2_GetWindowListItem(h, 1, s);
	no = d2_GetWindowListItem(h, 1, s + 1);
	d2_MouseInputTables.d2_DialogButtonAction = -1;
	do {
		if (d2_MouseInputTables.d2_DialogButtonAction != -1) {
			if (d2_CurrentElementId == yes) {
				if (d2_CheckActionBlocker((unsigned char*) ent, 6)) {
					if (amt_SendAndWaitOfficeCommand((char*) ent, (int) pb, (int) pa)) {
						io_FormatTextBuffer(text, 0x1dca);
					}
					else {
						io_FormatTextBuffer(text, (int) "$Z%s", 0x1dcb);
					}
					d2_ShowModalMessageBox(text, 0);
					d2_DialogCloseRequested = 1;
				}
			}
			else if (d2_CurrentElementId == no) {
				d2_DialogCloseRequested = 1;
			}
		}
		if ((*(int*) ((char*) &io_MouseTable.io_ActiveCursorX + 0x20))) {
			d2_DialogCloseRequested = 1;
		}
	} while (main_RunFrameLoop((int) gm_HandleGegenspionage, 0x657c7));
	d2_DestroyForm(h);
	return 1;
}

/* --- d2_ShowIncitingHatredDialog.c --- */

typedef struct {
	int x0;
	int x4;
	__int64 mask;
	int x10;
	char pad14[0x3c];
} DLG_80_Query;
/* SIZE 0x50 */

typedef struct {
	unsigned short id;
	unsigned char type;
	char pad3;
	int handle;
} HatredEntity;
/* SIZE 8 */

int gm_CalcPersonWealth(unsigned short);
int gm_AccumulateTyped2(char* a);
int gm_GetEntityRelation(int a, int i);

/* ADDRESS: GOLDTL 0x005d78e0 */
/* ADDRESS: GOLDDETL 0x005b9140 */
/* ADDRESS: GOLDDE 0x005cb4f0 */
int d2_ShowIncitingHatredDialog(char* actor, char* request)
{
	DLG_80_Query req;
	char buf[0x100];
	HatredEntity* firstEntity;
	HatredEntity* secondEntity;
	int rc;
	int v;
	int w1;
	int w2;
	int d1;
	int d2;
	int dialog;
	int ret;
	int r1;
	int r2;
	int sum;

	if (*(unsigned char*) (actor + 2) != 6) {
		int bv;
		int bw1;
		int bw2;
		int bd1;
		int bd2;
		int bsum;

		if (*(int*) (actor + 0x194) < 4) {
			return 0x20;
		}
		firstEntity = (HatredEntity*) gm_LookupEntityRecordById(*(int*) (request + 0x214));
		if (firstEntity == 0) {
			return 0x20;
		}
		secondEntity = (HatredEntity*) gm_LookupEntityRecordById(*(int*) (request + 0x218));
		if (secondEntity == 0) {
			return 0x20;
		}
		bsum = gm_CalcPersonWealth(secondEntity->id);
		bsum = bsum + gm_CalcPersonWealth(*(volatile unsigned short*) &firstEntity->id);
		bv = (bsum * 0.02f);
		if (gm_AccumulateTyped2(actor) < bv) {
			return 0x20;
		}
		bw1 = gm_RandomMod(0x1e) + 3;
		bw2 = gm_RandomMod(0x1e) + 3;
		bd1 = gm_GetEntityRelation(firstEntity->id, secondEntity->id);
		bd2 = gm_GetEntityRelation(secondEntity->id, firstEntity->id);
		cm_RequestCopyEntityData(firstEntity->handle, secondEntity->handle, bw1 - bd1 - 0x7f, 1);
		cm_RequestCopyEntityData(secondEntity->handle, firstEntity->handle, bw2 - bd2 - 0x7f, 1);
		cm_RequestMoveCredits(-1, *(int*) (actor + 4), *(char*) &gm_ActiveTownIndex, bv);
		cm_RequestModifyHealth(*(int*) (actor + 4), -4);
		if (firstEntity->type == 6 || firstEntity->type == 7) {
			io_FormatTextBuffer(buf, 0x1dd3, secondEntity->id, secondEntity->id);
			he_PostEntityMessage(firstEntity->handle, firstEntity->handle, buf, 0, 0x5fb, "_NACHRICHTEN_HS_20");
		}
		if (secondEntity->type == 6 || secondEntity->type == 7) {
			io_FormatTextBuffer(buf, 0x1dd3, firstEntity->id, firstEntity->id);
			he_PostEntityMessage(secondEntity->handle, secondEntity->handle, buf, 0, 0x5fb, "_NACHRICHTEN_HS_20");
		}
		return 0x10;
	}
	rc = 0;
	memset(&req, 0, sizeof(req));
	req.x4 = 0x400;
	req.x10 = 6;
	req.mask = gm_TargetPersonTypeMask;
	io_FormatTextBuffer(buf, 0x1dcf);
	firstEntity = (HatredEntity*) d2_OpenTargetPicker((char*) &req, (int) buf, 0, 0);
	if (firstEntity == 0) {
		return 0;
	}
	io_FormatTextBuffer(buf, 0x1dd0, firstEntity->id);
	secondEntity = (HatredEntity*) d2_OpenTargetPicker((char*) &req, (int) buf, 0, 0);
	if (secondEntity == 0) {
		return 0;
	}
	sum = gm_CalcPersonWealth(secondEntity->id);
	sum = sum + gm_CalcPersonWealth(*(volatile unsigned short*) &firstEntity->id);
	v = (sum * 0.02f);
	dialog = d2_LoadForm(0, 0, "privillegien\\hass_erzeugen");
	d2_SetOverlayAnimation(0, 0);
	d2_CenterDialogWindows(dialog);
	d2_SetForm(dialog, 1);
	ret = io_AppendText((char*) (0x1dd1), 4, v, firstEntity->id, secondEntity->id);
	r1 = d2_GetWindowListItem(dialog, 1, ret);
	r2 = d2_GetWindowListItem(dialog, 1, ret + 1);
	d2_MouseInputTables.d2_DialogButtonAction = -1;
	do {
		if (d2_MouseInputTables.d2_DialogButtonAction != -1) {
			if (d2_CurrentElementId == r1) {
				if (d2_CheckActionBlocker((unsigned char*) actor, 4) != 0 &&
					gm_CheckEntityStock(actor, v, *(char*) &gm_ActiveTownIndex) != 0) {
					w1 = gm_RandomMod(0x1e) + 3;
					w2 = gm_RandomMod(0x1e) + 3;
					d1 = gm_GetEntityRelation(firstEntity->id, secondEntity->id);
					d2 = gm_GetEntityRelation(secondEntity->id, firstEntity->id);
					cm_RequestCopyEntityData(firstEntity->handle, secondEntity->handle, w1 - d1 - 0x7f, 1);
					cm_RequestCopyEntityData(secondEntity->handle, firstEntity->handle, w2 - d2 - 0x7f, 1);
					cm_RequestMoveCredits(-1, *(int*) (actor + 4), *(char*) &gm_ActiveTownIndex, v);
					cm_RequestModifyHealth(*(int*) (actor + 4), -4);
					io_FormatTextBuffer(buf, 0x1dd2, firstEntity->id, secondEntity->id);
					d2_ShowModalMessageBox(buf, 0);
					if (firstEntity->type == 6 || firstEntity->type == 7) {
						io_FormatTextBuffer(buf, 0x1dd3, secondEntity->id, secondEntity->id);
						he_PostEntityMessage(
							firstEntity->handle,
							firstEntity->handle,
							buf,
							0,
							0x5fb,
							"_NACHRICHTEN_HS_20"
						);
					}
					if (secondEntity->type == 6 || secondEntity->type == 7) {
						io_FormatTextBuffer(buf, 0x1dd3, firstEntity->id, firstEntity->id);
						he_PostEntityMessage(
							secondEntity->handle,
							secondEntity->handle,
							buf,
							0,
							0x5fb,
							"_NACHRICHTEN_HS_20"
						);
					}
					d2_DialogCloseRequested = 1;
					rc = 1;
				}
			}
			else if (d2_CurrentElementId == r2) {
				d2_DialogCloseRequested = 1;
			}
		}
		if ((*(int*) ((char*) &io_MouseTable.io_ActiveCursorX + 0x20))) {
			d2_DialogCloseRequested = 1;
		}
	} while (main_RunFrameLoop((int) d2_ShowIncitingHatredDialog, 0x657c7) != 0);
	d2_DestroyForm(dialog);
	return rc;
}

/* --- gm_HandleDrainTargetAP.c --- */
/* SIZE 0x50 */
typedef struct {
	int a;
	int size;
	__int64 cd;
	int kind;
	int pad14[15];
} gm_DrainTargetAPReq;

/* ADDRESS: GOLDDETL 0x005b96e0 */
/* ADDRESS: GOLDDE 0x005cba90 */
int gm_HandleDrainTargetAP(unsigned char* actor, unsigned char* action)
{
	int result;
	int cancel;
	int ok;
	gm_DrainTargetAPReq req;
	char text[0x200];
	unsigned char* o;
	int dlg;
	int id;
	int h;

	if (actor[2] != 6) {
		if (*(int*) (actor + 0x194) < 2) {
			return 0x20;
		}
		if (*(int*) (actor + 0x1c8) & 0x8000) {
			return 0x20;
		}
		o = (unsigned char*) gm_LookupEntityRecordById(*(int*) (action + 0x214));
		if (o == 0) {
			return 0x60;
		}
		cm_RequestModifyHealth(*(int*) (actor + 4), -2);
		cm_RequestModifyHealth(*(int*) (o + 4), -3);
		cm_RequestChangeBits(*(int*) (actor + 4), 0x1c8, 4, 0x8000, 0);
		if (o[2] == 6 || o[2] == 7) {
			io_FormatTextBuffer(text, 0x1dda, *(unsigned short*) actor, 3);
			he_PostEntityMessage(*(int*) (o + 4), *(int*) (o + 4), text, 0, 0x5fb, "_NACHRICHTEN_HS_20");
		}
		return 0x10;
	}
	result = 2;
	memset(&req, 0, sizeof(req));
	if (*(int*) (actor + 0x1c8) & 0x8000) {
		io_FormatTextBuffer(text, 0x1ce0);
		d2_ShowModalMessageBox(text, 0);
		return 0x81;
	}
	req.size = 0x400;
	req.kind = 6;
	req.cd = gm_TargetPersonTypeMask;
	io_FormatTextBuffer(text, 0x1dd7);
	o = (unsigned char*) d2_OpenTargetPicker((char*) &req, (int) text, 0, 0);
	if (o == 0) {
		return 2;
	}
	dlg = d2_LoadForm(0, 0, "privillegien\\verhoer");
	d2_SetOverlayAnimation(0, 0);
	d2_CenterDialogWindows(dlg);
	d2_SetForm(dlg, 1);
	id = io_AppendText((char*) (0x1dd8), 2, *(unsigned short*) o, *(unsigned short*) o, 3, 2);
	ok = d2_GetWindowListItem(dlg, 1, id);
	cancel = d2_GetWindowListItem(dlg, 1, id + 1);
	d2_MouseInputTables.d2_DialogButtonAction = -1;
	do {
		if (d2_MouseInputTables.d2_DialogButtonAction != -1) {
			if (d2_CurrentElementId == ok) {
				if (d2_CheckActionBlocker(actor, 2)) {
					cm_RequestModifyHealth(*(int*) (actor + 4), -2);
					cm_RequestModifyHealth(*(int*) (o + 4), -3);
					h = cm_RequestChangeBits(*(int*) (actor + 4), 0x1c8, 4, 0x8000, 0);
					while (cm_GetCommandStatus(h) == 0) {
						cm_StepCommandQueue();
					}
					io_FormatTextBuffer(
						text,
						0x1dd9,
						*(unsigned short*) o,
						*(unsigned short*) o,
						3,
						*(unsigned short*) o,
						3
					);
					d2_ShowModalMessageBox(text, 0);
					if (o[2] == 6 || o[2] == 7) {
						io_FormatTextBuffer(text, 0x1dda, *(unsigned short*) actor, 3);
						he_PostEntityMessage(*(int*) (o + 4), *(int*) (o + 4), text, 0, 0x5fb, "_NACHRICHTEN_HS_20");
					}
					d2_DialogCloseRequested = 1;
					result = 0x81;
				}
			}
			else if (d2_CurrentElementId == cancel) {
				d2_DialogCloseRequested = 1;
			}
		}
		if ((*(int*) ((char*) &io_MouseTable.io_ActiveCursorX + 0x20)) != 0) {
			d2_DialogCloseRequested = 1;
		}
	} while (main_RunFrameLoop((int) gm_HandleDrainTargetAP, 0x657c7) != 0);
	d2_DestroyForm(dlg);
	return result;
}

/* --- d2_ShowExpelWorkerDialog.c --- */

typedef struct {
	int a;
	int size;
	int cd_lo;
	int cd_hi;
	int kind;
	int pad14[15];
} ExpelWorkerReq;

unsigned int d2_ShowExpelWorkerDialog(char* entity, int* action);

void gm_TransferEntityBuildings(void* fromEntity, void* toEntity);
char* d2_RunCityScrollMapDialog(int, int*, char*, int, int);

/* Validates the current entity action against its target and executes the
 * action's announce/notify path; returns one of the 0x10/0x20/0x60/0x81 codes. */
/* ADDRESS: GOLD 0x005cbf50 */
/* ADDRESS: GOLDTL 0x005d81f0 */
/* ADDRESS: GOLDDETL 0x005b9a50 */
/* ADDRESS: GOLDDE 0x005cbe00 */
unsigned int d2_ShowExpelWorkerDialog(char* entity, int* action)
{
	ExpelWorkerReq found;
	char text[512];
	char name[256];
	ENTITY_SLOT* ent;
	char* other;
	char* rec;
	ENTITY_SLOT* state_ptr;
	int i;
	int j;
	int count;
	int kid;
	int ret;
	int thr;
	int r;

	if (*(unsigned char*) (entity + 2) != 6) {
		if (*(int*) (entity + 0x194) < 5) {
			return 0x20;
		}
		if (*action == 3 && (*(int*) (entity + 0x1c8) & 0x80) == 0) {
			other = entity;
		}
		else {
			if (*action != 4) {
				goto fail60;
			}
			other = (char*) action[0x87];
			if (other == 0) {
				goto fail60;
			}
			if ((*(int*) (other + 0x1c8) & 0x80) != 0) {
				goto fail60;
			}
		}
		ent = (ENTITY_SLOT*) gm_LookupEntityRecordById(action[0x85]);
		if (ent == 0) {
			goto fail60;
		}
		rec = gm_StartFilteredEntitySearch(1, 1, action[0x86]);
		if (rec == 0) {
			goto fail60;
		}
		cm_RequestModifyHealth(*(int*) (entity + 4), -5);
		cm_RequestChangeBits(*(int*) (other + 4), 0x1c8, 4, 0x80, 0);
		if (((ENTITY_RECORD_VIEW*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[*(unsigned short*) (rec + 0x27)]
					.entity_type == 6 ||
			((ENTITY_RECORD_VIEW*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[*(unsigned short*) (rec + 0x27)]
					.entity_type == 7) {
			io_FormatTextBuffer(text, 0x1ddf, *(unsigned short*) entity, rec, ent->entity_index.u16);
			he_PostEntityMessage(
				*(unsigned short*) (rec + 0x27),
				*(unsigned short*) (rec + 0x27),
				text,
				0,
				0x5fb,
				"_NACHRICHTEN_HS_20"
			);
		}
		gm_TransferEntityBuildings((char*) ent, (void*) gm_CityEntity);
		cm_RequestKillSpieler(ent->entity_id.s32, 1);
		return 0x10;
	}
	memset(&found, 0, sizeof(found));
	if (*action == 3) {
		other = entity;
	}
	else {
		if (*action != 4 || action[0x87] == 0) {
			goto fail60;
		}
		other = (char*) action[0x87];
	}
	if ((*(unsigned char*) (other + 0x1c8) & 0x80) != 0) {
		io_FormatTextBuffer(name, 0x1ce0);
		d2_ShowModalMessageBox(name, 0);
		return 0x81;
	}
	ret = 0;
	found.size = 0x410;
	found.kind = 6;
	found.cd_lo = *(int*) &gm_TargetPersonTypeMask;
	found.cd_hi = ((int*) &gm_TargetPersonTypeMask)[1];
	found.a = 0;
#if defined(REBREW_GOLDDETL) || defined(REBREW_GOLDDE)
	io_FormatTextBuffer(name, 0x1ddc); /* the German v2.06 client has its own text id here */
#else
	io_FormatTextBuffer(name, 0x9b);
#endif
	rec = d2_RunCityScrollMapDialog(1, (int*) &found, name, 0, 0);
	if (rec == 0) {
		return 0;
	}
	if (*(unsigned short*) (rec + 0x27) == 0xffff) {
		return 0;
	}
	state_ptr = (ENTITY_SLOT*) ((ENTITY_RECORD*) &(
		(ENTITY_RECORD_VIEW*) ((char*) spiel_ActorSlots.gm_EntitySlotTable)
	)[*(unsigned short*) (rec + 0x27)]);
	j = d2_LoadForm(0, 0, "privillegien\\arbeiter_ausweisen");
	d2_SetOverlayAnimation(0, 0);
	d2_CenterDialogWindows(j);
	d2_SetForm(j, 1);
	i = io_AppendText((char*) (0x1ddd), 5, state_ptr->entity_index.u16, rec);
	kid = d2_GetWindowListItem(j, 1, i);
	i = d2_GetWindowListItem(j, 1, i + 1);
	d2_MouseInputTables.d2_DialogButtonAction = -1;
	do {
		if (d2_MouseInputTables.d2_DialogButtonAction != -1) {
			if (d2_CurrentElementId == kid) {
				if (d2_CheckActionBlocker((unsigned char*) entity, 5) != 0) {
					cm_RequestModifyHealth(*(int*) (entity + 4), -5);
					thr = cm_RequestChangeBits(*(int*) (other + 4), 0x1c8, 4, 0x80, 0);
					while (cm_GetCommandStatus(thr) == 0) {
						cm_StepCommandQueue();
					}
					io_FormatTextBuffer(text, 0x1dde);
					d2_ShowModalMessageBox(text, 0);
					r = gm_RandomMod(0x300) & 0xffff;
					ent = 0;
					count = 0x300;
					do {
						if (((ENTITY_RECORD_VIEW*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[r].entity_index !=
								0xffff &&
							(*(char**) &((ENTITY_RECORD_VIEW*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[r]
								  .ptr_16c) == rec &&
							((ENTITY_RECORD_VIEW*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[r].entity_type == 0) {
							ent = (ENTITY_SLOT*) ((ENTITY_RECORD*) &(
								(ENTITY_RECORD_VIEW*) ((char*) spiel_ActorSlots.gm_EntitySlotTable)
							)[r]);
							break;
						}
						count -= 1;
						r = (r + 1) % 0x300;
					} while (count != 0);
					if (ent != 0) {
						if (state_ptr->entity_state.u8 == 6 || state_ptr->entity_state.u8 == 7) {
							io_FormatTextBuffer(text, 0x1ddf, *(unsigned short*) entity, rec, ent->entity_index.u16);
							he_PostEntityMessage(
								state_ptr->entity_id.s32,
								state_ptr->entity_id.s32,
								text,
								0,
								0x5fb,
								"_NACHRICHTEN_HS_20"
							);
						}
						gm_TransferEntityBuildings((char*) ent, (void*) gm_CityEntity);
						cm_RequestKillSpieler(ent->entity_id.s32, 1);
					}
					ret = 0x81;
					d2_DialogCloseRequested = 1;
				}
			}
			else if (d2_CurrentElementId == i) {
				d2_DialogCloseRequested = 1;
			}
		}
		if ((*(int*) ((char*) &io_MouseTable.io_ActiveCursorX + 0x20)) != 0) {
			d2_DialogCloseRequested = 1;
		}
	} while (main_RunFrameLoop((int) d2_ShowExpelWorkerDialog, 0x657c7) != 0);
	d2_DestroyForm(j);
	return ret;
fail60:
	return 0x60;
}

/* --- gm_HandleFriedenStiften.c --- */
/* SIZE 0x50 */
typedef struct {
	int a;
	int size;
	__int64 cd;
	int kind;
	int pad14[15];
} gm_FriedenStiftenReq;

/* ADDRESS: GOLDDETL 0x005b9f00 */
/* ADDRESS: GOLDDE 0x005cc2b0 */
int gm_HandleFriedenStiften(unsigned char* e, unsigned char* ctx)
{
	int result;
	int dlg;
	int cancel;
	int ok;
	gm_FriedenStiftenReq req;
	char text[0x200];
	unsigned char* o1;
	unsigned char* o2;
	int a;
	int b;
	int id;

	if (e[2] != 6) {
		a = gm_RandomMod(0x28) + 0xf;
		b = gm_RandomMod(0x28) + 0xf;
		if (*(int*) (e + 0x194) < 3) {
			return 0x20;
		}
		o1 = (unsigned char*) gm_LookupEntityRecordById(*(int*) (ctx + 0x214));
		if (o1 == 0) {
			return 0x60;
		}
		o2 = (unsigned char*) gm_LookupEntityRecordById(*(int*) (ctx + 0x218));
		if (o2 == 0) {
			return 0x60;
		}
		cm_RequestCopyEntityData(*(int*) (o1 + 4), *(int*) (o2 + 4), a, 1);
		cm_RequestCopyEntityData(*(int*) (o2 + 4), *(int*) (o1 + 4), b, 1);
		cm_RequestModifyHealth(*(int*) (e + 4), -3);
		if (o1[2] == 6 || o1[2] == 7) {
			io_FormatTextBuffer(text, 0x1de8, *(unsigned short*) o2, *(unsigned short*) e);
			he_PostEntityMessage(*(int*) (o1 + 4), *(int*) (o1 + 4), text, 0, 0x5ec, "");
		}
		if (o2[2] == 6 || o2[2] == 7) {
			io_FormatTextBuffer(text, 0x1de8, *(unsigned short*) o1, *(unsigned short*) e);
			he_PostEntityMessage(*(int*) (o2 + 4), *(int*) (o2 + 4), text, 0, 0x5ec, "");
		}
		return 0x10;
	}
	result = 0;
	memset(&req, 0, sizeof(req));
	req.size = 0x400;
	req.kind = 6;
	req.cd = gm_TargetPersonTypeMask;
	io_FormatTextBuffer(text, 0x1de4);
	o1 = (unsigned char*) d2_OpenTargetPicker((char*) &req, (int) text, 0, 0);
	if (o1 == 0) {
		return 0;
	}
	io_FormatTextBuffer(text, 0x1de5, *(unsigned short*) o1);
	o2 = (unsigned char*) d2_OpenTargetPicker((char*) &req, (int) text, 0, 0);
	if (o2 == 0) {
		return 0;
	}
	dlg = d2_LoadForm(0, 0, "privillegien\\frieden_stiften");
	d2_SetOverlayAnimation(0, 0);
	d2_CenterDialogWindows(dlg);
	d2_SetForm(dlg, 1);
	id = io_AppendText((char*) (0x1de6), 3, *(unsigned short*) o1, *(unsigned short*) o2);
	ok = d2_GetWindowListItem(dlg, 1, id);
	cancel = d2_GetWindowListItem(dlg, 1, id + 1);
	d2_MouseInputTables.d2_DialogButtonAction = -1;
	do {
		if (d2_MouseInputTables.d2_DialogButtonAction != -1) {
			if (d2_CurrentElementId == ok) {
				if (d2_CheckActionBlocker(e, 3)) {
					a = gm_RandomMod(0x28) + 0xf;
					b = gm_RandomMod(0x28) + 0xf;
					cm_RequestCopyEntityData(*(int*) (o1 + 4), *(int*) (o2 + 4), a, 1);
					cm_RequestCopyEntityData(*(int*) (o2 + 4), *(int*) (o1 + 4), b, 1);
					cm_RequestModifyHealth(*(int*) (e + 4), -3);
					io_FormatTextBuffer(text, 0x1de7, *(unsigned short*) o1, *(unsigned short*) o2);
					d2_ShowModalMessageBox(text, 0);
					if (o1[2] == 6 || o1[2] == 7) {
						io_FormatTextBuffer(text, 0x1de8, *(unsigned short*) o2, *(unsigned short*) e);
						he_PostEntityMessage(*(int*) (o1 + 4), *(int*) (o1 + 4), text, 0, 0x5ec, 0);
					}
					if (o2[2] == 6 || o2[2] == 7) {
						io_FormatTextBuffer(text, 0x1de8, *(unsigned short*) o1, *(unsigned short*) e);
						he_PostEntityMessage(*(int*) (o2 + 4), *(int*) (o2 + 4), text, 0, 0x5ec, 0);
					}
					d2_DialogCloseRequested = 1;
					result = 1;
				}
			}
			else if (d2_CurrentElementId == cancel) {
				d2_DialogCloseRequested = 1;
			}
		}
		if ((*(int*) ((char*) &io_MouseTable.io_ActiveCursorX + 0x20)) != 0) {
			d2_DialogCloseRequested = 1;
		}
	} while (main_RunFrameLoop((int) gm_HandleFriedenStiften, 0x657c7) != 0);
	d2_DestroyForm(dlg);
	return result;
}

/* --- gm_HandleBekehren.c --- */
/* SIZE 0x21c */
typedef struct {
	unsigned short id;
	unsigned char b2;
	char pad3;
	int f4;
	char pad8[4];
	unsigned char bc;
	char padd[0x77];
	unsigned char b84;
	char pad85[0x197];
} gm_BekehrenHouse;

/* ADDRESS: GOLDDETL 0x005ba350 */
/* ADDRESS: GOLDDE 0x005cc700 */
int gm_HandleBekehren(gm_BekehrenHouse* e)
{
	int i;

	if (e->b2 != 6) {
		unsigned int who;
		int money;
		unsigned int rank;

		*(unsigned char*) &rank = e->b84;
		who = e->bc;
		if (*(int*) ((char*) e + 0x194) < 6) {
			return 0x20;
		}
		money = (gm_CalcPersonWealth(e->id) * 0.06f);
		if (gm_AccumulateTyped2((char*) e) < money) {
			return 0x20;
		}
		cm_RequestMoveCredits(-1, e->f4, gm_ActiveTownIndex, money);
		cm_RequestModifyHealth(e->f4, -6);
		for (i = 0; i < 768; i++) {
			if (((gm_BekehrenHouse*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[i].id != 0xffff &&
				((gm_BekehrenHouse*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[i].b2 < 10 &&
				((gm_BekehrenHouse*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[i].b2 != 6 &&
				((gm_BekehrenHouse*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[i].b2 != 7 &&
				((gm_BekehrenHouse*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[i].bc != e->bc) {
				if ((unsigned char) rank >
					gm_RandomMod(0x7e) + ((gm_BekehrenHouse*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[i].b84) {
					cm_BeginPacketFieldDelta(
						(char*) &((gm_BekehrenHouse*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[i],
						((gm_BekehrenHouse*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[i].f4
					);
					cm_AppendPacketFieldDelta(1, 1, 0xc, &who);
					cm_RequestChangeAttribute();
				}
			}
		}
		return 0x10;
	}
	else {
		int ok;
		int dlg;
		int money;
		unsigned char rank;
		int cancel;
		unsigned int who;
		char text[0x100];
		int id;
		int n;
		int result;
		gm_BekehrenHouse* h;

		result = 0;
		money = (gm_CalcPersonWealth(e->id) * 0.06f);
		dlg = d2_LoadForm(0, 0, "privillegien\\bekehren");
		d2_SetOverlayAnimation(0, 0);
		d2_CenterDialogWindows(dlg);
		d2_SetForm(dlg, 1);
		id = io_AppendText((char*) (0x1de1), 6, money);
		ok = d2_GetWindowListItem(dlg, 1, id);
		cancel = d2_GetWindowListItem(dlg, 1, id + 1);
		d2_MouseInputTables.d2_DialogButtonAction = -1;
		do {
			if (d2_MouseInputTables.d2_DialogButtonAction != -1) {
				if (d2_CurrentElementId == ok) {
					n = 0;
					rank = e->b84;
					who = e->bc;
					if (d2_CheckActionBlocker((unsigned char*) e, 6) &&
						gm_CheckEntityStock((char*) e, money, gm_ActiveTownIndex)) {
						cm_RequestMoveCredits(-1, e->f4, gm_ActiveTownIndex, money);
						cm_RequestModifyHealth(e->f4, -6);
						for (i = 0; i < 768; i++) {
							h = &((gm_BekehrenHouse*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[i];
							/* the redundant b2 test keeps the loop pointer on b2, as in the original */
							if (h->id != 0xffff && h->b2 < 10 && h->b2 <= 10 && h->bc != e->bc) {
								if (rank > gm_RandomMod(0x7e) + h->b84) {
									n++;
									cm_BeginPacketFieldDelta((char*) h, h->f4);
									cm_AppendPacketFieldDelta(1, 1, 0xc, &who);
									cm_RequestChangeAttribute();
								}
							}
						}
						io_FormatTextBuffer(text, 0x1de2, n);
						d2_ShowModalMessageBox(text, 0);
						result = 1;
						d2_DialogCloseRequested = 1;
					}
				}
				else if (d2_CurrentElementId == cancel) {
					d2_DialogCloseRequested = 1;
				}
			}
			if ((*(int*) ((char*) &io_MouseTable.io_ActiveCursorX + 0x20)) != 0) {
				d2_DialogCloseRequested = 1;
			}
		} while (main_RunFrameLoop((int) gm_HandleBekehren, 0x657c7) != 0);
		d2_DestroyForm(dlg);
		return result;
	}
}

/* --- gm_HandleAbbitte.c --- */
int gs_ClearTargetStraftaten(int, int);

/* ADDRESS: GOLDDETL 0x005ba690 */
/* ADDRESS: GOLDDE 0x005cca40 */
int gm_HandleAbbitte(char* e, char* o)
{
	int ok;
	int cancel;
	int sl;
	char buf[0x100];
	int n;
	int r;
	int dlg;
	int id;
	int v;

	if (e[2] != 6) {
		n = *(int*) (o + 4);
		if (n < 1 || n > 9 || n > *(int*) (e + 0x194)) {
			return 0x60;
		}
		gs_ClearTargetStraftaten(*(int*) (e + 4), n);
		cm_RequestModifyHealth(*(int*) (e + 4), -*(int*) (o + 4));
	}
	if (e[2] == 6) {
		r = 0;
		dlg = d2_LoadForm(0, 0, "privillegien\\abbitte");
		d2_SetOverlayAnimation(0, 0);
		d2_CenterDialogWindows(dlg);
		d2_SetForm(dlg, 1);
		id = io_AppendText((char*) (0x1dea));
		ok = d2_GetWindowListItem(dlg, 1, id + 1);
		cancel = d2_GetWindowListItem(dlg, 1, id + 2);
		sl = d2_GetWindowListItem(dlg, 1, id);
		d2_SetElementValue(sl, 1, 9, 1);
		d2_MouseInputTables.d2_DialogButtonAction = -1;
		do {
			if (d2_MouseInputTables.d2_DialogButtonAction != -1) {
				if (d2_CurrentElementId == ok) {
					v = d2_GetControlValue(sl);
					if (d2_CheckActionBlocker((unsigned char*) e, v) != 0) {
						cm_RequestModifyHealth(*(int*) (e + 4), -v);
						io_FormatTextBuffer(buf, 0x1deb, gs_ClearTargetStraftaten(*(int*) (e + 4), v));
						d2_ShowModalMessageBox(buf, 0);
						r = 1;
						d2_DialogCloseRequested = 1;
					}
				}
				else if (d2_CurrentElementId == cancel) {
					d2_DialogCloseRequested = 1;
				}
			}
			if ((*(int*) ((char*) &io_MouseTable.io_ActiveCursorX + 0x20)) != 0) {
				d2_DialogCloseRequested = 1;
			}
		} while (main_RunFrameLoop((int) gm_HandleAbbitte, 0x657c7) != 0);
		d2_DestroyForm(dlg);
		return r;
	}
	return 0;
}

/* --- gm_ApplyMiracleEffect.c --- */
typedef struct gm_MiracleF8 {
	unsigned int mask;
	int b;
} gm_MiracleF8;
/* SIZE 0x8 */
/* role and slot records copied by srv_GetEntityOfficeSlot */
typedef struct gm_MiracleOfficeRecord {
	int v[6];
} gm_MiracleOfficeRecord;
/* SIZE 0x18 */
int ai_FindEntityInFavorRange(
	unsigned short* entity,
	int kind,
	int filterLo,
	int filterHi,
	float minimum,
	float maximum,
	int* resultId
);
unsigned int gm_FindEntityCandidatesInRange(
	unsigned short* actor,
	unsigned int requestedCount,
	unsigned int* queryFlags,
	float minimumScore,
	float maximumScore,
	unsigned short* outIds
);

/* ADDRESS: GOLDTL 0x005d9000 */
/* ADDRESS: GOLDDETL 0x005ba860 */
/* ADDRESS: GOLDDE 0x005ccc10 */
void gm_ApplyMiracleEffect(char* actor, int mode)
{
	unsigned char* e = (unsigned char*) actor;
	char msg[0x400];
	char t1[0x400];
	char t2[0x400];
	char t4[0x400];
	char t3[0x400];
	unsigned char* ent;
	ENTITY_RECORD* best;
	int found;
	char delta;
	int i;
	int score;

	if (mode < 0 || mode > 5) {
		return;
	}
	io_FormatTextBuffer(msg, 0x1df7, *(unsigned short*) e);
	if (mode == 0) {
		gm_MiracleF8 f;
		int v;
		int r;

		f.mask = 0x80;
		f.b = 0;
		if (((int (*)(void*, int, gm_MiracleF8, float, float, int*))
				 ai_FindEntityInFavorRange)(e, 2, f, 0.0f, 100.0f, &found) == 0) {
			return;
		}
		gm_ResolveEntityById((void**) &ent, 0, 0, found);
		best =
			&((ENTITY_RECORD*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[((BUILDING_RECORD*) ent)->slot_index.u16];
		v = gm_CalcPersonWealth(best->entity_index);
		r = gm_RandomMod(3) + 2;
		score = ((double) r * ((double) v * 0.01));
		cm_RequestTransferCurrencyNoKill(best->entity_id, -1, gm_ActiveTownIndex, score);
		io_FormatTextBuffer(
			t1,
			0x1df8,
			best->entity_index,
			ent,
			best->entity_index,
			score,
			&gm_TownBaseBlock.gm_TownTable[gm_ActiveTownIndex * 0x2f4 + 0x20]
		);
		strcat(msg, t1);
	}
	else if (mode == 1) {
		int a;

		io_FormatTextBuffer(t1, 0x1df9);
		io_FormatTextBuffer(t2, 0x1dfa);
		sprintf(t3, "%s%s%s", msg, t1, t2);
		io_FormatTextBuffer(t2, 0x1dfb);
		sprintf(t4, "%s%s", msg, t1, t2);
		strcat(msg, t1);
		for (i = 0; i < 768; i++) {
			best = &((ENTITY_RECORD*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[i];
			if (best->entity_index != 0xffff) {
				if (best->unk_024 < -0x14) {
					if (gm_RandomMod(2) != 0) {
						a = abs(best->unk_024 / 2);
						cm_BeginPacketFieldDelta((char*) best, best->entity_id);
						cm_AppendPacketFieldDelta(4, 1, 0x24, (unsigned int*) &a);
						cm_RequestChangeAttribute();
						if (best->entity_state == 6 || best->entity_state == 7) {
							he_PostEntityMessage(best->entity_id, -1, t3, 1, 0x601, 0);
						}
					}
					else {
						if (best->entity_state == 6 || best->entity_state == 7) {
							he_PostEntityMessage(best->entity_id, -1, t4, 1, 0x601, 0);
						}
					}
				}
				else if (best->entity_state == 6 || best->entity_state == 7) {
					he_PostEntityMessage(best->entity_id, -1, msg, 1, 0x601, 0);
				}
			}
		}
		return;
	}
	else if (mode == 2) {
		gm_MiracleF8 f;

		f.mask = 0xa07c43b0;
		f.b = 1;
		if (((int (*)(void*, int, gm_MiracleF8, float, float, int*))
				 ai_FindEntityInFavorRange)(e, 2, f, 0.0f, 100.0f, &found) == 0) {
			return;
		}
		gm_ResolveEntityById((void**) &ent, 0, 0, found);
		best =
			&((ENTITY_RECORD*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[((BUILDING_RECORD*) ent)->slot_index.u16];
		delta = (ent[0x5c] - gm_RandomMod(0x10) - 10);
		if (delta <= 0) {
			return;
		}
		cm_BeginPacketFieldDelta((char*) ent, ((BUILDING_RECORD*) ent)->entity_id.s32);
		cm_AppendPacketFieldDelta(1, 1, 0x5c, (unsigned int*) &delta);
		cm_RequestChangeAttribute();
		io_FormatTextBuffer(t1, 0x1dfc, best->entity_index, ent);
		strcat(msg, t1);
	}
	else if (mode == 3) {
		gm_MiracleOfficeRecord role;
		gm_MiracleOfficeRecord slot;
		unsigned int a;
		unsigned short b;

		a = 0x400800;
		if (gm_FindEntityCandidatesInRange((unsigned short*) e, 1, &a, 0.0f, 100.0f, &b) == 0) {
			return;
		}
		best = &((ENTITY_RECORD*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[b];
		if (srv_GetEntityOfficeSlot((unsigned char*) best, &role, &slot) == 0) {
			return;
		}
		amt_SendOfficeCommand(slot.v[0], 0, 0, 4, 0xff);
		io_FormatTextBuffer(t1, 0x1dfd, best->entity_index, best->entity_index, best->entity_index);
		strcat(msg, t1);
	}
	else if (mode == 4) {
		unsigned int a;
		unsigned short b;
		int picked;
		int n;

		a = 0x300000;
		delta = gm_RandomMod(0x15);
		if (gm_FindEntityCandidatesInRange((unsigned short*) e, 1, &a, 0.0f, 100.0f, &b) == 0) {
			return;
		}
		best = &((ENTITY_RECORD*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[b];
		picked = -1;
		n = gm_RandomMod(5);
		for (i = 5; i != 0;) {
			if (*((unsigned char*) best + 0x80 + n) < 0xe7) {
				picked = n;
				break;
			}
			i--;
			n = (n + 1) % 5;
		}
		if (picked == -1) {
			return;
		}
		cm_BeginPacketFieldDelta((char*) best, best->entity_id);
		cm_AppendPacketFieldValue(1, 1, picked + 0x80, &delta);
		cm_RequestChangeAttribute();
		io_FormatTextBuffer(t1, 0x1dfe, best->entity_index, best->entity_index, picked + 0x16b7);
		strcat(msg, t1);
	}
	else if (mode == 5) {
		ENTITY_RECORD* slots[8];
		gm_MiracleF8 f;
		int id;
		int n;
		int v;
		int bv;

		n = 0;
		for (i = 0; i < 768 && n < 8; i++) {
			if (((ENTITY_RECORD*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[i].entity_state == 6 ||
				((ENTITY_RECORD*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[i].entity_state == 7 ||
				((ENTITY_RECORD*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[i].entity_state == 5) {
				slots[n] = &((ENTITY_RECORD*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[i];
				n++;
			}
		}
		best = slots[0];
		bv = gm_CalcPersonWealth(best->entity_index);
		for (i = 1; i < n; i++) {
			v = gm_CalcPersonWealth(slots[i]->entity_index);
			if (v < bv) {
				bv = v;
				best = slots[i];
			}
		}
		f.mask = 0xb07d43b4;
		f.b = 1;
		if (((int (*)(void*, int, gm_MiracleF8, float, float, int*))
				 ai_FindEntityInFavorRange)(best, 4, f, 0.0f, 100.0f, &id) == 0) {
			return;
		}
		v = gm_RandomMod(5) + 3;
		score = ((float) v * bv * 0.01f);
		gm_ResolveEntityById((void**) &ent, 0, 0, id);
		cm_RequestTransferCurrencyNoKill(best->entity_id, -1, gm_ActiveTownIndex, score);
		io_FormatTextBuffer(t1, 0x1dff, best->entity_index, ent, best->entity_index, score);
		strcat(msg, t1);
	}
	else {
		return;
	}
	for (i = 0; i < 768; i++) {
		if (((ENTITY_RECORD*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[i].entity_state == 6 ||
			((ENTITY_RECORD*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[i].entity_state == 7) {
			he_PostEntityMessage(
				((ENTITY_RECORD*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[i].entity_id,
				-1,
				msg,
				1,
				0x5fe,
				0
			);
		}
	}
}

/* --- gm_HandleWunder.c --- */
/* ADDRESS: GOLD 0x005cd430 */
/* ADDRESS: GOLDDE 0x005cd2e0 */
/* ADDRESS: GOLDTL 0x005d96d0 */
/* ADDRESS: GOLDDETL 0x005baf30 */
int gm_HandleWunder(char* e)
{
	int r;
	int dlg;

	if (e[2] != 6 && e[2] != 7) {
		if (*(int*) (e + 0x194) < 4) {
			return 0x20;
		}
		cm_RequestModifyHealth(*(int*) (e + 4), -4);
		gm_ApplyMiracleEffect(e, gm_RandomMod(6));
		return 0x10;
	}
	if (e[2] == 6) {
		r = 0;
		dlg = d2_LoadForm(0, 0, "privillegien\\wunder");
		d2_SetOverlayAnimation(0, 0);
		d2_CenterDialogWindows(dlg);
		d2_SetForm(dlg, 1);
		io_AppendText((char*) (0x1df6), 4);
		d2_MouseInputTables.d2_DialogButtonAction = -1;
		do {
			if (d2_MouseInputTables.d2_DialogButtonAction != -1) {
#if defined(REBREW_GOLD)
				if (d2_MouseInputTables.d2_DialogButtonAction == 0) {
#else
				if (d2_MouseInputTables.d2_DialogButtonAction == 2) {
#endif
					if (d2_CheckActionBlocker((unsigned char*) e, 4) != 0) {
						cm_RequestModifyHealth(*(int*) (e + 4), -4);
						gm_ApplyMiracleEffect(e, gm_RandomMod(6));
						r = 1;
						d2_DialogCloseRequested = 1;
					}
				}
				else if (d2_MouseInputTables.d2_DialogButtonAction == 1) {
					d2_DialogCloseRequested = 1;
				}
			}
			if ((*(int*) ((char*) &io_MouseTable.io_ActiveCursorX + 0x20)) != 0) {
				d2_DialogCloseRequested = 1;
			}
		} while (main_RunFrameLoop((int) gm_HandleWunder, 0x657c7) != 0);
		d2_DestroyForm(dlg);
		return r;
	}
	return 0;
}

/* --- d2_RunProfessionSelectDialog.c --- */

/* Declared ahead of game_data.h: after it, GOLDTL swaps two loads at +0xe6. */

/* Gold keeps the base of the title text id in the variable of the column width. */
#ifdef REBREW_GOLD
#define TITLE_BASE colW
#else
#define TITLE_BASE base
#endif

void d2_SetControlText(int, int);
int gm_GetRangeStatId(int, int);
#ifdef REBREW_GOLD
#define PROFESSION_ICON_NAME 0xbc
#else
#define PROFESSION_ICON_NAME 0xcc
#endif
unsigned int d2_RunProfessionSelectDialog(unsigned short* actor);
/* Build the character sheet's stat-level button row: lay out the fourteen stat gauges, label them
 * from the opposite-stat table, then run the modal input loop that adjusts one stat at a time. */
/* ADDRESS: GOLD 0x005cd550 */
/* ADDRESS: GOLDDE 0x005cd400 */
/* ADDRESS: GOLDDETL 0x005bb050 */
/* ADDRESS: GOLDTL 0x005d97f0 */
unsigned int d2_RunProfessionSelectDialog(unsigned short* actor)
{
	int nextIdx;
	int dialog;
	int profId;
	int ctrlId;
	int rowH;
	int idx;
	int textBase;
	int padOrProf;
	int colW;
	char ch;
	char* srcIcon;
	unsigned short* ent;
	unsigned int result;
	char buf[512];
	char promptBuf[1024];
	unsigned int* iconPtr;
	char* dstIcon;

	ent = actor;
	if (*(char*) &actor[1] == '\x06') {
		result = 0;
		d2_DispatchTutorialInput(9, 0, 0, 0);
		dialog = d2_LoadForm(0, 0, "privillegien\\CHOOSEPROFESSION2");
		d2_CenterDialogWindows(dialog);
		d2_SetForm(dialog, 0);
		colW = ((((D2_GUI_WINDOW*) ((char*) ((Win_1015f40*) d2_FramePool.d2_Windows) +
									(d2_CurrentWindowId) *D2_WINDOW_SIZE))
					 ->width) -
				0x40) /
			   5;
		rowH = ((((D2_GUI_WINDOW*) ((char*) ((Win_1015f40*) d2_FramePool.d2_Windows) +
									(d2_CurrentWindowId) *D2_WINDOW_SIZE))
					 ->height) -
				0x84) /
			   3;
		padOrProf = (colW - *(short*) ((int) d2_FileObjTable + 0x1d978)) / 2;
		io_AppendText((char*) (0x1d36));
#if defined(REBREW_GOLD) || defined(REBREW_GOLDDETL)
		textBase = *((char*) ent + 9) ? 0x18f : 0x130;
		iconPtr = ((unsigned int*) &txt_TextTable.txt_TextEntries[495]);
#else
		iconPtr = ((unsigned int*) &txt_TextTable.txt_TextEntries[495]);
		textBase = *((char*) ent + 9) ? 0x18f : 0x130;
#endif
		idx = 0;
		do {
			nextIdx = idx + 1;
			profId = gm_CheckStatLevel(*ent, nextIdx);
			ctrlId = d2_AddElementToWindow(
				(idx % 5) * colW + 0x20 + padOrProf,
				(idx / 5) * rowH + 100 + padOrProf,
				idx + 0x5a2,
				d2_CurrentWindowId
			);
			((D2_GUI_CONTROL*) d2_GuiElementTable)[ctrlId].value_05c = 1;
			((D2_GUI_CONTROL*) d2_GuiElementTable)[ctrlId].flags_1d0 = 3;
			d2_SetElementFont(ctrlId, 0x56);
			((D2_GUI_CONTROL*) d2_GuiElementTable)[ctrlId].value_06c = 1;
			((D2_GUI_CONTROL*) d2_GuiElementTable)[ctrlId].value_1dc = 0xffffffce;
			((D2_GUI_CONTROL*) d2_GuiElementTable)[ctrlId].value_1e0 = 0x44;
			if (profId) {
				sprintf(
					buf,
					(char*) *(unsigned int*) ((int) txt_TextTable.txt_TextEntries + 0x74e4),
					gm_GetOppositeStatIndex(profId),
					txt_TextTable.txt_TextEntries[profId + textBase]
				);
			}
			else {
				buf[0] = 0;
			}
			d2_SetControlText(ctrlId, (int) buf);
			((D2_GUI_CONTROL*) d2_GuiElementTable)[ctrlId].width = 0xa4;
			if (profId == *(unsigned char*) ((char*) actor + 0x164)) {
				d2_SetElementEnabled(ctrlId, 0);
			}
			else if (!profId) {
				((D2_GUI_CONTROL*) d2_GuiElementTable)[ctrlId].value_1cc = 0x56;
				((D2_GUI_CONTROL*) d2_GuiElementTable)[ctrlId].value_1d4 = 0xa4;
				srcIcon = (char*) *iconPtr;
				dstIcon = ((char*) &((D2_GUI_CONTROL*) d2_GuiElementTable)[ctrlId] + PROFESSION_ICON_NAME);
				do {
					ch = *srcIcon;
					srcIcon = &srcIcon[1];
					*dstIcon = ch;
					dstIcon = &dstIcon[1];
				} while (ch);
			}
			iconPtr = &iconPtr[1];

			idx = nextIdx;
		} while (idx + 1 <= 0xf);
		d2_MouseInputTables.d2_DialogButtonAction = -1;
		while (main_RunFrameLoop((int) d2_RunProfessionSelectDialog, 0x657c7)) {
			if ((*(int*) ((char*) &io_MouseTable.io_ActiveCursorX + 0x20))) {
				d2_DialogCloseRequested = 1;
			}
			if ((*(int*) ((char*) &io_MouseTable.io_ActiveCursorX + 0x18)) && d2_CurrentElementId != -1) {
				if (he_StartHandlungSearch(2, 2, gm_LocalPlayerSlot, 0, 0x26)) {
#ifndef REBREW_GOLD
					int base;
#endif
					if (*(((char*) spiel_ActorSlots.gm_EntitySlotTable) + gm_LocalPlayerSlot * 0x21c + 9)) {
						TITLE_BASE = 0x18f;
					}
					else {
						TITLE_BASE = 0x130;
					}
					io_FormatTextBuffer(
						buf,
						0x15bd,
						gm_LocalPlayerSlot,
						*(unsigned char*) (((char*) spiel_ActorSlots.gm_EntitySlotTable) + gm_LocalPlayerSlot * 0x21c +
										   0x164) +
							TITLE_BASE - 1
					);
					d2_ShowModalMessageBox(buf, 4);
				}
				else {
					d2_SetFormControlsEnabled(dialog, 0);
					for (idx = 0; idx <= 0xf; idx++) {
						if (d2_MouseInputTables.d2_DialogButtonAction == idx + 0x5a2) {
							break;
						}
					}
					if (idx <= 0xf) {
						int apDelta;
						profId = gm_CheckStatLevel(*actor, idx + 1);
						apDelta = profId ? -4 : -8;
						if (profId != *(unsigned char*) ((char*) actor + 0x164) &&
							d2_CheckActionBlocker((char*) actor, -apDelta)) {
							for (idx = 0; idx <= 0xf; idx++) {
								if (d2_MouseInputTables.d2_DialogButtonAction == idx + 0x5a2) {
									int newProf;
									newProf = gm_CheckStatLevel(*actor, idx + 1);
									if (!newProf) {
										newProf = gm_GetRangeStatId(idx + 1, 1);
									}
									io_FormatTextBuffer(promptBuf, 0x1d37, -apDelta, newProf + textBase);
									if (d2_ShowModalMessageBox(promptBuf, 1)) {
										cm_RequestSetEntityLevel(*(int*) ((char*) actor + 4), newProf);
										cm_RequestModifyHealth(*(int*) ((char*) actor + 4), apDelta);
										d2_DialogCloseRequested = 1;
										result = 0x10;
									}
									break;
								}
							}
						}
					}
					d2_SetFormControlsEnabled(dialog, 1);
				}
			}
		}
		d2_DestroyForm(dialog);
		d2_DispatchTutorialInput(9, 0, 1, 0);
		return result;
	}
	return 0;
}

/* --- gs_StartCourtTrial.c --- */
typedef struct gs_CourtTrialMsg {
	int pad0;
	unsigned char type;
	char pad5[3];
	int src;
	int dst;
	char pad10[0x36 - 0x10];
	unsigned char b36;
	char pad37[0x58 - 0x37];
	int owner;
	int target;
	int who[4];
	char pad70[0xf8 - 0x70];
} gs_CourtTrialMsg;
/* SIZE 0xf8 */

typedef struct gs_CourtTrialEnt {
	unsigned short id;
	char pad2[2];
	int handle;
	char pad8[4];
	char female;
	char padd[0x166 - 0xd];
	unsigned char rank;
	char pad167[0x21c - 0x167];
} gs_CourtTrialEnt;
/* SIZE 0x21c */

/* ADDRESS: GOLDDETL 0x005bb500 */
/* ADDRESS: GOLDDE 0x005cd8c0 */
int gs_StartCourtTrial(gs_CourtTrialEnt* ent, gs_CourtTrialEnt* other, int count, int flag)
{
	unsigned short ids[4];
	int out;
	gs_CourtTrialMsg msg;
	unsigned char* q;
	unsigned int i;

	ids[0] = 0xffff;
	ids[1] = 0xffff;
	ids[2] = 0xffff;
	ids[3] = 0xffff;
	q = (unsigned char*) ((char* (*)(int, ...)) gm_StartFilteredEntitySearch)(1, 6);
	while (q != 0) {
		if (((char) (((BUILDING_PROTOTYPE*) gm_QueryBaseRegistry.lpGebaeudePROT)[*q].category)) == 15) {
			break;
		}
		q = (unsigned char*) gm_FindNextFilteredEntity();
	}
	if (q == 0) {
		return 0x10;
	}

	msg.src = ent->handle;
	msg.dst = ((gs_CourtTrialEnt*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[gm_LocalPlayerSlot].handle;
	msg.owner = ent->handle;
	msg.type = 0x2c;
	msg.b36 = 2;
	msg.target = other->handle;
	ids[0] = other->id;
	msg.who[0] = -1;
	msg.who[1] = -1;
	msg.who[2] = -1;
	msg.who[3] = -1;
	if (flag == 0) {
		for (i = 0; i < 768; i++) {
			if (((gs_CourtTrialEnt*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[i].rank == 13) {
				msg.who[0] = ((gs_CourtTrialEnt*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[i].handle;
				ids[1] = ((gs_CourtTrialEnt*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[i].id;
				break;
			}
		}
		if (msg.who[0] == -1) {
			if ((short) gm_RandomMod(2)) {
				msg.who[0] = ((gs_CourtTrialEnt*) gm_RichterKatholisch)->handle;
				ids[1] = ((gs_CourtTrialEnt*) gm_RichterKatholisch)->id;
			}
			else {
				msg.who[0] = ((gs_CourtTrialEnt*) gm_RichterEvangelisch)->handle;
				ids[1] = ((gs_CourtTrialEnt*) gm_RichterEvangelisch)->id;
			}
		}
	}
	else {
		msg.who[0] = !ent->female ? ((gs_CourtTrialEnt*) gm_RichterKatholisch)->handle
								  : ((gs_CourtTrialEnt*) gm_RichterEvangelisch)->handle;
		ids[1] = !ent->female ? ((gs_CourtTrialEnt*) gm_RichterKatholisch)->id
							  : ((gs_CourtTrialEnt*) gm_RichterEvangelisch)->id;
	}
	if (other->rank != 0x11 && ent->rank != 0x11) {
		for (i = 0; i < 768; i++) {
			if (((gs_CourtTrialEnt*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[i].rank == 0x11) {
				if (count > 2) {
					msg.who[3] = ((gs_CourtTrialEnt*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[i].handle;
				}
				ids[2] = ((gs_CourtTrialEnt*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[i].id;
				break;
			}
		}
	}
	if (!gm_FindFilteredEntity((unsigned short*) ent, 0xc00, 4, (char*) ids, 0, 100.0f, (unsigned short*) &out)) {
		return 0x40;
	}
	if (ids[2] == 0xffff) {
		ids[2] = out;
	}
	else {
		ids[3] = out;
	}
	msg.who[1] = ((gs_CourtTrialEnt*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[out & 0xffff].handle;
	if (!gm_FindFilteredEntity((unsigned short*) ent, 0xc00, 4, (char*) ids, 0, 100.0f, (unsigned short*) &out)) {
		return 0x40;
	}
	msg.who[2] = ((gs_CourtTrialEnt*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[out & 0xffff].handle;
	cm_SendCopyEntityData(&msg);
	return 0x10;
}

/* --- d2_RunBeweiseDetailsTrialDialog.c --- */
#if defined(REBREW_GOLD)
#include "Develop/Units/d2.v1/crime_description.h"

int gs_CollectEvidenceIndicesForTarget(int targetId, int* outIndices, unsigned short holderSlot);
void d2_SortCrimeRecordsByKind(int n, Rec2d_9a3800* arr);
void d2_AddWindowScrollButtons(int x, int y, int win, int target, int id);
void d2_SetElementEnabled(int idx, int flag);
#else
#pragma intrinsic(memset)

typedef struct {
	int name;
	int pad[4];
} D2_TRIAL_CRIME_KIND;

#include "Develop/Units/d2.v1/crime_description.h"

int gs_CollectEvidenceIndicesForTarget(int, int*, unsigned short);
void d2_SortCrimeRecordsByKind(int n, Rec2d_9a3800* arr);
void d2_ShowWrappedText(int, int, int, int, int);
int d2_AddElementToWindow(int x, int y, int id, int win);
#endif

/* ADDRESS: GOLD 0x005cdce0 */
/* ADDRESS: GOLDDE 0x005cdb90 */
/* ADDRESS: GOLDTL 0x005d9f70 */
/* ADDRESS: GOLDDETL 0x005bb7d0 */
int d2_RunBeweiseDetailsTrialDialog(char* actor, char* target)
{
	unsigned short* entity = (unsigned short*) actor;
	unsigned short* other = (unsigned short*) target;
	int flag;
	int sel;
	int n;
	int dlg;
	GM_LAW_ENTRY st;
	int list[32];
	int q[0x88];
	Rec2d_9a3800 rows[32];
	int i;
	int k;
	int w;

	flag = 0;
	sel = -1;
	if (*other == 0xffff) {
		return 0;
	}
	n = gs_CollectEvidenceIndicesForTarget(*(int*) (other + 2), list, *entity);
	if (n < 1) {
		return 0x60;
	}
	for (i = 0; i < n; i++) {
		rows[i] = ((Rec2d_9a3800*) gesetz_Storage.cm_CrimeRecords)[list[i]];
		flag |= (rows[i].x25 == 1);
	}
	if (entity == other) {
		flag = 0;
	}
	d2_SortCrimeRecordsByKind(n, rows);
	dlg = d2_LoadForm(0, 0, "privillegien\\Beweise_Details");
	d2_CenterDialogWindows(dlg);
	d2_SetForm((int) dlg, 2);
	w = d2_CurrentWindowId;
	d2_SetForm((int) dlg, 4);
	d2_AddWindowScrollButtons(-1, -1, d2_CurrentWindowId, w, 0x767);
	d2_SetOverlayAnimation(0, 0);
	d2_SetForm((int) dlg, 1);
	io_AppendText((char*) (0x1742), *other);
	d2_SetForm((int) dlg, 2);
	for (k = 0; k < n; k++) {
		d2_ShowWrappedText(
			((CRIME_DESCRIPTION_VIEW*) &txt_TextTable.txt_TextEntries[5117])[rows[k].x1c].name,
			10,
			k * 0x28 + 10,
			0x13b,
			0x55
		);
		if (gm_GetLawEntry(rows[k].x1c, &st) != 0 && st.severity != 0) {
			for (i = 0; i < st.severity; i++) {
				d2_AddElementToWindow(i * 0x10 + 0x154, k * 0x28 + 10, 0x526, d2_CurrentWindowId);
			}
		}
	}
	memset(q, 0, sizeof(q));
	q[0] = 1;
	d2_SetForm((int) dlg, 3);
	if (gm_CheckPrivilege(0x16, (char*) other, (DLG_69_Query*) q) & 2) {
		io_AppendText((char*) (0x174a));
	}
	else {
		sel = d2_GetWindowListItem(dlg, 3, io_AppendText((char*) (0x1745)));
		if (flag == 0) {
			d2_SetElementEnabled(sel, 0);
		}
	}
	d2_MouseInputTables.d2_DialogButtonAction = -1;
	do {
		if ((*(int*) ((char*) &io_MouseTable.io_ActiveCursorX + 0x20)) != 0) {
			d2_DialogCloseRequested = 1;
		}
		if (d2_MouseInputTables.d2_DialogButtonAction != -1) {
			if (d2_CurrentElementId == sel) {
				gs_StartCourtTrial((gs_CourtTrialEnt*) entity, (gs_CourtTrialEnt*) other, n, 0);
				d2_DialogCloseRequested = 3;
			}
		}
	} while (main_RunFrameLoop((int) d2_RunBeweiseDetailsTrialDialog, 0x657c7) != 0);
	d2_DestroyForm(dlg);
	return 0;
}

/* --- d2_RunBeweiseSichtenDialog.c --- */
#if defined(REBREW_GOLD)

/* SIZE 0x38 */
typedef struct DLG_84_Row {
	char* who;
	int id;
	char pad8[8];
	int x;
	int y;
	char pad18[0x14];
	int a;
	int shown;
	int b;
} DLG_84_Row;

int gs_CollectEvidenceIndicesForTarget(int id, int* ids, unsigned short kind);
void d2_AddWindowScrollButtons(int, int, int, int, int);
int gm_CollectEntityCrimesByGroup(int* ids, int* b, int* c, unsigned short kind);
void d2_SetOverlayAnimation(int, int);
int d2_RunBeweiseDetailsTrialDialog(char* e, char* who);
/* ADDRESS: GOLD 0x005cdfe0 */
int d2_RunBeweiseSichtenDialog(char* e, char* targetEntity)
{
	int result;
	int count;
	int n;
	int dlg;
	char text[0x40];
	int flagCounts[32];
	int groupIds[32];
	int totals[32];
	DLG_84_Row rows[32];
	char* who;
	int win;
	int i;
	int sel;

	result = 0x20;
	if (e[2] != 6 && e[2] != 7) {
		if (e[0x166] == 0x0d) {
			return 0x60;
		}
		who = gm_LookupEntityRecordById(*(int*) (targetEntity + 0x214));
		if (who == 0 || who[0x166] == 0x0d) {
			return 0x60;
		}
		flagCounts[0] =
			gs_CollectEvidenceIndicesForTarget(*(int*) (targetEntity + 0x214), groupIds, *(unsigned short*) e);
		if (flagCounts[0] == 0) {
			return 0x60;
		}
		return gs_StartCourtTrial((gs_CourtTrialEnt*) e, (gs_CourtTrialEnt*) who, flagCounts[0], 0);
	}

	dlg = d2_LoadForm(0, 0, "privillegien\\Beweise_Sichten");
	d2_CenterDialogWindows(dlg);
	d2_SetForm((int) dlg, 1);
	io_AppendText((char*) 0x173f);
	d2_SetForm((int) dlg, 2);
	win = d2_CurrentWindowId;
	d2_SetForm((int) dlg, 3);
	d2_AddWindowScrollButtons(-1, -1, d2_CurrentWindowId, win, 0x767);

	n = gm_CollectEntityCrimesByGroup(groupIds, flagCounts, totals, *(unsigned short*) e);

	for (i = 0, count = 0; i < n; i++) {
		who = gm_LookupEntityRecordById(groupIds[i]);
		if (who != 0) {
			rows[count].who = who;
			rows[count].a = totals[i];
			rows[count].b = flagCounts[i];
			d2_BuildPersonStatusDesc((DLG_11_Sel*) &rows[count]);
			rows[count].shown = 1;
			count++;
		}
	}

	d2_SetForm((int) dlg, 2);
	if (count != 0) {
		for (i = 0; i < count; i++) {
			io_FormatTextBuffer(text, (int) "%i (%i) %s", rows[i].a, rows[i].b, (rows[i].a != 1) + 0x1748);
			rows[i].x = 0x32;
			rows[i].y = i * 0x69 + 10;
			d2_DrawPersonCard(0x32, i * 0x69 + 10, d2_CurrentWindowId, 0x56, (int*) &rows[i], 1);
			d2_CreateRightAlignedText(
				(int) text,
				((GOLD_GUI_WINDOW*) d2_FramePool.d2_Windows)[d2_CurrentWindowId].width - 0x0f,
				i * 0x69 + 10 + 0x2d,
				0xc8,
				0x55
			);
		}
	}
	else {
		io_AppendText((char*) 0x1741, gm_LocalPlayerSlot);
	}

	d2_SetOverlayAnimation(0, 0);
	d2_MouseInputTables.d2_DialogButtonAction = -1;
	do {
		if ((*(int*) ((char*) &io_MouseTable.io_ActiveCursorX + 0x20)) != 0) {
			d2_DialogCloseRequested = 1;
		}
		else if (d2_MouseInputTables.d2_DialogButtonAction != -1) {
			sel = -1;
			for (i = 0; i < count; i++) {
				if (d2_CurrentElementId == rows[i].id) {
					sel = i;
					break;
				}
			}
			if (sel > -1) {
				result = d2_RunBeweiseDetailsTrialDialog(e, rows[sel].who);
			}
		}
	} while (main_RunFrameLoop((int) d2_RunBeweiseSichtenDialog, 0x657c7) != 0);

	d2_DestroyForm(dlg);
	return result;
}
#else
/* SIZE 0x38 */
typedef struct DLG_84_Row {
	char* who;
	int id;
	char pad8[8];
	int x;
	int y;
	char pad18[0x14];
	int a;
	int shown;
	int b;
} DLG_84_Row;

/* SIZE 0x3cc */
struct s_1015f4c {
	int x;
	int y;
	char pad[0x3c4];
};

void d2_AddWindowScrollButtons(int, int, int, int, int);
int d2_RunBeweiseDetailsTrialDialog(char* e, char* who);

/* ADDRESS: GOLDDE 0x005cde90 */
/* ADDRESS: GOLDDETL 0x005bbab0 */
int d2_RunBeweiseSichtenDialog(char* e, char* targetEntity)
{
	int result;
	int count;
	int n;
	int dlg;
	char text[0x40];
	int b[32];
	int ids[32];
	int c[32];
	DLG_84_Row rows[32];
	char* who;
	int win;
	int i;
	int sel;

	result = 0x20;
	if (e[2] != 6 && e[2] != 7) {
		if (e[0x166] == 0xd) {
			return 0x60;
		}
		who = gm_LookupEntityRecordById(*(int*) (targetEntity + 0x214));
		if (who == 0 || who[0x166] == 0xd) {
			return 0x60;
		}
		b[0] = gs_CollectEvidenceIndicesForTarget(*(int*) (targetEntity + 0x214), ids, *(short*) e);
		if (b[0] == 0) {
			return 0x60;
		}
		return gs_StartCourtTrial((gs_CourtTrialEnt*) e, (gs_CourtTrialEnt*) who, b[0], 0);
	}
	dlg = d2_LoadForm(0, 0, "privillegien\\Beweise_Sichten");
	d2_CenterDialogWindows(dlg);
	d2_SetForm((int) dlg, 1);
	io_AppendText((char*) (0x173f));
	d2_SetForm((int) dlg, 2);
	win = d2_CurrentWindowId;
	d2_SetForm((int) dlg, 3);
	d2_AddWindowScrollButtons(-1, -1, d2_CurrentWindowId, win, 0x767);
	n = gm_CollectEntityCrimesByGroup(ids, b, c, *(short*) e);
	for (i = 0, count = 0; i < n; i++) {
		who = gm_LookupEntityRecordById(ids[i]);
		if (who != 0) {
			rows[count].who = who;
			rows[count].a = c[i];
			rows[count].b = b[i];
			d2_BuildPersonStatusDesc((DLG_11_Sel*) &rows[count]);
			rows[count].shown = 1;
			count++;
		}
	}
	d2_SetForm((int) dlg, 2);
	if (count != 0) {
		for (i = 0; i < count; i++) {
			io_FormatTextBuffer(text, (int) "%i (%i) %s", rows[i].a, rows[i].b, (rows[i].a != 1) + 0x1748);
			rows[i].x = 0x32;
			rows[i].y = i * 0x69 + 10;
			d2_DrawPersonCard(0x32, i * 0x69 + 10, d2_CurrentWindowId, 0x56, (int*) &rows[i], 1);
			d2_CreateRightAlignedText(
				(int) text,
				((struct s_1015f4c*) ((s_1015f4c*) ((char*) d2_FramePool.d2_Windows + 0xc)))[d2_CurrentWindowId].x -
					0xf,
				i * 0x69 + 10 + 0x2d,
				0xc8,
				0x55
			);
		}
	}
	else {
		io_AppendText((char*) (0x1741), gm_LocalPlayerSlot);
	}
	d2_SetOverlayAnimation(0, 0);
	d2_MouseInputTables.d2_DialogButtonAction = -1;
	do {
		if ((*(int*) ((char*) &io_MouseTable.io_ActiveCursorX + 0x20)) != 0) {
			d2_DialogCloseRequested = 1;
		}
		else if (d2_MouseInputTables.d2_DialogButtonAction != -1) {
			sel = -1;
			for (i = 0; i < count; i++) {
				if (d2_CurrentElementId == rows[i].id) {
					sel = i;
					break;
				}
			}
			if (sel > -1) {
				result = d2_RunBeweiseDetailsTrialDialog(e, rows[sel].who);
			}
		}
	} while (main_RunFrameLoop((int) d2_RunBeweiseSichtenDialog, 0x657c7));
	d2_DestroyForm(dlg);
	return result;
}
#endif

#if !defined(REBREW_GOLD)
/* --- d2_RunBeweiseDetailsAltTrialDialog.c --- */
#pragma intrinsic(memset)

/* Preserves declaration order required for the native instruction sequence. */
typedef struct {
	int pad[3];
	int count;
	int pad2[5];
} D2_ALT_TRIAL_LAW_STAT;

typedef struct {
	int name;
	int pad[4];
} D2_ALT_TRIAL_CRIME_KIND;

int gs_CollectEvidenceIndicesForTarget(int, int*, unsigned short);
void d2_SortCrimeRecordsByKind(int n, Rec2d_9a3800* arr);
void d2_AddWindowScrollButtons(int x, int y, int win, int target, int id);
void d2_ShowWrappedText(int, int, int, int, int);
int d2_AddElementToWindow(int x, int y, int id, int win);

/* ADDRESS: GOLDTL 0x005da560 */
int d2_RunBeweiseDetailsAltTrialDialog(unsigned short* viewer, unsigned short* subject)
{
	int sel;
	int flag;
	int result;
	int dlg;
	int n;
	GM_LAW_ENTRY st;
	int list[32];
	int q[0x88];
	Rec2d_9a3800 rows[32];
	int i;
	int k;
	int w;

	result = 0x20;
	if (*subject == 0xffff) {
		return 0;
	}
	n = gs_CollectEvidenceIndicesForTarget(((ENTITY_SLOT*) subject)->entity_id.s32, list, *viewer);
	if (n < 1) {
		return 0;
	}
	flag = 0;
	for (i = 0; i < n; i++) {
		rows[i] = ((Rec2d_9a3800*) gesetz_Storage.cm_CrimeRecords)[list[i]];
		flag |= (rows[i].x25 == 1);
	}
	if (viewer == subject) {
		flag = 0;
	}
	d2_SortCrimeRecordsByKind(n, rows);
	dlg = d2_LoadForm(0, 0, "privillegien\\Beweise_Details");
	d2_CenterDialogWindows(dlg);
	d2_SetForm((int) dlg, 2);
	w = d2_CurrentWindowId;
	d2_SetForm((int) dlg, 4);
	d2_AddWindowScrollButtons(-1, -1, d2_CurrentWindowId, w, 0x767);
	d2_SetOverlayAnimation(0, 0);
	d2_SetForm((int) dlg, 1);
	io_AppendText((char*) (0x1742), *subject);
	d2_SetForm((int) dlg, 2);
	for (k = 0; k < n; k++) {
		d2_ShowWrappedText(
			((D2_ALT_TRIAL_CRIME_KIND*) &txt_TextTable.txt_TextEntries[5117])[rows[k].x1c].name,
			10,
			k * 0x28 + 10,
			0x13b,
			0x55
		);
		if (gm_GetLawEntry(rows[k].x1c, &st) != 0 && st.severity != 0) {
			for (i = 0; i < st.severity; i++) {
				d2_AddElementToWindow(i * 0x10 + 0x154, k * 0x28 + 10, 0x526, d2_CurrentWindowId);
			}
		}
	}
	memset(q, 0, sizeof(q));

	q[0] = 1;
	d2_SetForm((int) dlg, 3);
	sel = d2_GetWindowListItem(dlg, 3, io_AppendText((char*) (0x1745)));
	if ((gm_CheckPrivilege(0x16, (char*) subject, (DLG_69_Query*) q) & 2) != 0 || flag == 0) {
		d2_SetElementEnabled(sel, 0);
	}
	d2_MouseInputTables.d2_DialogButtonAction = -1;
	do {
		if ((*(int*) ((char*) &io_MouseTable.io_ActiveCursorX + 0x20)) != 0) {
			d2_DialogCloseRequested = 1;
		}
		if (d2_MouseInputTables.d2_DialogButtonAction != -1) {
			if (d2_CurrentElementId == sel) {
				result = gs_StartCourtTrial((gs_CourtTrialEnt*) viewer, (gs_CourtTrialEnt*) subject, n, 1);
				d2_DialogCloseRequested = 3;
			}
		}
	} while (main_RunFrameLoop((int) d2_RunBeweiseDetailsAltTrialDialog, 0x657c7) != 0);
	d2_DestroyForm(dlg);
	return result;
}
#endif

/* --- d2_RunBeweiseSichtenAltDialog.c --- */
#if defined(REBREW_GOLD)
typedef struct DLG_86_Row {
	char* who;
	int id;
	char pad8[8];
	int x;
	int y;
	char pad18[0x14];
	int a;
	int shown;
	int b;
} DLG_86_Row;

typedef struct WindowMetrics {
	short width;
	char pad[0x3c2];
} WindowMetrics;

#else
/* SIZE 0x38 */
typedef struct DLG_86_Row {
	char* who;
	int id;
	char pad8[8];
	int x;
	int y;
	char pad18[0x14];
	int a;
	int shown;
	int b;
} DLG_86_Row;

/* SIZE 0x3cc */
struct s_1015f4c_alt {
	int x;
	int y;
	char pad[0x3c4];
};

int d2_RunBeweiseSichtenDialog(char*, char*);

#endif

/* ADDRESS: GOLDTL 0x005da820 */
/* ADDRESS: GOLDDETL 0x005bbdc0 */
/* ADDRESS: GOLD 0x005ce2f0 */
/* ADDRESS: GOLDDE 0x005ce1a0 */
int d2_RunBeweiseSichtenAltDialog(char* e, char* request)
{
#if defined(REBREW_GOLD)
	int result;
	int count;
	int n;
	int dlg;
	char text[0x40];
	int b[32];
	int ids[32];
	int c[32];
	DLG_86_Row rows[32];
	char* who;
	int win;
	int i;
	int sel;

	result = 0x20;
	if (e[2] != 6 && e[2] != 7) {
		if (e[0x166] == 0xd) {
			return 0x60;
		}
		who = gm_LookupEntityRecordById(*(int*) (request + 0x214));
		if (who == 0 || who[0x166] == 0xd) {
			return 0x60;
		}
		b[0] = gs_CollectEvidenceIndicesForTarget(*(int*) (request + 0x214), ids, *(short*) e);
		if (b[0] == 0) {
			return 0x60;
		}
		return gs_StartCourtTrial((gs_CourtTrialEnt*) e, (gs_CourtTrialEnt*) who, b[0], 1);
	}
	dlg = d2_LoadForm(0, 0, "privillegien\\Beweise_Sichten");
	d2_CenterDialogWindows(dlg);
	d2_SetForm((int) dlg, 1);
	io_AppendText((char*) (0x173f));
	d2_SetForm((int) dlg, 2);
	win = d2_CurrentWindowId;
	d2_SetForm((int) dlg, 3);
	d2_AddWindowScrollButtons(-1, -1, d2_CurrentWindowId, win, 0x767);
	n = gm_CollectEntityCrimesByGroup(ids, b, c, *(short*) e);
	for (i = 0, count = 0; i < n; i++) {
		who = gm_LookupEntityRecordById(ids[i]);
		if (who != 0) {
			rows[count].who = who;
			rows[count].a = c[i];
			rows[count].b = b[i];
			d2_BuildPersonStatusDesc((DLG_11_Sel*) &rows[count]);
			rows[count].shown = 1;
			count++;
		}
	}
	d2_SetForm((int) dlg, 2);
	if (count != 0) {
		for (i = 0; i < count; i++) {
			io_FormatTextBuffer(text, (int) "%i (%i) %s", rows[i].a, rows[i].b, (rows[i].a != 1) + 0x1748);
			rows[i].x = 0x32;
			rows[i].y = i * 0x69 + 10;
			d2_DrawPersonCard(0x32, i * 0x69 + 10, d2_CurrentWindowId, 0x56, (int*) &rows[i], 1);
			d2_CreateRightAlignedText(
				(int) text,
				((WindowMetrics*) ((char*) d2_FramePool.d2_Windows + 0x8))[d2_CurrentWindowId].width - 0xf,
				i * 0x69 + 10 + 0x2d,
				0xc8,
				0x55
			);
		}
	}
	else {
		io_AppendText((char*) (0x1741), gm_LocalPlayerSlot);
	}
	d2_SetOverlayAnimation(0, 0);
	d2_MouseInputTables.d2_DialogButtonAction = -1;
	do {
		if ((*(int*) ((char*) &io_MouseTable + 0x40)) != 0) {
			d2_DialogCloseRequested = 1;
		}
		else if (d2_MouseInputTables.d2_DialogButtonAction != -1) {
			sel = -1;
			for (i = 0; i < count; i++) {
				if (d2_CurrentElementId == rows[i].id) {
					sel = i;
					break;
				}
			}
			if (sel > -1) {
				result = d2_RunBeweiseDetailsTrialDialog(e, rows[sel].who);
			}
		}
	} while (main_RunFrameLoop((int) d2_RunBeweiseSichtenDialog, 0x657c7));
	d2_DestroyForm(dlg);
	return result;
#else
	int result;
	int count;
	int n;
	int dlg;
	char text[0x40];
	int b[32];
	int ids[32];
	int c[32];
	DLG_86_Row rows[32];
	char* who;
	int win;
	int i;
	int sel;

	result = 0x20;
	if (e[2] != 6 && e[2] != 7) {
		if (e[0x166] == 0xd) {
			return 0x60;
		}
		who = gm_LookupEntityRecordById(*(int*) (request + 0x214));
		if (who == 0 || who[0x166] == 0xd) {
			return 0x60;
		}
		b[0] = gs_CollectEvidenceIndicesForTarget(*(int*) (request + 0x214), ids, *(short*) e);
		if (b[0] == 0) {
			return 0x60;
		}
		return gs_StartCourtTrial((gs_CourtTrialEnt*) e, (gs_CourtTrialEnt*) who, b[0], 1);
	}
	dlg = d2_LoadForm(0, 0, "privillegien\\Beweise_Sichten");
	d2_CenterDialogWindows(dlg);
	d2_SetForm((int) dlg, 1);
	io_AppendText((char*) (0x173f));
	d2_SetForm((int) dlg, 2);
	win = d2_CurrentWindowId;
	d2_SetForm((int) dlg, 3);
	d2_AddWindowScrollButtons(-1, -1, d2_CurrentWindowId, win, 0x767);
	n = gm_CollectEntityCrimesByGroup(ids, b, c, *(short*) e);
	for (i = 0, count = 0; i < n; i++) {
		who = gm_LookupEntityRecordById(ids[i]);
		if (who != 0) {
			rows[count].who = who;
			rows[count].a = c[i];
			rows[count].b = b[i];
			d2_BuildPersonStatusDesc((DLG_11_Sel*) &rows[count]);
			rows[count].shown = 1;
			count++;
		}
	}
	d2_SetForm((int) dlg, 2);
	if (count != 0) {
		for (i = 0; i < count; i++) {
			io_FormatTextBuffer(text, (int) "%i (%i) %s", rows[i].a, rows[i].b, (rows[i].a != 1) + 0x1748);
			rows[i].x = 0x32;
			rows[i].y = i * 0x69 + 10;
			d2_DrawPersonCard(0x32, i * 0x69 + 10, d2_CurrentWindowId, 0x56, (int*) &rows[i], 1);
			d2_CreateRightAlignedText(
				(int) text,
				(((struct s_1015f4c_alt*) ((s_1015f4c*) ((char*) d2_FramePool.d2_Windows + 0xc)))[d2_CurrentWindowId]
					 .x) -
					0xf,
				i * 0x69 + 10 + 0x2d,
				0xc8,
				0x55
			);
		}
	}
	else {
		io_AppendText((char*) (0x1741), gm_LocalPlayerSlot);
	}
	d2_SetOverlayAnimation(0, 0);
	d2_MouseInputTables.d2_DialogButtonAction = -1;
	do {
		if ((*(int*) ((char*) &io_MouseTable.io_ActiveCursorX + 0x20)) != 0) {
			d2_DialogCloseRequested = 1;
		}
		else if (d2_MouseInputTables.d2_DialogButtonAction != -1) {
			sel = -1;
			for (i = 0; i < count; i++) {
				if (d2_CurrentElementId == rows[i].id) {
					sel = i;
					break;
				}
			}
			if (sel > -1) {
				result = d2_RunBeweiseDetailsTrialDialog(e, rows[sel].who);
			}
		}
	} while (main_RunFrameLoop((int) d2_RunBeweiseSichtenDialog, 0x657c7));
	d2_DestroyForm(dlg);
	return result;
#endif
}

/* --- amt_ApplyOfficeSupportEffect.c --- */
/* ADDRESS: GOLDDETL 0x005bc0d0 */
/* ADDRESS: GOLDDE 0x005ce4b0 */
void amt_ApplyOfficeSupportEffect(unsigned short* who, char* e)
{
	int n;
	OFFICE_SLOT list[6];
	char a[0x200];
	char b[0x200];
	int i;
	ENTITY_SLOT* o;

	n = amt_GetOfficeGroup(*(unsigned char*) (e + 0x166));
	n = amt_FindOfficeSlotsByKind(n, 6, list);
	for (i = 0; i < n; i++) {
		if (list[i].mplayerid == -1) {
			continue;
		}
		if (*(int*) (e + 4) == list[i].mplayerid) {
			cm_RequestCopyEntityData(*(int*) (who + 2), list[i].mplayerid, 100, 1);
			if (e[2] == 6 || e[2] == 7) {
				io_FormatTextBuffer(a, 0x1e0a, *who);
				he_PostEntityMessage(*(int*) (e + 4), -1, a, 0, 0x5fb, "_NACHRICHTEN_NEU_05");
			}
		}
		else {
			o = (ENTITY_SLOT*) gm_LookupEntityRecordById(list[i].mplayerid);
			if (o != 0) {
				cm_RequestCopyEntityData(*(int*) (who + 2), list[i].mplayerid, -20, 1);
				if (o->entity_state.c == 6 || o->entity_state.c == 7) {
					io_FormatTextBuffer(b, 0x1e0b, *who, *(unsigned short*) e, *who);
					he_PostEntityMessage(o->entity_id.s32, -1, b, 0, 0x5fb, "_NACHRICHTEN_NEU_06");
				}
			}
		}
	}
	cm_RequestChangeBits(*(int*) (who + 2), 0x1cc, 4, 0x80000, 0);
}

/* --- amt_HandleOfficeSupport.c --- */
typedef struct {
	int x0;
	int x4;
	__int64 mask;
	int x10;
	char pad14[0x3c];
} amt_OfficeSupportQuery;
/* SIZE 0x50 */

/* ADDRESS: GOLDDETL 0x005bc230 */
/* ADDRESS: GOLDDE 0x005ce610 */
int amt_HandleOfficeSupport(char* e, char* o)
{
	amt_OfficeSupportQuery q;
	int cancel;
	char* p;
	unsigned short* h;
	int dlg;
	int id;
	int ok;
	int r;

	if (e[2] != 6) {
		if (*(int*) (e + 0x1cc) & 0x80000) {
			return 0x20;
		}
		p = (char*) gm_LookupEntityRecordById(*(int*) (o + 0x214));
		if (p == 0) {
			return 0x60;
		}
		if (p[0x166] == 0) {
			return 0x60;
		}
		amt_ApplyOfficeSupportEffect((unsigned short*) e, p);
		return 0x10;
	}
	r = 2;
	memset(&q, 0, sizeof(q));
	if (*(int*) (e + 0x1cc) & 0x80000) {
		d2_ShowModalMessageBox((char*) txt_TextTable.txt_TextEntries[7392], 0);
		return 0x81;
	}
	q.x10 = 6;
	q.x4 = 0xc00;
	q.mask = gm_TargetPersonTypeMask;
	h = (unsigned short*) d2_OpenTargetPicker((char*) &q, (int) txt_TextTable.txt_TextEntries[7688], 0, 0);
	if (h == 0) {
		return 2;
	}
	dlg = d2_LoadForm(0, 0, "privillegien\\verhoer");
	d2_SetOverlayAnimation(0, 0);
	d2_CenterDialogWindows(dlg);
	d2_SetForm(dlg, 1);
	id = io_AppendText((char*) (0x1e09), *h);
	ok = d2_GetWindowListItem(dlg, 1, id);
	cancel = d2_GetWindowListItem(dlg, 1, id + 1);
	d2_MouseInputTables.d2_DialogButtonAction = -1;
	do {
		if (d2_MouseInputTables.d2_DialogButtonAction != -1) {
			if (d2_CurrentElementId == ok) {
				amt_ApplyOfficeSupportEffect((unsigned short*) e, (char*) h);
				r = 0x91;
				d2_DialogCloseRequested = 1;
			}
			else if (d2_CurrentElementId == cancel) {
				d2_DialogCloseRequested = 1;
			}
		}
		if ((*(int*) ((char*) &io_MouseTable.io_ActiveCursorX + 0x20)) != 0) {
			d2_DialogCloseRequested = 1;
		}
	} while (main_RunFrameLoop((int) amt_HandleOfficeSupport, 0x657c7) != 0);
	d2_DestroyForm(dlg);
	return r;
}

/* --- d2_ShowExpelWorkersDialog.c --- */
typedef struct {
	int x0;
	char pad4[0x14];
} DLG_87_Law;
/* SIZE 0x18 */

int amt_FindOfficeSlotByType(int, DLG_87_Law*);

/* ADDRESS: GOLDDETL 0x005bc410 */
/* ADDRESS: GOLDDE 0x005ce7f0 */
int d2_ShowExpelWorkersDialog(char* e)
{
	DLG_87_Law x;
	int r;
	int dlg;
	int id;
	int ok;
	int cancel;

	r = 0x22;
	if (e[2] != 6 && e[2] != 7) {
		return 0x20;
	}
	if (amt_FindOfficeSlotByType(*(unsigned char*) (e + 0x166), &x) == 0) {
		return 0x40;
	}
	dlg = d2_LoadForm(0, 0, "privillegien\\arbeiter_ausweisen");
	d2_SetOverlayAnimation(0, 0);
	d2_CenterDialogWindows(dlg);
	d2_SetForm((int) dlg, 1);
	io_AppendText((char*) (0x1e24), (e[9] != 0 ? 0x27b : 0x253) + *(unsigned char*) (e + 0x166));
	id = io_AppendText((char*) (0x1e25));
	ok = d2_GetWindowListItem(dlg, 1, id);
	cancel = d2_GetWindowListItem(dlg, 1, id + 1);
	d2_MouseInputTables.d2_DialogButtonAction = -1;
	do {
		if ((*(int*) ((char*) &io_MouseTable.io_ActiveCursorX + 0x20)) != 0) {
			d2_DialogCloseRequested = 1;
		}
		else if (d2_MouseInputTables.d2_DialogButtonAction != -1) {
			if (d2_CurrentElementId == ok) {
				amt_SendOfficeCommand(
					x.x0,
					0,
					0,
					(*(unsigned short*) ((char*) &gm_ClockTimestampNow + 0x4)) > 13 ? 0xff : 3,
					0xff
				);
				r = 0x90;
				d2_DialogCloseRequested = 1;
			}
			else if (d2_CurrentElementId == cancel) {
				d2_DialogCloseRequested = 1;
			}
		}
	} while (main_RunFrameLoop((int) d2_ShowExpelWorkersDialog, 0x657c7) != 0);
	d2_DestroyForm(dlg);
	return r;
}

/* --- gm_HandleVerhoer.c --- */
/* SIZE 0x50 */
typedef struct {
	int a;
	int size;
	__int64 cd;
	int kind;
	int pad14[15];
} gm_VerhoerReq;

/* SIZE 0x18 */
typedef struct {
	int f0;
	char pad4[0x14];
} gm_VerhoerInfo;

void gm_ModifyHealth(int, int);

/* ADDRESS: GOLDDETL 0x005bc570 */
/* ADDRESS: GOLDDE 0x005ce950 */
int gm_HandleVerhoer(unsigned char* e, unsigned char* action)
{
	int result;
	int cancel;
	int ok;
	gm_VerhoerInfo info;
	gm_VerhoerReq req;
	char text[0x200];
	unsigned char* o;
	int dlg;
	int id;
	int h;

	if (e[2] != 6) {
		if (*(int*) (e + 0x1cc) & 0x40000) {
			return 0x20;
		}
		if (*(int*) (e + 0x194) < 8) {
			return 0x20;
		}
		o = (unsigned char*) gm_LookupEntityRecordById(*(int*) (action + 0x214));
		if (o == 0) {
			return 0x60;
		}
		if (o[0x166] == 0) {
			return 0x60;
		}
		if (!amt_FindOfficeSlotByType(o[0x166], (DLG_87_Law*) &info)) {
			return 0x40;
		}
		amt_SendOfficeCommand(
			info.f0,
			0,
			0,
			(*(unsigned short*) ((char*) &gm_ClockTimestampNow + 0x4)) > 0xd ? 0xff : 3,
			0xff
		);
		gm_ModifyHealth(*(int*) (e + 4), -8);
		cm_RequestChangeBits(*(int*) (e + 4), 0x1cc, 4, 0x40000, 0);
		if (o[2] == 6 || o[2] == 7) {
			io_FormatTextBuffer(text, 0x1e10, *(unsigned short*) e, o[9] == 0 ? 0x253 : o[0x166] + 0x27b);
			he_PostEntityMessage(*(int*) (o + 4), -1, text, 0, 0x5fb, "_NACHRICHTEN_NEU_07");
		}
		return 0x10;
	}
	result = 2;
	memset(&req, 0, sizeof(req));
	if (*(int*) (e + 0x1cc) & 0x40000) {
		d2_ShowModalMessageBox((txt_TextTable.txt_TextEntries[7392]), 0);
		return 0x81;
	}
	req.size = 0xc00;
	req.kind = 6;
	req.cd = gm_TargetPersonTypeMask;
	o = (unsigned char*) d2_OpenTargetPicker((char*) &req, (int) txt_TextTable.txt_TextEntries[7694], 0, 0);
	if (o == 0) {
		return 2;
	}
	if (!amt_FindOfficeSlotByType(o[0x166], (DLG_87_Law*) &info)) {
		return 0x40;
	}
	dlg = d2_LoadForm(0, 0, "privillegien\\verhoer");
	d2_SetOverlayAnimation(0, 0);
	d2_CenterDialogWindows(dlg);
	d2_SetForm(dlg, 1);
	id = io_AppendText((char*) (0x1e0f), *(unsigned short*) o);
	ok = d2_GetWindowListItem(dlg, 1, id);
	cancel = d2_GetWindowListItem(dlg, 1, id + 1);
	d2_MouseInputTables.d2_DialogButtonAction = -1;
	do {
		if (d2_MouseInputTables.d2_DialogButtonAction != -1) {
			if (d2_CurrentElementId == ok && d2_CheckActionBlocker(e, 8)) {
				amt_SendOfficeCommand(
					info.f0,
					0,
					0,
					(*(unsigned short*) ((char*) &gm_ClockTimestampNow + 0x4)) > 0xd ? 0xff : 3,
					0xff
				);
				gm_ModifyHealth(*(int*) (e + 4), -8);
				h = cm_RequestChangeBits(*(int*) (e + 4), 0x1cc, 4, 0x40000, 0);
				while (h != -1 && cm_GetCommandStatus(h) == 0) {
					cm_StepCommandQueue();
				}
				d2_DialogCloseRequested = 1;
				result = 0x91;
				if (o[2] == 6 || o[2] == 7) {
					io_FormatTextBuffer(text, 0x1e10, *(unsigned short*) e, o[9] == 0 ? 0x253 : o[0x166] + 0x27b);
					he_PostEntityMessage(*(int*) (o + 4), -1, text, 0, 0x5fb, 0);
				}
			}
			else if (d2_CurrentElementId == cancel) {
				d2_DialogCloseRequested = 1;
			}
		}
		if ((*(int*) ((char*) &io_MouseTable.io_ActiveCursorX + 0x20)) != 0) {
			d2_DialogCloseRequested = 1;
		}
	} while (main_RunFrameLoop((int) gm_HandleVerhoer, 0x657c7) != 0);
	d2_DestroyForm(dlg);
	return result;
}

/* --- amt_SendAction0x45.c --- */
/* SIZE 0xf8 */
typedef struct {
	int h0;
	unsigned char kind;
	char p5[3];
	int owner;
	int entity;
	char p10[0x18];
	pos14_7f4c00 timestamp;

	unsigned char flag;
	char p37[0x21];
	int v58;
	int v5c;
	int v60;
	char p64[0x94];
} amt_Action0x45Msg;

/* ADDRESS: GOLDDETL 0x005bc970 */
/* ADDRESS: GOLDDE 0x005ced50 */
void amt_SendAction0x45(char* owner, char* target, int mode)
{
	amt_Action0x45Msg msg;

	memset(&msg, 0, sizeof(msg));
	msg.kind = 0x45;
	msg.owner = *(int*) (owner + 4);
	msg.entity = -1;
	msg.timestamp.a = (*(int*) &gm_ClockTimestampNow);
	msg.timestamp.b = (*(int*) ((char*) &gm_ClockTimestampNow + 0x4));
	msg.timestamp.c = (*(int*) ((char*) &gm_ClockTimestampNow + 0x8));
	msg.timestamp.d = (*(short*) ((char*) &gm_ClockTimestampNow + 0xc));
	msg.flag = 2;
	msg.v58 = *(int*) (owner + 4);
	msg.v5c = *(int*) (target + 4);
	msg.v60 = mode;
	cm_SendCopyEntityData(&msg);
}

/* --- d2_OpenVerhoerDialog.c --- */

typedef struct {
	int x0;
	int x4;
	__int64 mask;
	int x10;
	char pad14[0x3c];
} DLG_88_Query;
/* SIZE 0x50 */

/* ADDRESS: GOLDDETL 0x005bca00 */
/* ADDRESS: GOLDDE 0x005cede0 */
int d2_OpenVerhoerDialog(char* e, char* o)
{
	DLG_88_Query q;
	int cancel;
	char* p;
	unsigned short* g;
	int dlg;
	int id;
	int ok;
	int h;
	int r;

	if (e[2] != 6) {
		if (*(int*) (e + 0x1c8) & 0x100) {
			return 0x20;
		}
		if (*(int*) (e + 0x194) < 4) {
			return 0x20;
		}
		p = gm_LookupEntityRecordById(*(int*) (o + 0x214));
		if (p == 0) {
			return 0x60;
		}
		if (p[0x166] == 0) {
			return 0x60;
		}
		amt_SendAction0x45(e, p, 1);
		return 0x10;
	}
	r = 2;
	memset(&q, 0, sizeof(q));
	if (*(int*) (e + 0x1c8) & 0x100) {
		d2_ShowModalMessageBox((char*) txt_TextTable.txt_TextEntries[7392], 0);
		return 0x81;
	}
	q.x10 = 6;
	q.x4 = 0xc00;
	q.mask = gm_TargetPersonTypeMask;
	g = (unsigned short*) d2_RunOfficeListDialog(4, (int) &q, (int) txt_TextTable.txt_TextEntries[7702], (int) "", 0);
	if (g == 0) {
		return 2;
	}
	dlg = d2_LoadForm(0, 0, "privillegien\\verhoer");
	d2_SetOverlayAnimation(0, 0);
	d2_CenterDialogWindows(dlg);
	d2_SetForm((int) dlg, 1);
	id = io_AppendText((char*) (0x1e17), *g, 4);
	ok = d2_GetWindowListItem(dlg, 1, id);
	cancel = d2_GetWindowListItem(dlg, 1, id + 1);
	d2_MouseInputTables.d2_DialogButtonAction = -1;
	do {
		if (d2_MouseInputTables.d2_DialogButtonAction != -1) {
			if (d2_CurrentElementId == ok && d2_CheckActionBlocker((unsigned char*) e, 4) != 0) {
				h = ((int (*)(char*, char*, int)) amt_SendAction0x45)(e, (char*) g, 1);
				while (h != -1 && cm_GetCommandStatus(h) == 0) {
					cm_StepCommandQueue();
				}
				d2_DialogCloseRequested = 1;
				r = 0x91;
			}
			else if (d2_CurrentElementId == cancel) {
				d2_DialogCloseRequested = 1;
			}
		}
		if ((*(int*) ((char*) &io_MouseTable.io_ActiveCursorX + 0x20)) != 0) {
			d2_DialogCloseRequested = 1;
		}
	} while (main_RunFrameLoop((int) d2_OpenVerhoerDialog, 0x657c7) != 0);
	d2_DestroyForm(dlg);
	return r;
}

/* --- gm_HandleVerhoerMode2.c --- */
typedef struct {
	int x0;
	int x4;
	__int64 mask;
	int x10;
	char pad14[0x3c];
} gm_VerhoerMode2Query;
/* SIZE 0x50 */

/* ADDRESS: GOLDDETL 0x005bcc40 */
/* ADDRESS: GOLDDE 0x005cf020 */
int gm_HandleVerhoerMode2(char* e, char* o)
{
	gm_VerhoerMode2Query q;
	int cancel;
	char* p;
	unsigned short* g;
	int dlg;
	int id;
	int ok;
	int h;
	int r;

	if (e[2] != 6) {
		if (*(int*) (e + 0x1c8) & 0x100) {
			return 0x20;
		}
		if (*(int*) (e + 0x194) < 4) {
			return 0x20;
		}
		p = (char*) gm_LookupEntityRecordById(*(int*) (o + 0x214));
		if (p == 0) {
			return 0x60;
		}
		if (p[0x166] == 0) {
			return 0x60;
		}
		amt_SendAction0x45(e, p, 2);
		return 0x10;
	}
	r = 2;
	memset(&q, 0, sizeof(q));
	if (*(int*) (e + 0x1c8) & 0x100) {
		d2_ShowModalMessageBox((char*) txt_TextTable.txt_TextEntries[7392], 0);
		return 0x81;
	}
	q.x10 = 6;
	q.x4 = 0xc00;
	q.mask = gm_TargetPersonTypeMask;
	g = (unsigned short*) d2_RunOfficeListDialog(5, (int) &q, (int) txt_TextTable.txt_TextEntries[7709], (int) "", 0);
	if (g == 0) {
		return 2;
	}
	dlg = d2_LoadForm(0, 0, "privillegien\\verhoer");
	d2_SetOverlayAnimation(0, 0);
	d2_CenterDialogWindows(dlg);
	d2_SetForm(dlg, 1);
	id = io_AppendText((char*) (0x1e1e), *g, 4);
	ok = d2_GetWindowListItem(dlg, 1, id);
	cancel = d2_GetWindowListItem(dlg, 1, id + 1);
	d2_MouseInputTables.d2_DialogButtonAction = -1;
	do {
		if (d2_MouseInputTables.d2_DialogButtonAction != -1) {
			if (d2_CurrentElementId == ok && d2_CheckActionBlocker((unsigned char*) e, 4) != 0) {
				h = ((int (*)(char*, char*, int)) amt_SendAction0x45)(e, (char*) g, 2);
				while (h != -1 && cm_GetCommandStatus(h) == 0) {
					cm_StepCommandQueue();
				}
				d2_DialogCloseRequested = 1;
				r = 0x91;
			}
			else if (d2_CurrentElementId == cancel) {
				d2_DialogCloseRequested = 1;
			}
		}
		if ((*(int*) ((char*) &io_MouseTable.io_ActiveCursorX + 0x20)) != 0) {
			d2_DialogCloseRequested = 1;
		}
	} while (main_RunFrameLoop((int) gm_HandleVerhoerMode2, 0x657c7) != 0);
	d2_DestroyForm(dlg);
	return r;
}

/* --- d2_ShowChooseProfessionDialog2.c --- */
#if defined(REBREW_GOLD)

/* SIZE 0xf8 */
struct ProfessionChoiceMessage {
	int f0;
	char b4;
	char pad5[3];
	int request_handle;
	int fc;
	char pad10[0x26];
	char b36;
	char pad37[0x21];
	int actor_handle;
	char stat_id;
	char pad5d[3];
	int wealth_amount;
	char pad64[0x94];
};

typedef struct DLG_89_ProfessionActorView {
	unsigned short id;
	short pad2;
	int handle;
} DLG_89_ProfessionActorView;

typedef struct DLG_89_ProfessionRequestView {
	unsigned short id;
	short pad2;
	int handle;
	char pad8;
	unsigned char female;
} DLG_89_ProfessionRequestView;

typedef struct DLG_89_ProfessionLayoutView {
	char pad0[0x1d978];
	short item_width;
} DLG_89_ProfessionLayoutView;

int gm_GetRangeStatId(int range, int level);

/* ADDRESS: GOLD 0x005cf3b0 */
/* ADDRESS: GOLDDE 0x005cf260 */
int d2_ShowChooseProfessionDialog2(void* actor, void* request)
{
	DLG_89_ProfessionActorView* actor_view = actor;
	DLG_89_ProfessionRequestView* request_view = request;
	int column_width;
	int wealth_amount;
	int form_index;
	int row_height;
	struct ProfessionChoiceMessage message;
	int item_inset;
	int control_id;
	char* text_dest;
	char* text_src;
	int action_index;
	char text_byte;
	int item_number;
	int clicked;

	wealth_amount = (gm_CalcPersonWealth(actor_view->id) * 0.015f);
	form_index = d2_LoadForm(0, 0, "privillegien\\CHOOSEPROFESSION2");
	d2_CenterDialogWindows(form_index);
	d2_SetForm(form_index, 0);
	column_width = ((((GOLD_GUI_WINDOW*) d2_FramePool.d2_Windows)[d2_CurrentWindowId].width) - 0x40) / 5;
	row_height = ((((GOLD_GUI_WINDOW*) d2_FramePool.d2_Windows)[d2_CurrentWindowId].height) - 0x84) / 3;
	item_inset = (column_width - ((DLG_89_ProfessionLayoutView*) d2_FileObjTable)->item_width) / 2;
	io_AppendText((char*) (0x1a9a), (request_view->female != 0) + 0x1aa0, request_view->id, wealth_amount);
	for (item_number = 1; item_number <= 15; item_number++) {
		control_id = d2_AddElementToWindow(
			(item_number - 1) % 5 * column_width + item_inset + 0x20,
			(item_number - 1) / 5 * row_height + item_inset + 0x64,
			item_number - 1 + 0x5a2,
			d2_CurrentWindowId
		);
		(((D2_GUI_CONTROL*) d2_GuiElementTable)[control_id].value_05c) = 1;
		(((D2_GUI_CONTROL*) d2_GuiElementTable)[control_id].flags_1d0) = 3;
		text_src = txt_TextTable.txt_TextEntries[495 + item_number - 1];
		text_dest = ((char*) d2_GuiElementTable + control_id * 0x2ec + 0xbc);
		do {
			text_byte = *text_src++;
			*text_dest++ = text_byte;
		} while (text_byte != 0);
		(((D2_GUI_CONTROL*) d2_GuiElementTable)[control_id].value_1cc) = 0x56;
	}
	clicked = 0;
	while (main_RunFrameLoop((int) d2_ShowChooseProfessionDialog2, hud_State.main_LoopFlags) != 0) {
		if ((*(int*) ((char*) &io_MouseTable.io_ActiveCursorX + 0x20)) != 0) {
			d2_DialogCloseRequested = 1;
		}
		else if ((*(int*) ((char*) &io_MouseTable.io_ActiveCursorX + 0x18)) != 0) {
			clicked = 1;
			for (action_index = 0; action_index <= 15; action_index++) {
				if (d2_MouseInputTables.d2_DialogButtonAction == action_index + 0x5a2) {
					message.b36 = 0x12;
					message.request_handle = request_view->handle;
					message.b4 = 0x5e;
					message.fc = -1;
					message.actor_handle = actor_view->handle;
					message.stat_id = gm_GetRangeStatId(action_index + 1, clicked);
					message.wealth_amount = wealth_amount;
					cm_SendCopyEntityData(&message);
					d2_DialogCloseRequested = clicked;
					break;
				}
			}
		}
	}
	d2_DestroyForm(form_index);
	return clicked;
}
#else

/* SIZE 0xf8 */
struct ProfessionChoiceMessage {
	int f0;
	char b4;
	char pad5[3];
	int request_handle;
	int fc;
	char pad10[0x26];
	char b36;
	char pad37[0x21];
	int actor_handle;
	char stat_id;
	char pad5d[3];
	int wealth_amount;
	char pad64[0x94];
};

typedef struct DLG_89_ProfessionActorView {
	unsigned short id;
	short pad2;
	int handle;
} DLG_89_ProfessionActorView;

typedef struct DLG_89_ProfessionRequestView {
	unsigned short id;
	short pad2;
	int handle;
	char pad8;
	unsigned char female;
} DLG_89_ProfessionRequestView;

typedef struct DLG_89_ProfessionLayoutView {
	char pad0[0x1d978];
	short item_width;
} DLG_89_ProfessionLayoutView;

int gm_GetRangeStatId(int range, int level);

/* ADDRESS: GOLDDETL 0x005bce80 */
/* ADDRESS: GOLDTL 0x005db8e0 */
int d2_ShowChooseProfessionDialog2(void* actor, void* request)
{
	DLG_89_ProfessionActorView* actor_view = actor;
	DLG_89_ProfessionRequestView* request_view = request;
	int column_width;
	int wealth_amount;
	int form_index;
	int row_height;
	struct ProfessionChoiceMessage message;
	int item_inset;
	int control_id;
	char* text_dest;
	char* text_src;
	int action_index;
	char text_byte;
	int item_number;
	int clicked;

	wealth_amount = (gm_CalcPersonWealth(actor_view->id) * 0.015f);
	form_index = d2_LoadForm(0, 0, "privillegien\\CHOOSEPROFESSION2");
	d2_CenterDialogWindows(form_index);
	d2_SetForm(form_index, 0);
	column_width = ((((D2_WIN*) ((Win_1015f40*) d2_FramePool.d2_Windows))[d2_CurrentWindowId].width) - 0x40) / 5;
	row_height = ((((D2_WIN*) ((Win_1015f40*) d2_FramePool.d2_Windows))[d2_CurrentWindowId].height) - 0x84) / 3;
	item_inset = (column_width - ((DLG_89_ProfessionLayoutView*) d2_FileObjTable)->item_width) / 2;
	io_AppendText((char*) (0x1a9a), (request_view->female != 0) + 0x1aa0, request_view->id, wealth_amount);
	for (item_number = 1; item_number <= 15; item_number++) {
		control_id = d2_AddElementToWindow(
			(item_number - 1) % 5 * column_width + item_inset + 0x20,
			(item_number - 1) / 5 * row_height + item_inset + 0x64,
			item_number - 1 + 0x5a2,
			d2_CurrentWindowId
		);
		((D2_CONTROL_TL*) d2_GuiElementTable)[control_id].value_05c = 1;
		((D2_CONTROL_TL*) d2_GuiElementTable)[control_id].flags_1d0 = 3;
		text_src = txt_TextTable.txt_TextEntries[495 + item_number - 1];
		text_dest = ((char*) &((D2_CONTROL_TL*) d2_GuiElementTable)[control_id] + 0xcc);
		do {
			text_byte = *text_src++;
			*text_dest++ = text_byte;
		} while (text_byte != 0);
		((D2_CONTROL_TL*) d2_GuiElementTable)[control_id].value_1cc = 0x56;
	}
	clicked = 0;
	while (main_RunFrameLoop((int) d2_ShowChooseProfessionDialog2, hud_State.main_LoopFlags) != 0) {
		if ((*(int*) ((char*) &io_MouseTable.io_ActiveCursorX + 0x20)) != 0) {
			d2_DialogCloseRequested = 1;
		}
		else if ((*(int*) ((char*) &io_MouseTable.io_ActiveCursorX + 0x18)) != 0) {
			clicked = 1;
			for (action_index = 0; action_index <= 15; action_index++) {
				if (d2_MouseInputTables.d2_DialogButtonAction == action_index + 0x5a2) {
					message.b36 = 0x12;
					message.request_handle = request_view->handle;
					message.b4 = 0x5e;
					message.fc = -1;
					message.actor_handle = actor_view->handle;
					message.stat_id = gm_GetRangeStatId(action_index + 1, clicked);
					message.wealth_amount = wealth_amount;
					cm_SendCopyEntityData(&message);
					d2_DialogCloseRequested = clicked;
					break;
				}
			}
		}
	}
	d2_DestroyForm(form_index);
	return clicked;
}
#endif

#if !defined(REBREW_GOLD)
/* --- d2_RunStudiumOfferDialog.c --- */
typedef struct DLG_90_Player {
	char name[0x2f4];
} DLG_90_Player;
/* SIZE 0x2f4 */

typedef struct Share {
	int amount;
	int kind;
	int goal;
} Share;

/* SIZE 0x2f4 */
typedef struct {
	char pad0[0x5c];
	int shown;
	char pad60[0x1d0 - 0x60];
	int style;
	char pad1d4[0x2f4 - 0x1d4];
} DLG_90_Slot;

/* SIZE 0xf8 */
struct msg_studium {
	int f0;
	char b4;
	char pad5[3];
	int f8;
	int fc;
	char pad10[0x26];
	char b36;
	char pad37[0x21];
	int f58;
	char pad5c[4];
	int f60;
	char b64;
	char b65;
	char pad66[0x92];
};

/* SIZE 0x21c */

void gm_CalcStudiumOffers(ENTITY_RECORD*, Share*);

/* ADDRESS: GOLDDETL 0x005bd100 */
int d2_RunStudiumOfferDialog(int unused, unsigned short* p)
{
	int dlg;
	int ids[4];
	Share shares[3];
	struct msg_studium m;
	char text[0x100];
	int result;
	int i;

	gm_CalcStudiumOffers(&((ENTITY_RECORD*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[gm_LocalPlayerSlot], shares);
	dlg = d2_LoadForm(0, 0, "special\\uni");
	d2_CenterDialogWindows(dlg);
	d2_SetForm((int) dlg, 1);
	io_AppendText((char*) (0x1a9d), (((unsigned char*) p)[9] != 0) + 0x1aa0, *p, 5);
	d2_SetForm((int) dlg, 2);
	for (i = 0; i < 3; i++) {
		ids[i] = d2_AddElementToWindow(0x14, i * 0x5a + 10, 0x4c6, d2_CurrentWindowId);
		(*&((D2_CONTROL_TL*) d2_GuiElementTable)[ids[i]].value_05c) = 1;
		(*&((D2_CONTROL_TL*) d2_GuiElementTable)[ids[i]].flags_1d0) = 3;
		io_FormatTextBuffer(text, (int) "%s", ((DLG_90_Player*) gm_TownBaseBlock.gm_TownTable)[i + 1].name);
		d2_ShowTxt(0xbe, i * 0x5a + 10, text, d2_CurrentWindowId);
		io_FormatTextBuffer(text, (int) "%s", shares[i].kind + 0x16b7);
		d2_ShowTxt(0xbe, i * 0x5a + 10 + 0x14, text, d2_CurrentWindowId);
		io_FormatTextBuffer(text, (int) "%s", shares[i].goal + 0x16b7);
		d2_ShowTxt(0xbe, i * 0x5a + 10 + 0x28, text, d2_CurrentWindowId);
		io_FormatTextBuffer(text, (int) "%T", shares[i].amount);
		d2_ShowTxt(0xbe, i * 0x5a + 10 + 0x3c, text, d2_CurrentWindowId);
	}
	d2_SetForm((int) dlg, 3);
	ids[3] = d2_GetWindowListItem(dlg, 3, io_AppendText((char*) (0x1ba8)));
	d2_SetOverlayAnimation(0, 0);
	d2_MouseInputTables.d2_DialogButtonAction = -1;
	result = 0;
	while (main_RunFrameLoop((int) d2_RunStudiumOfferDialog, hud_State.main_LoopFlags) != 0) {
		if ((*(int*) ((char*) &io_MouseTable.io_ActiveCursorX + 0x20)) != 0) {
			d2_DialogCloseRequested = 1;
		}
		if (d2_MouseInputTables.d2_DialogButtonAction != -1) {
			if (d2_CurrentElementId == ids[3]) {
				d2_DialogCloseRequested = 1;
			}
			else {
				for (i = 0; i < 3; i++) {
					if (d2_CurrentElementId == ids[i]) {
						m.b36 = 0x12;
						m.b4 = 0x5f;
						m.f8 = ((ENTITY_SLOT*) p)->entity_id.s32;
						m.fc = -1;
						m.f58 = ((ENTITY_RECORD*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[gm_LocalPlayerSlot]
									.entity_id;
						m.b64 = shares[i].kind;
						m.b65 = shares[i].goal;
						m.f60 = shares[i].amount;
						cm_SendCopyEntityData(&m);
						cm_RequestChangeBits(((ENTITY_SLOT*) p)->entity_id.s32, 0x1c8, 4, 0x10000, 0);
						result = 1;
						d2_DialogCloseRequested = 1;
						break;
					}
				}
			}
		}
	}
	d2_DestroyForm(dlg);
	return result;
}
#endif

#if defined(REBREW_GOLD)
typedef struct D2_STUDIUM_PLAYER {
	char name[0x2f4];
} D2_STUDIUM_PLAYER;

typedef struct D2_STUDIUM_SHARE {
	int amount;
	int kind;
	int goal;
} D2_STUDIUM_SHARE;

/* SIZE 0x2ec */
typedef struct {
	char pad0[0x4c];
	int shown;
	char pad50[0x1c0 - 0x50];
	int style;
	char pad1c4[0x2ec - 0x1c4];
} D2_STUDIUM_SLOT;

/* SIZE 0xf8 */
struct d2_studium_msg {
	int f0;
	char b4;
	char pad5[3];
	int f8;
	int fc;
	char pad10[0x26];
	char b36;
	char pad37[0x21];
	int f58;
	char pad5c[4];
	int f60;
	char b64;
	char b65;
	char pad66[0x92];
};

void gm_CalcStudiumOffers(ENTITY_RECORD*, D2_STUDIUM_SHARE*);

/* ADDRESS: GOLD 0x005cf640 */
/* ADDRESS: GOLDDE 0x005cf4f0 */
int d2_RunStudiumDialog(int unused, unsigned short* p)
{
	int dlg;
	int ids[4];
	D2_STUDIUM_SHARE shares[3];
	struct d2_studium_msg m;
	char text[0x100];
	int result;
	int i;

	gm_CalcStudiumOffers(
		((ENTITY_RECORD*) &((ENTITY_RECORD_VIEW*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[gm_LocalPlayerSlot]),
		shares
	);
	dlg = d2_LoadForm(0, 0, "special\\uni");
	d2_CenterDialogWindows(dlg);
	d2_SetForm(dlg, 1);
	io_AppendText((char*) (0x1a9d), (((unsigned char*) p)[9] != 0) + 0x1aa0, *p, 5);
	d2_SetForm(dlg, 2);
	for (i = 0; i < 3; i++) {
		ids[i] = d2_AddElementToWindow(0x14, i * 0x5a + 10, 0x4c6, d2_CurrentWindowId);
		((D2_STUDIUM_SLOT*) d2_GuiElementTable)[ids[i]].shown = 1;
		((D2_STUDIUM_SLOT*) d2_GuiElementTable)[ids[i]].style = 3;
		io_FormatTextBuffer(text, (int) "%s", ((D2_STUDIUM_PLAYER*) gm_TownBaseBlock.gm_TownTable)[i + 1].name);
		d2_ShowTxt(0xbe, i * 0x5a + 10, text, d2_CurrentWindowId);
		io_FormatTextBuffer(text, (int) "%s", shares[i].kind + 0x16b7);
		d2_ShowTxt(0xbe, i * 0x5a + 10 + 0x14, text, d2_CurrentWindowId);
		io_FormatTextBuffer(text, (int) "%s", shares[i].goal + 0x16b7);
		d2_ShowTxt(0xbe, i * 0x5a + 10 + 0x28, text, d2_CurrentWindowId);
		io_FormatTextBuffer(text, (int) "%T", shares[i].amount);
		d2_ShowTxt(0xbe, i * 0x5a + 10 + 0x3c, text, d2_CurrentWindowId);
	}
	d2_SetForm(dlg, 3);
	ids[3] = d2_GetWindowListItem(dlg, 3, io_AppendText((char*) (0x1ba8)));
	d2_SetOverlayAnimation(0, 0);
	d2_MouseInputTables.d2_DialogButtonAction = -1;
	result = 0;
	while (main_RunFrameLoop((int) d2_RunStudiumDialog, hud_State.main_LoopFlags) != 0) {
		if ((*(int*) ((char*) &io_MouseTable.io_ActiveCursorX + 0x20)) != 0) {
			d2_DialogCloseRequested = 1;
		}
		if (d2_MouseInputTables.d2_DialogButtonAction != -1) {
			if (d2_CurrentElementId == ids[3]) {
				d2_DialogCloseRequested = 1;
			}
			else {
				for (i = 0; i < 3; i++) {
					if (d2_CurrentElementId == ids[i]) {
						m.b36 = 0x12;
						m.b4 = 0x5f;
						m.f8 = *(int*) (p + 2);
						m.fc = -1;
						m.f58 =
							((ENTITY_RECORD_VIEW*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[gm_LocalPlayerSlot]
								.entity_id;
						m.b64 = shares[i].kind;
						m.b65 = shares[i].goal;
						m.f60 = shares[i].amount;
						cm_SendCopyEntityData(&m);
						cm_RequestChangeBits(*(int*) (p + 2), 0x1c8, 4, 0x10000, 0);
						result = 1;
						d2_DialogCloseRequested = 1;
						break;
					}
				}
			}
		}
	}
	d2_DestroyForm(dlg);
	return result;
}
#endif
