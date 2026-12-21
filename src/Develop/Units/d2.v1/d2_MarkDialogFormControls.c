/* clang-format off */
#include "d2_capacity.h"
/* clang-format on */

/* SIZE 0x2f4 */
typedef struct {
	char pad0[0x20];
	int alive;
	char pad24[0x24];
	int marked;
	char pad4c[4];
	void* home;
	char pad54[0x2a0];
} Unit;

/* SIZE 0x2bc */
typedef struct {
	char pad0[0x190];
	int x190;
	char pad194[0xc];
	int x1a0;
	char pad1a4[0x118];
} Home;

/* clang-format off */
#include "Develop/Units/d2.v1/d2_gui.h"
/* clang-format on */
#ifdef REBREW_GOLD
typedef struct D2_CONTROL_TL {
	char pad00[0x20];
	int kind;
	char pad24[0x24];
	int value_048;
	char pad4c[0x04];
	void* value_050;
	char pad54[0x2f4 - 0x54];
} D2_CONTROL_TL;

/* Gold's form records are 0x2ac bytes (Gold_TL's 0x2bc); its controls are gold_gui.h's D2_CONTROL_GOLD */
typedef struct D2_FORM_GOLD {
	char pad0[0x190];
	int x190;
	char pad194[0x0c];
	int x1a0;
	char pad1a4[0x108];
} D2_FORM_GOLD;
#endif
extern int d2_MarkedDialogControlCount;
extern unsigned short d2_MarkedDialogControlIds[];
/* clang-format off */
#include "Develop/client_types.h"
/* clang-format on */
extern D2_FORM_RECORD d2_Forms[];

/* ADDRESS: GOLDDETL 0x0051c5e0 */
/* ADDRESS: GOLD 0x0052e630 */
/* ADDRESS: GOLDDE 0x0052e600 */
void d2_MarkDialogFormControls(int mark)
{
	int i;
	int k;
#if defined(REBREW_GOLD)
	D2_FORM_GOLD* h;

	if (mark != 0) {
		d2_MarkedDialogControlCount = 0;
		for (i = 0; i < 48; i++) {
			if (((D2_FORM_GOLD*) d2_Forms)[i].x190 != 0 && ((D2_FORM_GOLD*) d2_Forms)[i].x1a0 != 0) {
				h = &((D2_FORM_GOLD*) d2_Forms)[i];
				/* Gold's native compares against 0x300 here, like GOLDDETL (d2_capacity.h gives English 0x400) */
				for (k = 0; k < 0x300; k++) {
					if (((D2_CONTROL_GOLD*) d2_Controls)[k].kind != 0 &&
						((D2_CONTROL_GOLD*) d2_Controls)[k].value_040 == (int) h &&
						((D2_CONTROL_GOLD*) d2_Controls)[k].value_038 == 0) {
						d2_MarkedDialogControlIds[d2_MarkedDialogControlCount++] = (unsigned short) k;
						((D2_CONTROL_GOLD*) d2_Controls)[k].value_038 = 1;
					}
				}
			}
		}
	}
	else {
		for (i = 0; i < d2_MarkedDialogControlCount; i++) {
			((D2_CONTROL_GOLD*) d2_Controls)[d2_MarkedDialogControlIds[i]].value_038 = 0;
		}
	}
#else
	Home* h;

	if (mark != 0) {
		d2_MarkedDialogControlCount = 0;
		for (i = 0; i < 48; i++) {
			if (((Home*) d2_Forms)[i].x190 != 0 && ((Home*) d2_Forms)[i].x1a0 != 0) {
				h = &((Home*) d2_Forms)[i];
				for (k = 0; k < d2_ELEMENT_CAPACITY; k++) {
					if ((*&((D2_CONTROL_TL*) d2_Controls)[k].kind) != 0 &&
						(*(void**) &((D2_CONTROL_TL*) d2_Controls)[k].value_050) == h &&
						(*&((D2_CONTROL_TL*) d2_Controls)[k].value_048) == 0) {
						d2_MarkedDialogControlIds[d2_MarkedDialogControlCount++] = k;
						(*&((D2_CONTROL_TL*) d2_Controls)[k].value_048) = 1;
					}
				}
			}
		}
	}
	else {
		for (i = 0; i < d2_MarkedDialogControlCount; i++) {
			(*&((D2_CONTROL_TL*) d2_Controls)[d2_MarkedDialogControlIds[i]].value_048) = 0;
		}
	}
#endif
}
