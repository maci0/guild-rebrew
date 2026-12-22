#if defined(REBREW_GOLD)
extern char d2_FormPageWindows[];
extern int d2_CurrentWindowId;
typedef struct {
	int x0;
	int x4;
	int x8;
	int xc;
	int x10;
} Pair;
extern Pair d2_WareInputLanes[4];
extern char d2_FileObjTable[];
extern char d2_Controls[];
#include "Develop/client_types.h"
extern Slot_778da0 d2_StockUiSlots[16];
extern void d2_SetForm(int, int);
extern int d2_AddElementToWindow(int, int, int, int);
extern void d2_SetElementImage(int, int);
#if !defined(REBREW_GOLD)
extern void d2_PositionControl(int, int, int);
#endif
extern void d2_UpdateProduktionSlotTile(int, int, int*, int, int, int);
extern int d2_GetControlValue(int);
extern void d2_SetDisplayCounter(int, int);

#if defined(REBREW_GOLD)
extern void d2_PositionControl(short, short, int);
#define D2_FORM_PAGE_STRIDE 0xab
#define D2_WIN_STRIDE 0x3c4
#define D2_WIN_WIDTH(r) (((short*) (r))[4])
#define D2_CTL_STRIDE 0x2ec
#define D2_CTL_HIDE_OFF 0x38
#define D2_MOVE_SLOT(r, p)                                                                                             \
	d2_PositionControl((short) ((p)[-4] + ((short*) (r))[2]), (short) (((short*) (r))[3] + (p)[-3]), *(p))
#else
#define D2_FORM_PAGE_STRIDE 0xaf
#define D2_WIN_STRIDE 0x3cc
#define D2_WIN_WIDTH(r) ((r)[3])
#define D2_CTL_STRIDE 0x2f4
#define D2_CTL_HIDE_OFF 0x48
#define D2_MOVE_SLOT(r, p) d2_PositionControl((r)[1] + (p)[-4], (r)[2] + (p)[-3], *(p))
#endif
/* ADDRESS: GOLD 0x0058f370 */
/* ADDRESS: GOLDDE 0x0058f290 */
void d2_DrawProduktionSlotGrid(int win, int form, int refreshCounters, int extra, short* modePtr)
{
	int* r;
	int width;
	int* p;
	int n;
	int i;
	int col;
	int value;

	r = (int*) (*(int*) ((form + win * D2_FORM_PAGE_STRIDE) * 4 + (int) &d2_FormPageWindows) * D2_WIN_STRIDE +
				((int) &d2_Controls + 0xa0));
	width = D2_WIN_WIDTH(r);
	d2_SetForm(win, form);

	p = (int*) ((int) &d2_WareInputLanes + 0x10);
	do {
		if (*p == -1) {
			*p = d2_AddElementToWindow(0, 0, 0x743, d2_CurrentWindowId);
		}
		p += 5;
	} while ((int) p < ((int) &d2_StockUiSlots));

	/* col carries the lane 0x778d4c address for the loop bound only */
	i = 0;
	p = (int*) ((int) &d2_WareInputLanes + 0x10);
	n = *(int*) &d2_FileObjTable;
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
			p[-3] = (*(short*) (n + 0x2624e) + 0x23) * i;
		}
		p += 5;
		i += 1;
		col += 0x14;
	} while (col < ((int) &d2_WareInputLanes + 0x5c));

	d2_SetForm(win, form);

	p = (int*) ((int) &d2_WareInputLanes + 0x10);
	do {
		if (p[-2] >= 2) {
			*(int*) (*(int*) &d2_Controls + p[0] * D2_CTL_STRIDE + D2_CTL_HIDE_OFF) = 0;
			D2_MOVE_SLOT(r, p);
		}
		else {
			*(int*) (*(int*) &d2_Controls + p[0] * D2_CTL_STRIDE + D2_CTL_HIDE_OFF) = 1;
		}
		p += 5;
	} while ((int) p < ((int) &d2_StockUiSlots));

	col = 0;
	i = 0;
	p = (int*) &d2_StockUiSlots;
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
		if (*modePtr == 0x1db) {
			d2_UpdateProduktionSlotTile(win, form, p, refreshCounters, 1, extra);
		}
		else if (*modePtr == 0x1dc) {
			d2_UpdateProduktionSlotTile(win, form, p, refreshCounters, 2, extra);
		}
		else {
			d2_UpdateProduktionSlotTile(win, form, p, refreshCounters, 3, extra);
		}
		p = (int*) ((char*) p + 0x38);
	} while ((int) p < ((int) &d2_StockUiSlots + 0x380));

	if (!refreshCounters) {
		return;
	}
	ResetDisplayCounters();

	p = (int*) ((int) &d2_StockUiSlots + 0x10);
	do {
		if (*p != -1) {
			value = d2_GetControlValue(*p);
			d2_SetDisplayCounter(p[-4] + 0xdf, value);
		}
		p += 0xe;
	} while ((int) p < ((int) &d2_StockUiSlots + 0x390));

	p = (int*) ((int) &d2_StockUiSlots + 0x950);
	do {
		if (*p != -1) {
			value = d2_GetControlValue(*p);
			d2_SetDisplayCounter(p[-4] + 0xdf, value);
		}
		p += 0xe;
	} while ((int) p < ((int) &d2_StockUiSlots + 0xb10));
}
#else
extern char d2_FormPageWindows[];
typedef struct {
	int x0;
	int x4;
	int x8;
	int xc;
	int x10;
} Pair;
extern Pair d2_WareInputLanes[4];
extern char d2_FileObjTable[];
extern char d2_Controls[];
/* clang-format off */
#include "Develop/client_types.h"
/* clang-format on */
extern Slot_778da0 d2_StockUiSlots[16];
extern void d2_SetForm(int, int);
extern int d2_AddElementToWindow(int, int, int, int);
extern void d2_SetElementImage(int, int);
#if !defined(REBREW_GOLD)
extern void d2_PositionControl(int, int, int);
#endif
extern void d2_UpdateProduktionSlotTile(int, int, int*, int, int, int);
extern int d2_GetControlValue(int);
extern void d2_SetDisplayCounter(int, int);

#if defined(REBREW_GOLD)
extern void d2_PositionControl(short, short, int);
#define D2_FORM_PAGE_STRIDE 0xab
#define D2_WIN_STRIDE 0x3c4
#define D2_WIN_WIDTH(r) (((short*) (r))[4])
#define D2_CTL_STRIDE 0x2ec
#define D2_CTL_HIDE_OFF 0x38
#define D2_MOVE_SLOT(r, p)                                                                                             \
	d2_PositionControl((short) ((p)[-4] + ((short*) (r))[2]), (short) (((short*) (r))[3] + (p)[-3]), *(p))
#else
#define D2_FORM_PAGE_STRIDE 0xaf
#define D2_WIN_STRIDE 0x3cc
#define D2_WIN_WIDTH(r) ((r)[3])
#define D2_CTL_STRIDE 0x2f4
#define D2_CTL_HIDE_OFF 0x48
#define D2_MOVE_SLOT(r, p) d2_PositionControl((r)[1] + (p)[-4], (r)[2] + (p)[-3], *(p))
#endif

/* ADDRESS: GOLDTL 0x00597940 */
/* ADDRESS: GOLDDETL 0x0057d400 */
void d2_DrawProduktionSlotGrid(int win, int form, int refreshCounters, int extra, short* modePtr)
{
	int* r;
	int width;
	int* p;
	int n;
	int i;
	int col;
	int value;

	r = (int*) (*(int*) ((form + win * D2_FORM_PAGE_STRIDE) * 4 + (int) &d2_FormPageWindows) * D2_WIN_STRIDE +
				((int) &d2_Controls + 0xa0));
	width = D2_WIN_WIDTH(r);
	d2_SetForm(win, form);

	p = (int*) ((int) &d2_WareInputLanes + 0x10);
	do {
		if (*p == -1) {
			*p = d2_AddElementToWindow(0, 0, 0x743, *(int*) ((int) &d2_FileObjTable + 0x14));
		}
		p += 5;
	} while ((int) p < ((int) &d2_StockUiSlots));

	/* col carries the lane 0x778d4c address for the loop bound only */
	i = 0;
	p = (int*) ((int) &d2_WareInputLanes + 0x10);
	n = *(int*) &d2_FileObjTable;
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
			p[-3] = (*(short*) (n + 0x2624e) + 0x23) * i;
		}
		p += 5;
		i += 1;
		col += 0x14;
	} while (col < ((int) &d2_WareInputLanes + 0x5c));

	d2_SetForm(win, form);

	p = (int*) ((int) &d2_WareInputLanes + 0x10);
	do {
		if (p[-2] >= 2) {
			*(int*) (*(int*) &d2_Controls + p[0] * D2_CTL_STRIDE + D2_CTL_HIDE_OFF) = 0;
			D2_MOVE_SLOT(r, p);
		}
		else {
			*(int*) (*(int*) &d2_Controls + p[0] * D2_CTL_STRIDE + D2_CTL_HIDE_OFF) = 1;
		}
		p += 5;
	} while ((int) p < ((int) &d2_StockUiSlots));

	col = 0;
	i = 0;
	p = (int*) &d2_StockUiSlots;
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
		if (*modePtr == 0x1db) {
			d2_UpdateProduktionSlotTile(win, form, p, refreshCounters, 1, extra);
		}
		else if (*modePtr == 0x1dc) {
			d2_UpdateProduktionSlotTile(win, form, p, refreshCounters, 2, extra);
		}
		else {
			d2_UpdateProduktionSlotTile(win, form, p, refreshCounters, 3, extra);
		}
		p = (int*) ((char*) p + 0x38);
	} while ((int) p < ((int) &d2_StockUiSlots + 0x380));

	if (!refreshCounters) {
		return;
	}
	ResetDisplayCounters();

	p = (int*) ((int) &d2_StockUiSlots + 0x10);
	do {
		if (*p != -1) {
			value = d2_GetControlValue(*p);
			d2_SetDisplayCounter(p[-4] + 0xdf, value);
		}
		p += 0xe;
	} while ((int) p < ((int) &d2_StockUiSlots + 0x390));

	p = (int*) ((int) &d2_StockUiSlots + 0x950);
	do {
		if (*p != -1) {
			value = d2_GetControlValue(*p);
			d2_SetDisplayCounter(p[-4] + 0xdf, value);
		}
		p += 0xe;
	} while ((int) p < ((int) &d2_StockUiSlots + 0xb10));
}
#endif
