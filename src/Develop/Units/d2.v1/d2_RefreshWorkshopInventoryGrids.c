#include "Develop/Units/d2.v1/d2_gui.h"
#include "Develop/Units/d2.v1/d2_gui_control.h"
#include "Develop/Units/d2.v1/d2_gui_window.h"
extern char d2_Windows[];
#if defined(REBREW_GOLD)
extern char d2_Forms[];
#define GRID_PAGE_WINDOWS ((int*) (d2_Forms + 4))
#else
extern int d2_FormPageWindows[1];
#define GRID_PAGE_WINDOWS d2_FormPageWindows
#endif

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
/* A raw address here lets MSVC fold k * 0x14 into a scaled lea; native keeps the relocated operand. */
#define ADDR_778D48 ((int) ((char*) d2_WareInputLanes + 0x08))
#define ADDR_778D4C ((int) ((char*) d2_WareInputLanes + 0x0c))
#define ADDR_778D50 ((int) ((char*) d2_WareInputLanes + 0x10))
#define ADDR_778D9C ((int) ((char*) d2_WareInputLanes + 0x5c))
#define ADDR_778DA0 ((int) d2_StockUiSlots)
#define ADDR_778DAC ((int) ((char*) d2_StockUiSlots + 0x0c))
#define ADDR_778DB0 ((int) ((char*) d2_StockUiSlots + 0x10))
#define ADDR_779120 ((int) ((char*) d2_WareInputLanes + 0x3e0))
#define ADDR_779124 ((int) ((char*) d2_WareInputLanes + 0x3e4))
#define ADDR_779128 ((int) d2_WareOutputLanes)
#define ADDR_77912C ((int) ((char*) d2_WareOutputLanes + 0x04))
#define ADDR_779130 ((int) ((char*) d2_WareOutputLanes + 0x08))
#define ADDR_779154 ((int) ((char*) d2_WareOutputLanes + 0x2c))
#define ADDR_779158 ((int) ((char*) d2_WareOutputLanes + 0x30))
#define ADDR_7796EC ((int) d2_TradeCartUiSlots + 0xc)
#define ADDR_7796F0 ((int) d2_TradeCartUiSlots + 0x10)
#define ADDR_7798AC ((int) d2_TradeCartUiSlots + 0x1cc)
#define ADDR_7798B0 ((int) d2_TradeCartUiSlots + 0x1d0)
/* ADDRESS: GOLDTL 0x005963f0 */
/* ADDRESS: GOLD 0x0058dde0 */
/* ADDRESS: GOLDDE 0x0058dd00 */
/* ADDRESS: GOLDDETL 0x0057beb0 */
void d2_RefreshWorkshopInventoryGrids(int dialog, int form, int make_icon, unsigned int building_address)
{
	D2_GUI_WINDOW* r;
	int width;
	int* p;
	int n;
	int i;
	int col;
	Pair* lane;
	int value;
	char* tbl;

	r = (D2_GUI_WINDOW*) (GRID_PAGE_WINDOWS[form + dialog * (D2_FORM_SIZE / 4)] * D2_WINDOW_SIZE + (int) d2_Windows);
	width = r->width;
	d2_SetForm(dialog, form);

	p = (int*) ADDR_778D50;
	do {
		if (*p == -1) {
			*p = d2_AddElementToWindow(0, 0, 0x743, d2_CurrentWindowId);
		}
		p += 5;
	} while ((int) p < ADDR_778DA0);

	d2_SetForm(dialog, form);

	p = (int*) ADDR_779130;
	do {
		if (*p == -1) {
			*p = d2_AddElementToWindow(0, 0, 0x743, d2_CurrentWindowId);
		}
		p += 5;
	} while ((int) p < ADDR_779158);

	tbl = d2_FileObjTable;
	i = 0;
	p = (int*) ADDR_778D4C;
	do {
		if (p[-1] != *p) {
			d2_SetElementImage(p[1], *p + 0x741);
			tbl = d2_FileObjTable;
		}
		p[-1] = *p;
		if (*p >= 2) {
			p[-3] = (width - *(short*) (tbl + 0x261a4 + *p * 0x54)) >> 1;
			p[-2] = (*(short*) (tbl + 0x2624e) + 0x16) * i;
		}
		p += 5;
		i++;
	} while ((int) p < ADDR_778D9C);

	tbl = d2_FileObjTable;
	i = 0;
	p = (int*) ADDR_77912C;
	do {
		if (p[-1] != *p) {
			d2_SetElementImage(p[1], *p + 0x741);
			tbl = d2_FileObjTable;
		}
		p[-1] = *p;
		if (*p >= 2) {
			p[-3] = (width - *(short*) (tbl + 0x261a4 + *p * 0x54)) >> 1;
			p[-2] = (*(short*) (tbl + 0x2624e) + 0x16) * i + 0xb6;
		}
		p += 5;
		i++;
	} while ((int) p < ADDR_779154);

	d2_SetForm(dialog, form);

	p = (int*) ADDR_778D50;
	do {
		if (p[-2] >= 2) {
			((D2_GUI_CONTROL*) d2_Controls)[p[0]].value_048 = 0;
			d2_PositionControl(r->x + p[-4], r->y + p[-3], *p);
		}
		else {
			((D2_GUI_CONTROL*) d2_Controls)[p[0]].value_048 = 1;
		}
		p += 5;
	} while ((int) p < ADDR_778DA0);

	col = 0;
	i = 0;
	p = (int*) d2_StockUiSlots;
	/* n carries the slot's +0xc address, the loop's induction base */
	n = (int) (p + 3);
	do {
		col += 1;
		if (col > *(int*) (i * 0x14 + ADDR_778D48)) {
			col = 1;
			do {
				i += 1;
			} while (*(int*) (i * 0x14 + ADDR_778D48) < 1);
		}
		p[2] = *(int*) (i * 0x14 + ADDR_778D40) - 0x44 + col * 0x44;
		p[3] = *(int*) (i * 0x14 + ADDR_778D44);
		d2_UpdateProduktionSlotTile(dialog, form, p, make_icon, 2, building_address);
		p += 0xe;
		n += 0x38;
	} while (n < ADDR_77912C);

	d2_SetForm(dialog, form);

	lane = (Pair*) ADDR_779120;
	for (i = 0; i < 2; i++) {
		if (lane[i].x8 != lane[i].xc) {
			d2_SetElementImage(lane[i].x10, lane[i].xc + 0x741);
		}
		lane[i].x8 = lane[i].xc;
		if (lane[i].xc >= 2) {
			((D2_GUI_CONTROL*) d2_Controls)[lane[i].x10].value_048 = 0;
			d2_PositionControl(lane[i].x0 + r->x, lane[i].x4 + r->y, lane[i].x10);
		}
		else {
			((D2_GUI_CONTROL*) d2_Controls)[lane[i].x10].value_048 = 1;
		}
	}

	col = 0;
	i = 0;
	p = (int*) d2_TradeCartUiSlots;
	n = (int) (p + 3);
	do {
		col += 1;
		if (col > *(int*) (i * 0x14 + ADDR_779128)) {
			col = 1;
			do {
				i += 1;
			} while (*(int*) (i * 0x14 + ADDR_779128) < 1);
		}
		p[2] = *(int*) (i * 0x14 + ADDR_779120) - 0x44 + col * 0x44;
		p[3] = *(int*) (i * 0x14 + ADDR_779124);
		d2_UpdateProduktionSlotTile(dialog, form, p, make_icon, 2, building_address);
		p += 0xe;
		n += 0x38;
	} while (n < ADDR_7798AC);

	if (!make_icon) {
		return;
	}
	ResetDisplayCounters();

	p = (int*) ADDR_778DB0;
	do {
		if (*p != -1) {
			value = d2_GetControlValue(*p);
			d2_SetDisplayCounter(p[-4] + 0xdf, value);
		}
		p += 0xe;
	} while ((int) p < ADDR_779130);

	p = (int*) ADDR_7796F0;
	do {
		if (*p != -1) {
			value = d2_GetControlValue(*p);
			d2_SetDisplayCounter(p[-4] + 0xdf, value);
		}
		p += 0xe;
	} while ((int) p < ADDR_7798B0);
}
