/* clang-format off */
#include "Develop/DieGildeAddOn/game/object_prototype.h"
/* clang-format on */

/* SIZE 0x2f4 */
struct gadget {
	char pad0[0x38];
	int focus;
	int hot;
	char pad40[0x1c];
	int visible;
	char pad60[0x170];
	int mode;
	char pad1d4[0x11c];
	char* image;
};

/* SIZE 0x41 */
struct icon {
	char pad[0x41];
};

/* SIZE 0x34 */
struct seldlg {
	int dlg;
	char pad4[0xc];
	int font;
	char pad14[0xc];
	int ids[4];
	int sel;
};

#ifndef REBREW_GOLD
extern char* d2_Controls;
#endif
extern int d2_GraveSlotIconIds[4];
extern int d2_GraveSlotObjektIds[4];
/* clang-format off */
extern char* lpObjektePROT;
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */

void d2_SetForm(int, int);
int io_AppendText(char*, ...);
#if defined(REBREW_GOLD)
int d2_AddElementToWindow(short, short, int, int);
#else
int d2_AddElementToWindow(int, int, int, int);
#endif
void d2_SetElementEnabled(int, int);
/* clang-format off */
#include "Develop/Units/d2.v1/d2_gui.h"
/* clang-format on */
#ifdef REBREW_GOLD
typedef struct D2_CONTROL_TL {
	char pad00[0x28];
	int value_038;
	int value_03c;
	char pad30[0x4c - 0x30];
	int value_05c;
	char pad50[0x1c0 - 0x50];
	int flags_1d0;
	char pad1c4[0x2e8 - 0x1c4];
	void* associated_object;
} D2_CONTROL_TL;
#endif
/* ADDRESS: GOLDDETL 0x00570cf0 */
void d2_InitGraveyardSelectionList(char* a, struct seldlg* d)
{
	char* s;
	int i;

	s = *(char**) (a + 0x65);
	d2_SetForm(d->dlg, 6);
	io_AppendText((char*) ((int) str_dollar_C));
	for (i = 0; i < 4; i++) {
		d->ids[i] = d2_AddElementToWindow(6 + i * 0x6c, 0, d2_GraveSlotIconIds[i], d->font);
		((D2_CONTROL_TL*) d2_Controls)[d->ids[i]].value_05c = 1;
		((D2_CONTROL_TL*) d2_Controls)[d->ids[i]].flags_1d0 = 3;
		((D2_CONTROL_TL*) d2_Controls)[d->ids[i]].associated_object =
			(char*) &((OBJECT_PROTOTYPE*) lpObjektePROT)[d2_GraveSlotObjektIds[i]];
	}
	d2_SetElementEnabled(d->ids[1], (unsigned char) s[0x19]);
	d2_SetElementEnabled(d->ids[2], (unsigned char) s[0x1a]);
	d2_SetElementEnabled(d->ids[3], (unsigned char) s[0x1b]);
	if (d->sel == 3 && s[0x1b] == 1) {
		((D2_CONTROL_TL*) d2_Controls)[d->ids[3]].value_03c = 1;
	}
	else if (d->sel == 2 && s[0x1a] == 1) {
		((D2_CONTROL_TL*) d2_Controls)[d->ids[2]].value_03c = 1;
	}
	else if (d->sel == 1 && s[0x19] == 1) {
		((D2_CONTROL_TL*) d2_Controls)[d->ids[1]].value_03c = 1;
	}
	else {
		((D2_CONTROL_TL*) d2_Controls)[d->ids[0]].value_03c = 1;
		d->sel = 0;
	}
	((D2_CONTROL_TL*) d2_Controls)[d->ids[d->sel]].value_038 = 1;
}
