#if defined(REBREW_GOLD)
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/game/object_prototype.h"
#include "Develop/Units/d2.v1/d2_gui.h"

typedef struct {
	char pad0[0x28];
	int x28;
	char pad2c[0x20];
	int x4c;
	char pad50[0x170];
	int x1c0;
	char pad1c4[0x124];
	char* x2e8;
} Ctl;
/* SIZE 0x2ec */

typedef struct {
	int id;
	unsigned char b4;
	unsigned char b5;
	char pad6[2];
} Entry;
/* SIZE 0x8 */

extern char* lpObjektePROT;

int d2_SetForm(int k, int i);
int io_AppendText(char* format_selector, ...);
int d2_AddElementToWindow(short x, short y, int image, int window);
void d2_SetElementEnabledVisibility(int idx, int flag);
int d2_AddWindowSlider(int x, int y, int barLength, int value, int maxValue, int resourceId, int flags, int win_id);
/* ADDRESS: GOLD 0x005c2b60 */
void d2_PopulateProdSettingBars(int dlg, int* rawList, int* bars, int* icons)
{
	int i;
	int h;
	Entry* list;

	list = (Entry*) rawList;

	d2_SetForm(dlg, 1);
	io_AppendText((char*) ((int) "$C"));
	io_AppendText((char*) (0x1949));
	d2_SetForm(dlg, 2);
	io_AppendText((char*) ((int) "$C"));

	for (i = 0; i < 7; i++) {
		if (list[i].id != 0) {
			h = d2_AddElementToWindow(0xf, i * 0x30, list[i].id + 0xdf, d2_CurrentWindowId);
			((Ctl*) d2_Controls)[h].x1c0 = 3;
			((Ctl*) d2_Controls)[h].x2e8 = (char*) &((OBJECT_PROTOTYPE*) lpObjektePROT)[list[i].id];
			d2_SetElementEnabledVisibility(h, 1);
			((Ctl*) d2_Controls)[h].x4c = 1;
			((Ctl*) d2_Controls)[h].x28 = list[i].b5 == 0;
			icons[i] = h;
			bars[i] = d2_AddWindowSlider(0x64, i * 0x30 + 0xc, 0xc8, 0, 0x64, 0x7b, 0x802, d2_CurrentWindowId);
			d2_SetElementValue(bars[i], 0, 0x64, list[i].b4);
			d2_SetElementEnabledVisibility(bars[i], list[i].b5 == 0);
		}
		else {
			bars[i] = -1;
			icons[i] = -1;
		}
	}
}
#else
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/game/object_prototype.h"

typedef struct {
	char pad0[0x38];
	int x38;
	char pad3c[0x20];
	int x5c;
	char pad60[0x170];
	int x1d0;
	char pad1d4[0x11c];
	char* x2f0;
} Ctl;
/* SIZE 0x2f4 */

typedef struct {
	int id;
	unsigned char b4;
	unsigned char b5;
	char pad6[2];
} Entry;
/* SIZE 0x8 */

typedef struct {
	char type;
	char pad1[64];
} Rec65;
/* SIZE 0x41 */

#ifndef REBREW_GOLD
extern char* d2_Controls;
#endif
extern char* lpObjektePROT;

void d2_SetForm(int, int);
int io_AppendText(char*, ...);
int d2_AddElementToWindow(int, int, int, int);
void d2_SetElementEnabled(int, int);
int d2_AddWindowValueGauge(int x, int y, int barLength, int value, int maxValue, int resourceId, int flags, int win);
#include "Develop/Units/d2.v1/d2_gui.h"

/* ADDRESS: GOLDDETL 0x005b07a0 */
void d2_PopulateProdSettingBars(int dlg, int* rawList, int* bars, int* icons)
{
	int i;
	int h;
	Entry* list;

	list = (Entry*) rawList;

	d2_SetForm(dlg, 1);
	io_AppendText((char*) ((int) "$C"));
	io_AppendText((char*) (0x1949));
	d2_SetForm(dlg, 2);
	io_AppendText((char*) ((int) "$C"));
	for (i = 0; i < 7; i++) {
		if (list[i].id != 0) {
			h = d2_AddElementToWindow(0xf, i * 0x30, list[i].id + 0xdf, d2_CurrentWindowId);
#if defined(REBREW_GOLD)
			d2_Controls[h].flags = 3;
			*(char**) ((char*) &d2_Controls[h] + 0x2e8) = (char*) &((OBJECT_PROTOTYPE*) lpObjektePROT)[list[i].id].kind;
#else
			((D2_CONTROL_TL*) d2_Controls)[h].flags_1d0 = 3;
			((D2_CONTROL_TL*) d2_Controls)[h].associated_object =
				(char*) &((OBJECT_PROTOTYPE*) lpObjektePROT)[list[i].id].kind;
#endif
			d2_SetElementEnabled(h, 1);
#if defined(REBREW_GOLD)
			d2_Controls[h].f4c = 1;
			d2_Controls[h].f28 = list[i].b5 == 0;
#else
			((D2_CONTROL_TL*) d2_Controls)[h].value_05c = 1;
			((D2_CONTROL_TL*) d2_Controls)[h].value_038 = list[i].b5 == 0;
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
