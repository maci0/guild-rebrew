#if defined(REBREW_GOLD)
#include "Develop/Units/d2.v1/d2_gui.h"
#include "Develop/Units/d2.v1/d2_win.h"
#include "Develop/Units/d2.v1/gold_window.h"
#include "Develop/DieGildeAddOn/game/game_player.h"
#include "Develop/client_types.h"

typedef struct {
	int text;
	int icon;
	char* obj;
} Row;

typedef struct {
	int f0;
	int pad4[2];
	int fc;
	int pad10[3];
} D2_GELD_INFO_TAB;
/* SIZE 0x1c */

typedef struct {
	int bar;
	int btn;
	char* e;
} D2_GELD_INFO_LINE;
/* SIZE 0xc */

extern D2_GELD_INFO_TAB d2_GeldInfoSlots[16];
extern char* d2_CurrentWindow;
extern int d2_CurrentWindowId;
extern unsigned short gm_LocalPlayerSlot;
extern char* d2_FileObjTable;
extern GOLD_GUI_WINDOW d2_Windows[];
extern char str_dollar_C[];

extern int g_770cf8[];

int d2_LoadForm(short x, short y, char* name);
void d2_CenterDialogWindows(int k);
int d2_SetForm(int k, int i);
void d2_InitWindowBounds(int index);
int io_AppendText(char* format_selector, ...);
void d2_CloseWindow(int index);
void d2_DestroyElement(int slot);
int he_GetActiveKrediteByBorrower(int id, char* owner, char** out);
int d2_GetFormWindow(int form_id, int window_index);
int d2_CreateWindowScrollbar(int x, int y, int owner, int other, int arg5, int* id2, int* id1, int* id3);
int d2_AddElementToWindow(short x, short y, int image, int window);
int d2_CreateChildWindow(short x, short y, short width, short height, unsigned int flags, int parent);
void* gm_SearchTable67(int id);
void d2_PopulateInventoryGrid(int a, D2_GELD_INFO_TAB* b, int c, int d, int e);
/* ADDRESS: GOLD 0x005bc570 */
int d2_RunGeldInfoDialog(void)
{
	int cy;
	int id2;
	int n;
	int id1;
	int id3;
	char* list[9];
	D2_GELD_INFO_LINE lines[9];
	int h;
	int i;
	int k;
	char* r;

	id1 = -1;
	id2 = -1;
	id3 = -1;
	for (k = 0; k < 16; k++) {
		d2_GeldInfoSlots[k].f0 = -1;
		d2_GeldInfoSlots[k].fc = 0;
	}
	for (k = 0; k < 9; k++) {
		lines[k].bar = -1;
		lines[k].btn = -1;
		lines[k].e = 0;
	}
	h = d2_LoadForm(0, 0, "Panel\\geld_info_2");
	d2_CenterDialogWindows(h);
	d2_SetForm(h, 0);
	d2_InitWindowBounds(d2_CurrentWindowId);
	d2_SetForm(h, 2);
	io_AppendText((char*) (0x1f3e));
	d2_SetForm(h, 4);
	io_AppendText((char*) (0x1f3f));
	d2_SetForm(h, 5);
	io_AppendText((char*) (0x1f40));
	d2_SetForm(h, 1);
	d2_PopulateInventoryGrid(g_770cf8[gm_LocalPlayerSlot * 135], d2_GeldInfoSlots, h, 1, 0);
	for (k = 0; k < 9; k++) {
		if (lines[k].bar != -1) {
			d2_CloseWindow(lines[k].bar);
			d2_DestroyElement(lines[k].btn);
			lines[k].bar = -1;
			lines[k].btn = -1;
			lines[k].e = 0;
		}
	}
	he_GetActiveKrediteByBorrower(gm_LocalPlayerSlot, 0, list);
	n = he_GetActiveKrediteByBorrower(gm_LocalPlayerSlot, 0, list);
	d2_SetForm(h, 3);
	io_AppendText(str_dollar_C);
	if (n >= 9) {
		io_AppendText((char*) (0x18cb));
	}
	cy = *(short*) (d2_FileObjTable + 0x269d8);
	d2_SetForm(h, 0);
	d2_CreateWindowScrollbar(0x215, 0x16b, d2_CurrentWindowId, d2_GetFormWindow(h, 3), 0x6a, &id2, &id1, &id3);
	for (i = 0; i < n; i++) {
		d2_SetForm(h, 3);
		lines[i].btn =
			d2_AddElementToWindow((*(short*) (d2_CurrentWindow + 8) - cy) >> 1, i * 0x6a, 0x75a, d2_CurrentWindowId);
		lines[i].bar = d2_CreateChildWindow(
			(*(short*) (d2_CurrentWindow + 8) - cy) >> 1,
			i * 0x6a + 4,
			cy,
			0x62,
			0x10,
			d2_CurrentWindowId
		);
		lines[i].e = list[i];
		d2_Windows[lines[i].bar].font = 0x56;
		*(short*) &d2_Windows[lines[i].bar].unk_010[0] = 0x10;
		r = gm_SearchTable67(*(int*) (lines[i].e + 0xac));
		if (r != 0) {
			io_AppendText(
				(char*) (0x1f41),
				r,
				*(int*) (lines[i].e + 0xb4),
				*(int*) (lines[i].e + 0xc0),
				lines[i].e + 0xc4
			);
		}
	}
	return h;
}
#else
#include "Develop/Units/d2.v1/d2_gui.h"
#include "Develop/Units/m_alloc/m_alloc.h"
typedef struct {
	int f0;
	int pad4[2];
	int fc;
	int pad10[3];
} D2_GELD_INFO_TAB;
/* SIZE 0x1c */

typedef struct {
	int bar;
	int btn;
	char* e;
} D2_GELD_INFO_LINE;
/* SIZE 0xc */

typedef struct {
	char pad[0x178];
	int f178;
	char pad17c[0xa0];
} D2_GELD_INFO_ENTITY;
/* SIZE 0x21c */

extern D2_GELD_INFO_TAB d2_GeldInfoSlots[16];
#include "Develop/DieGildeAddOn/game/entity_record.h"
#include "Develop/DieGildeAddOn/game/game_player.h"
extern char str_Panel_geld_info_2[];
extern char* d2_CurrentWindow;
#include "Develop/Units/d2.v1/d2_win.h"
#include "Develop/client_types.h"
#ifdef REBREW_GOLD
typedef struct D2_WIN {
	char pad00[0x10];
	char pad14[0x270 - 0x10];
	char pad280[0x3c4 - 0x270];
} D2_WIN;
#endif
extern Win_1015f40 d2_Windows[0x60];

int d2_LoadForm(int, int, char*);
void d2_CenterDialogWindows(int);
void d2_SetForm(int, int);
void d2_InitWindowBounds(int);
int io_AppendText(char*, ...);
void d2_PopulateInventoryGrid(int, D2_GELD_INFO_TAB*, int, int, int);
void d2_CloseWindow(int);
int he_GetActiveKrediteByBorrower(int, int, char**);
int d2_GetFormWindow(int, int);
void d2_CreateWindowScrollbar(int x, int y, int owner, int other, int arg5, int* id2, int* id1, int* id3);
int d2_AddElementToWindow(int x, int y, int id, int win);
int d2_CreateChildWindow(int x, int y, int cx, int cy, int flags, int win);
char* gm_SearchTable67(int);

/* ADDRESS: GOLDDE 0x005bc420 */
/* ADDRESS: GOLDDETL 0x005aa260 */
int d2_RunGeldInfoDialog(void)
{
	int i;
	int id2;
	int n;
	int id1;
	int id3;
	char* list[9];
	D2_GELD_INFO_LINE lines[9];
	int h;
	int k;
	int cy;
	char* r;

	id1 = -1;
	id2 = -1;
	id3 = -1;
	for (k = 0; k < 16; k++) {
		d2_GeldInfoSlots[k].f0 = -1;
		d2_GeldInfoSlots[k].fc = 0;
	}
	for (k = 0; k < 9; k++) {
		lines[k].bar = -1;
		lines[k].btn = -1;
		lines[k].e = 0;
	}
	h = d2_LoadForm(0, 0, str_Panel_geld_info_2);
	d2_CenterDialogWindows(h);
	d2_SetForm(h, 0);
	d2_InitWindowBounds(d2_CurrentWindowId);
	d2_SetForm(h, 2);
	io_AppendText((char*) (0x1f3e));
	d2_SetForm(h, 4);
	io_AppendText((char*) (0x1f3f));
	d2_SetForm(h, 5);
	io_AppendText((char*) (0x1f40));
	d2_SetForm(h, 1);
	d2_PopulateInventoryGrid(
		(*(int*) &((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[gm_LocalPlayerSlot].object_list),
		d2_GeldInfoSlots,
		h,
		1,
		0
	);
	for (k = 0; k < 9; k++) {
		if (lines[k].bar != -1) {
			d2_CloseWindow(lines[k].bar);
			d2_DestroyElement(lines[k].btn);
			lines[k].bar = -1;
			lines[k].btn = -1;
			lines[k].e = 0;
		}
	}
	he_GetActiveKrediteByBorrower(gm_LocalPlayerSlot, 0, list);
	n = he_GetActiveKrediteByBorrower(gm_LocalPlayerSlot, 0, list);
	d2_SetForm(h, 3);
	io_AppendText((char*) ((int) str_dollar_C));
	if (n >= 9) {
		io_AppendText((char*) (0x18cb));
	}
	cy = *(short*) (d2_FileObjTable + 0x269d8);
	d2_SetForm(h, 0);
	d2_CreateWindowScrollbar(0x215, 0x16b, d2_CurrentWindowId, d2_GetFormWindow(h, 3), 0x6a, &id2, &id1, &id3);
	for (i = 0; i < n; i++) {
		d2_SetForm(h, 3);
		lines[i].btn =
			d2_AddElementToWindow((*(int*) (d2_CurrentWindow + 0xc) - cy) >> 1, i * 0x6a, 0x75a, d2_CurrentWindowId);
		lines[i].bar = d2_CreateChildWindow(
			(*(int*) (d2_CurrentWindow + 0xc) - cy) >> 1,
			i * 0x6a + 4,
			cy,
			0x62,
			0x10,
			d2_CurrentWindowId
		);
		lines[i].e = list[i];
		/* both fields through one symbol: c2 chains the two stores, which issues the bar store first */
		*(int*) &((D2_WIN*) d2_Windows)[lines[i].bar].pad280[12] = 0x56;
		*(int*) &((D2_WIN*) d2_Windows)[lines[i].bar].pad14[4] = 0x10;
		r = gm_SearchTable67(*(int*) (lines[i].e + 0xac));
		if (r != 0) {
			io_AppendText(
				(char*) (0x1f41),
				r,
				*(int*) (lines[i].e + 0xb4),
				*(int*) (lines[i].e + 0xc0),
				lines[i].e + 0xc4
			);
		}
	}
	return h;
}
#endif
