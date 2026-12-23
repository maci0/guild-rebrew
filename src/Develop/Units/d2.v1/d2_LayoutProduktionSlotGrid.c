#include "Develop/DieGildeAddOn/game/game_data.h"
#ifdef REBREW_GOLD
extern char d2_Forms[];
#define LAYOUT_PAGE_WINDOWS (d2_Forms + 4)
#else
extern char d2_FormPageWindows[];
#define LAYOUT_PAGE_WINDOWS (&d2_FormPageWindows)
#endif
typedef struct {
	int x0;
	int x4;
	int x8;
	int xc;
	int x10;
} Pair;
extern Pair d2_WareInputLanes[4];
#include "Develop/client_types.h"
extern Slot_778da0 d2_StockUiSlots[16];
#include "Develop/Units/d2.v1/d2_gui.h"
#include "Develop/Units/d2.v1/d2_gui_control.h"
#include "Develop/Units/d2.v1/d2_gui_window.h"
#ifdef REBREW_GOLD
#include "Develop/Units/d2.v1/gold_window.h"
#define LAYOUT_WINDOWS ((int) d2_Windows)
#else
#define LAYOUT_WINDOWS ((int) &d2_Controls + 0xa0)
#endif
int d2_SetForm(int k, int i);
int d2_AddElementToWindow(D2_COORD x, D2_COORD y, int id, int win);
int d2_PositionControl(D2_COORD x, D2_COORD y, int slot);
void d2_UpdateProduktionSlotTile(
	int dialog,
	int form,
	int* row,
	int make_icon,
	int flags,
	unsigned int building_address
);
int d2_GetControlValue(int element);

/* ADDRESS: GOLDTL 0x00596b10 */
/* ADDRESS: GOLD 0x0058e520 */
/* ADDRESS: GOLDDE 0x0058e440 */
/* ADDRESS: GOLDDETL 0x0057c5d0 */
void d2_LayoutProduktionSlotGrid(int dialog, int form, int make_icon, unsigned int building_address)
{
	D2_GUI_WINDOW* r;
	int width;
	int* p;
	int n;
	int i;
	int col;
	int value;

	r = (D2_GUI_WINDOW*) (*(int*) ((form + dialog * (D2_FORM_SIZE / 4)) * 4 + (int) LAYOUT_PAGE_WINDOWS) *
							  D2_WINDOW_SIZE +
						  LAYOUT_WINDOWS);
	width = r->width;
	d2_SetForm(dialog, form);

	p = (int*) ((int) &d2_WareInputLanes + 0x10);
	do {
		if (*p == -1) {
			*p = d2_AddElementToWindow(0, 0, 0x743, *&d2_CurrentWindowId);
		}
		p += 5;
	} while ((int) p < ((int) &d2_WareInputLanes + 0x60));

	i = 0;
	p = (int*) ((int) &d2_WareInputLanes + 0x10);
	n = *(int*) &d2_FileObjTable;
	/* col carries the 0x778d4c lane address; it is the loop's induction base */
	col = (int) (p - 1);
	do {
		if (p[-2] != p[-1]) {
			d2_SetElementImage(p[0], p[-1] + 0x741);
			n = *(int*) &d2_FileObjTable;
		}
		value = p[-1];
		p[-2] = value;
		if (value >= 2) {
			p[-4] = (width - *(short*) (n + 0x261a4 + value * 0x54)) >> 1;
			p[-3] = (*(short*) (n + 0x2624e) + 0x1c) * i;
		}
		p += 5;
		i += 1;
		col += 0x14;
	} while (col < ((int) &d2_WareInputLanes + 0x5c));

	d2_SetForm(dialog, form);

	p = (int*) ((int) &d2_WareInputLanes + 0x10);
	do {
		if (p[-2] >= 2) {
			*(unsigned int*) (((char*) &((D2_GUI_CONTROL*) d2_Controls)[p[0]].value_048)) = 0;
			d2_PositionControl(r->x + p[-4], r->y + p[-3], *p);
		}
		else {
			*(unsigned int*) (((char*) &((D2_GUI_CONTROL*) d2_Controls)[p[0]].value_048)) = 1;
		}
		p += 5;
	} while ((int) p < ((int) &d2_WareInputLanes + 0x60));

	col = 0;
	i = 0;
	p = (int*) &d2_StockUiSlots;
	/* n carries the 0x778dac lane address, the second loop's induction base */
	n = (int) (p + 3);
	do {
		col += 1;
		if (col > *(int*) (i * 0x14 + ((int) &d2_WareInputLanes + 0x8))) {
			col = 1;
			do {
				i += 1;
			} while (*(int*) (i * 0x14 + ((int) &d2_WareInputLanes + 0x8)) < 1);
		}
		p[2] = *(int*) (i * 0x14 + (int) &d2_WareInputLanes) - 0x44 + col * 0x44;
		p[3] = *(int*) (i * 0x14 + ((int) &d2_WareInputLanes + 0x4));
		d2_UpdateProduktionSlotTile(dialog, form, p, make_icon, 3, building_address);
		p += 0xe;
		n += 0x38;
	} while (n < ((int) &d2_WareInputLanes + 0x3ec));

	if (!make_icon) {
		return;
	}
	ResetDisplayCounters();

	p = (int*) ((int) &d2_WareInputLanes + 0x70);
	do {
		if (*p != -1) {
			value = d2_GetControlValue(*p);
			d2_SetDisplayCounter(p[-4] + 0xdf, value);
		}
		p += 0xe;
	} while ((int) p < ((int) &d2_WareInputLanes + 0x3f0));

	p = (int*) ((int) &d2_WareInputLanes + 0x9b0);
	do {
		if (*p != -1) {
			value = d2_GetControlValue(*p);
			d2_SetDisplayCounter(p[-4] + 0xdf, value);
		}
		p += 0xe;
	} while ((int) p < ((int) &d2_WareInputLanes + 0xb70));
}
