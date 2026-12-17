/* y = s->y assigned after x in each arm schedules the load between the two */
/* divisions. */

typedef struct D2_CENTER_PARENT_RECT {
	int pad0;
	int left;
	int pad8;
	int width;
} D2_CENTER_PARENT_RECT;

typedef struct D2_CENTER_ELEMENT_SLOT {
	char pad0[0x14];
	int y;
	int width;
	char pad1c[0x40 - 0x1c];
	D2_CENTER_PARENT_RECT* link;
	char pad44[0x6c - 0x44];
	int used;
	char pad70[0x2f4 - 0x70];
} D2_CENTER_ELEMENT_SLOT;
/* SIZE 0x2f4 */

#ifndef REBREW_GOLD
extern char* d2_Controls;
#endif
#ifndef REBREW_GOLD
/* clang-format off */
#include "Develop/Units/d2.v1/d2_screen_dimensions.h"
/* clang-format on */
#endif

void d2_PositionControl(int x, int y, int slot);
/* clang-format off */
#include "Develop/Units/d2.v1/d2_gui.h"
/* clang-format on */
#if defined(REBREW_GOLD)
/* clang-format off */
#include "Develop/Units/d2.v1/d2_screen_dimensions.h"
/* clang-format on */
void d2_MoveElement(int x, int y, int slot);
#endif
/* ADDRESS: GOLDDETL 0x0045ca10 */
/* ADDRESS: GOLD 0x0046c1c0 */
void d2_CenterElement(int slot)
{
#if defined(REBREW_GOLD)
	char* s;
	char* r;
	int x, y;

	s = (char*) &d2_Controls[slot];
	if (*(int*) (s + 0x5c) != 0) {
		r = *(char**) (s + 0x30);
		if (r != 0) {
			x = *(short*) (r + 8) / 2 - *(short*) (s + 0x14) / 2 + *(short*) (r + 4);
			y = *(short*) (s + 0x12);
		}
		else {
			x = d2_ViewportWidth / 2 - *(short*) (s + 0x14) / 2;
			y = *(short*) (s + 0x12);
		}
		d2_MoveElement(x, y, slot);
	}
#else
	D2_CENTER_ELEMENT_SLOT* s;
	D2_CENTER_PARENT_RECT* r;
	int x;
	int y;

	s = (D2_CENTER_ELEMENT_SLOT*) &((D2_CONTROL_TL*) d2_Controls)[slot];
	if (((D2_CONTROL_TL*) s)->value_06c != 0) {
		r = ((D2_CONTROL_TL*) s)->parent;
		if (r != 0) {
			x = r->width / 2 - ((D2_CONTROL_TL*) s)->width / 2 + r->left;
			y = ((D2_CONTROL_TL*) s)->y;
		}
		else {
			x = d2_ViewportWidth / 2 - ((D2_CONTROL_TL*) s)->width / 2;
			y = ((D2_CONTROL_TL*) s)->y;
		}
		d2_PositionControl(x, y, slot);
	}
#endif
}
