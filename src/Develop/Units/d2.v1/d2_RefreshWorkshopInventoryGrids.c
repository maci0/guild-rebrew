#include "Develop/Units/d2.v1/d2_gui.h"
#include "Develop/Units/d2.v1/d2_gui_control.h"
#include "Develop/Units/d2.v1/d2_gui_window.h"
#ifdef REBREW_GOLD
extern char d2_Forms[];
#define GRID_PAGE_WINDOWS ((int*) (d2_Forms + 4))
#else
#define GRID_PAGE_WINDOWS d2_FormPageWindows
#endif
extern char d2_Windows[];
extern int d2_FormPageWindows[1];

int d2_SetForm(int win, int layer);
int d2_AddElementToWindow(D2_COORD x, D2_COORD y, int id, int win);
int d2_PositionControl(D2_COORD x, D2_COORD y, int slot);
int d2_GetControlValue(int element);
void d2_UpdateProduktionSlotTile(
	int dialog,
	int form,
	int* row,
	int make_icon,
	int flags,
	unsigned int building_address
);

#include "Develop/client_types.h"
extern char gm_EntitySlotTable[];
extern Slot_778da0 d2_TradeCartUiSlots[8];
typedef struct {
	int x0;
	int x4;
	int x8;
	int xc;
	int x10;
} Pair;
extern Pair d2_WareInputLanes[4];
extern Slot_778da0 d2_StockUiSlots[16];
extern Pair d2_WareOutputLanes[2];
#define ADDR_778D40 ((int) d2_WareInputLanes)
#define ADDR_778D44 ((int) ((char*) d2_WareInputLanes + 0x04))
/* d2_WareInputLanes + 8: raw 0x7210c8 lets MSVC fold k*0x14 into a scaled lea; native keeps [eax*4 + 0x7210c8]. */
#define ADDR_778D48 ((int) ((char*) d2_WareInputLanes + 0x08))
#define ADDR_778D4C ((int) ((char*) d2_WareInputLanes + 0x0c))
#define ADDR_778D50 ((int) ((char*) d2_WareInputLanes + 0x10))
#define ADDR_778D9C ((int) ((char*) d2_WareInputLanes + 0x5c))
#define ADDR_778DA0 ((int) d2_StockUiSlots)
#define ADDR_778DAC ((int) ((char*) d2_StockUiSlots + 0x0c))
#define ADDR_778DB0 ((int) ((char*) d2_StockUiSlots + 0x10))
#define ADDR_779120 ((int) ((char*) d2_WareOutputLanes - 0x08))
#define ADDR_779124 ((int) ((char*) d2_WareOutputLanes - 0x04))
#define ADDR_779128 ((int) d2_WareOutputLanes)
#define ADDR_77912C ((int) ((char*) d2_WareOutputLanes + 0x04))
#define ADDR_779130 ((int) ((char*) d2_WareOutputLanes + 0x08))
#define ADDR_779154 ((int) ((char*) d2_WareOutputLanes + 0x2c))
#define ADDR_779158 ((int) ((char*) d2_WareOutputLanes + 0x30))
#if defined(REBREW_GOLDDETL) /* German twins GOLDDETL 0x57beb0: paired operands, all English - 0x57c80 (D18) */
#define ADDR_7796EC ((int) d2_TradeCartUiSlots + 0xc)
#define ADDR_7796F0 ((int) d2_TradeCartUiSlots + 0x10)
#define ADDR_7798AC 0x721c2c
#define ADDR_7798B0 0x721c30
#else
#define ADDR_7796EC ((int) d2_TradeCartUiSlots + 0xc)
#define ADDR_7796F0 ((int) d2_TradeCartUiSlots + 0x10)
#define ADDR_7798AC ((int) gm_EntitySlotTable + 0x8d2c)
#define ADDR_7798B0 ((int) gm_EntitySlotTable + 0x8d30)
#endif
/* ADDRESS: GOLDTL 0x005963f0 */
/* ADDRESS: GOLD 0x0058dde0 */
/* ADDRESS: GOLDDE 0x0058dd00 */
/* ADDRESS: GOLDDETL 0x0057beb0 */
void d2_RefreshWorkshopInventoryGrids(int dialog, int form, int make_icon, unsigned int building_address)
{
	int idx;
	int window_width;
	int i;
	int n;
	int k;
	D2_GUI_WINDOW* p;
	int* v;
	char* tbl;

	idx = GRID_PAGE_WINDOWS[form + dialog * (D2_FORM_SIZE / 4)];
	p = (D2_GUI_WINDOW*) ((int*) d2_Windows + idx * (D2_WINDOW_SIZE / 4));
	window_width = p->width;

	d2_SetForm(dialog, form);

	for (v = (int*) ADDR_778D50; (int) v < ADDR_778DA0; v += 5) {
		if (*v == -1) {
			*v = d2_AddElementToWindow(0, 0, 0x743, d2_CurrentWindowId);
		}
	}

	d2_SetForm(dialog, form);

	for (v = (int*) ADDR_779130; (int) v < ADDR_779158; v += 5) {
		if (*v == -1) {
			*v = d2_AddElementToWindow(0, 0, 0x743, d2_CurrentWindowId);
		}
	}

	tbl = d2_FileObjTable;
	i = 0;
	v = (int*) ADDR_778D4C;
	do {
		if (v[-1] != *v) {
			d2_SetElementImage(v[1], *v + 0x741);
			tbl = d2_FileObjTable;
		}
		v[-1] = *v;
		if (*v >= 2) {
			v[-3] = (window_width - *(short*) (tbl + 0x261a4 + *v * 0x54)) >> 1;
			v[-2] = (*(short*) (tbl + 0x2624e) + 0x16) * i;
		}
		v += 5;
		i++;
	} while ((int) v < ADDR_778D9C);

	tbl = d2_FileObjTable;
	i = 0;
	v = (int*) ADDR_77912C;
	do {
		if (v[-1] != *v) {
			d2_SetElementImage(v[1], *v + 0x741);
			tbl = d2_FileObjTable;
		}
		v[-1] = *v;
		if (*v >= 2) {
			v[-3] = (window_width - *(short*) (tbl + 0x261a4 + *v * 0x54)) >> 1;
			v[-2] = (*(short*) (tbl + 0x2624e) + 0x16) * i + 0xb6;
		}
		v += 5;
		i++;
	} while ((int) v < ADDR_779154);

	d2_SetForm(dialog, form);

	for (v = (int*) ADDR_778D50; (int) v < ADDR_778DA0; v += 5) {
		if (v[-2] >= 2) {
			((D2_GUI_CONTROL*) (d2_Controls))[*v].value_048 = 0;
			d2_PositionControl(v[-4] + p->x, v[-3] + p->y, *v);
		}
		else {
			((D2_GUI_CONTROL*) (d2_Controls))[*v].value_048 = 1;
		}
	}

	idx = make_icon;
	n = 0;
	k = 0;
	v = (int*) ADDR_778DAC;
	do {
		n++;
		if (n > *(int*) ((char*) ADDR_778D48 + k * 0x14)) {
			n = 1;
			do {
				k++;
			} while (*(int*) ((char*) ADDR_778D48 + k * 0x14) < 1);
		}
		*v = *(int*) ((char*) ADDR_778D44 + k * 0x14);
		v[-1] = *(int*) ((char*) ADDR_778D40 + k * 0x14) + n * 0x44 - 0x44;
		d2_UpdateProduktionSlotTile(dialog, form, v - 3, idx, 2, building_address);
		v += 0xe;
	} while ((int) v < ADDR_77912C);

	d2_SetForm(dialog, form);

	v = (int*) ADDR_779130;
	do {
		if (v[-2] != v[-1]) {
			d2_SetElementImage(v[0], v[-1] + 0x741);
		}
		v[-2] = v[-1];
		if (v[-1] >= 2) {
			((D2_GUI_CONTROL*) (d2_Controls))[v[0]].value_048 = 0;
			d2_PositionControl(v[-4] + p->x, v[-3] + p->y, v[0]);
		}
		else {
			((D2_GUI_CONTROL*) (d2_Controls))[v[0]].value_048 = 1;
		}
		v += 5;
	} while ((int) v < ADDR_779158);

	n = 0;
	k = 0;
	v = (int*) ADDR_7796EC;
	do {
		n++;
		if (n > *(int*) ((char*) ADDR_779128 + k * 0x14)) {
			n = 1;
			do {
				k++;
			} while (*(int*) ((char*) ADDR_779128 + k * 0x14) < 1);
		}
		v[-1] = *(int*) ((char*) ADDR_779120 + k * 0x14) + n * 0x44 - 0x44;
		*v = *(int*) ((char*) ADDR_779124 + k * 0x14);
		d2_UpdateProduktionSlotTile(dialog, form, v - 3, idx, 2, building_address);
		v += 0xe;
	} while ((int) v < ADDR_7798AC);

	if (idx) {
		ResetDisplayCounters();
		v = (int*) ADDR_778DB0;
		do {
			if (*v != -1) {
				d2_SetDisplayCounter(v[-4] + 0xdf, d2_GetControlValue(*v));
			}
			v += 0xe;
		} while ((int) v < ADDR_779130);
		v = (int*) ADDR_7796F0;
		do {
			if (*v != -1) {
				d2_SetDisplayCounter(v[-4] + 0xdf, d2_GetControlValue(*v));
			}
			v += 0xe;
		} while ((int) v < ADDR_7798B0);
	}
}
