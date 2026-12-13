#include "Develop/Units/d2.v1/d2_gui.h"
extern char d2_Windows[];
extern int d2_FormPageWindows[1];

int d2_SetForm(int win, int layer);
int d2_AddElementToWindow(int x, int y, int id, int win);
int d2_PositionControl(int x, int y, int slot);
int d2_GetControlValue(int element);
void d2_UpdateProduktionSlotTile(int a0, int a1, int* rect, int w, int n,
                          unsigned int a5);

#if defined(REBREW_GOLDDE) /* German twins GOLDDE 0x57beb0: paired operands, all English - 0x57c80 (D18) */
extern int d2_WareInputLanes[];
#define ADDR_778D40 0x7210c0
#define ADDR_778D44 0x7210c4
/* d2_WareInputLanes + 8: raw 0x7210c8 lets MSVC fold k*0x14 into a scaled lea; native keeps [eax*4 + 0x7210c8]. */
#define ADDR_778D48 ((int) d2_WareInputLanes + 8)
#define ADDR_778D4C 0x7210cc
#define ADDR_778D50 0x7210d0
#define ADDR_778D9C 0x72111c
#define ADDR_778DA0 0x721120
#define ADDR_778DAC 0x72112c
#define ADDR_778DB0 0x721130
#define ADDR_779120 0x7214a0
#define ADDR_779124 0x7214a4
#define ADDR_779128 0x7214a8
#define ADDR_77912C 0x7214ac
#define ADDR_779130 0x7214b0
#define ADDR_779154 0x7214d4
#define ADDR_779158 0x7214d8
#define ADDR_7796EC 0x721a6c
#define ADDR_7796F0 0x721a70
#define ADDR_7798AC 0x721c2c
#define ADDR_7798B0 0x721c30
#else
#define ADDR_778D40 0x778d40
#define ADDR_778D44 0x778d44
#define ADDR_778D48 0x778d48
#define ADDR_778D4C 0x778d4c
#define ADDR_778D50 0x778d50
#define ADDR_778D9C 0x778d9c
#define ADDR_778DA0 0x778da0
#define ADDR_778DAC 0x778dac
#define ADDR_778DB0 0x778db0
#define ADDR_779120 0x779120
#define ADDR_779124 0x779124
#define ADDR_779128 0x779128
#define ADDR_77912C 0x77912c
#define ADDR_779130 0x779130
#define ADDR_779154 0x779154
#define ADDR_779158 0x779158
#define ADDR_7796EC 0x7796ec
#define ADDR_7796F0 0x7796f0
#define ADDR_7798AC 0x7798ac
#define ADDR_7798B0 0x7798b0
#endif
/* ADDRESS: GOLDTL 0x005963f0 */
/* ADDRESS: GOLDDE 0x0057beb0 */
void d2_RefreshWorkshopInventoryGrids(int dialog, int form, int a2, unsigned int a3)
{
	int idx;
	int v1;
	int i;
	int n;
	int k;
	int* p;
	int* v;
	char* tbl;

	idx = d2_FormPageWindows[form + dialog * 0xaf];
	p = (int*) d2_Windows + idx * 0xf3;
	v1 = p[3];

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
			v[-3] = (v1 - *(short*) (tbl + 0x261a4 + *v * 0x54)) >> 1;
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
			v[-3] = (v1 - *(short*) (tbl + 0x261a4 + *v * 0x54)) >> 1;
			v[-2] = (*(short*) (tbl + 0x2624e) + 0x16) * i + 0xb6;
		}
		v += 5;
		i++;
	} while ((int) v < ADDR_779154);

	d2_SetForm(dialog, form);

	for (v = (int*) ADDR_778D50; (int) v < ADDR_778DA0; v += 5) {
		if (v[-2] >= 2) {
			((D2_CONTROL_TL*) (d2_Controls))[*v].value_048 = 0;
			d2_PositionControl(v[-4] + p[1], v[-3] + p[2], *v);
		}
		else {
			((D2_CONTROL_TL*) (d2_Controls))[*v].value_048 = 1;
		}
	}

	idx = a2;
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
		d2_UpdateProduktionSlotTile(dialog, form, v - 3, idx, 2, a3);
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
			((D2_CONTROL_TL*) (d2_Controls))[v[0]].value_048 = 0;
			d2_PositionControl(v[-4] + p[1], v[-3] + p[2], v[0]);
		}
		else {
			((D2_CONTROL_TL*) (d2_Controls))[v[0]].value_048 = 1;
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
		d2_UpdateProduktionSlotTile(dialog, form, v - 3, idx, 2, a3);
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
