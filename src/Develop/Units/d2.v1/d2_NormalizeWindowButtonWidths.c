/* clang-format off */
#include "Develop/Units/d2.v1/control_kinds.h"
/* clang-format on */
typedef struct Win {
	char pad0[0x28];
	int* children;
	int count;
	char pad30[0x3cc - 0x30];
} Win;
/* SIZE 0x3cc */

typedef struct Slot {
	char pad0[0x18];
	int w;
	char pad1c[0x20 - 0x1c];
	int type;
	char pad24[0x6c - 0x24];
	int visible;
	char pad70[0x2f4 - 0x70];
} Slot;
/* SIZE 0x2f4 */

/* clang-format off */
#include "Develop/client_types.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */
extern Win_1015f40 d2_Windows[0x60];

void d2_SetElementWidth(int slot, int w);
/* clang-format off */
#include "Develop/Units/d2.v1/d2_gui.h"
/* clang-format on */
/* ADDRESS: GOLDTL 0x0046c4e0 */
/* ADDRESS: GOLDDETL 0x0045fb60 */
void d2_NormalizeWindowButtonWidths(int win)
{
	Win* w;
	int maxw;
	int i;

	w = &((Win*) d2_Windows)[win];
	maxw = 0;
	for (i = 0; i < w->count; i++) {
		if (((D2_CONTROL_TL*) d2_Controls)[w->children[i]].kind == d2_CONTROL_TEXT_BUTTON &&
			((D2_CONTROL_TL*) d2_Controls)[w->children[i]].width > maxw) {
			maxw = ((D2_CONTROL_TL*) d2_Controls)[w->children[i]].width;
		}
	}
	maxw += 8;
	if (maxw < 0x80) {
		maxw = 0x80;
	}
	for (i = 0; i < w->count; i++) {
		if (((D2_CONTROL_TL*) d2_Controls)[w->children[i]].kind == d2_CONTROL_TEXT_BUTTON) {
			((D2_CONTROL_TL*) d2_Controls)[w->children[i]].value_06c = 1;
			d2_SetElementWidth(w->children[i], maxw);
		}
	}
}
