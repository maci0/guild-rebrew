/* clang-format off */
#include "Develop/Units/d2.v1/control_kinds.h"
/* clang-format on */
typedef struct Slot {
	int id;
	int used;
	int value;
	int pad0c;
	int x;
	int y;
	int w;
	int h;
	int type;
	char pad24[0x30 - 0x24];
	int top;
	int bottom;
	char pad38[0x40 - 0x38];
	char* link;
	int pad44;
	int hidden48;
	int hidden4c;
	char* owner;
	char pad54[0x88 - 0x54];
	int result;
	char pad8c[0x2f4 - 0x8c];
} Slot;
/* SIZE 0x2f4 */

#ifndef REBREW_GOLD
extern char* d2_Controls;
#endif
extern void** d2_ZOrderStack;
extern int d2_HitWindowResult;
/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d2.v1/d2_gui.h"
/* clang-format on */
/* ADDRESS: GOLDTL 0x0046b140 */
int d2_FindTopElementAt(int x, int y)
{
	int i;
	int hidden;
	Slot* s;
	int id;

	d2_HitWindowResult = -1;
	for (i = 0x3ff; i >= 0; i--) {
		hidden = 0;
		s = ((Slot**) d2_ZOrderStack)[i];
		if (s) {
			if (s->owner) {
				hidden = *(int*) (s->owner + 0x198);
			}
			if (x >= s->x && x <= s->x + s->w && y >= s->y && y <= s->y + s->h && !hidden && y >= s->top &&
				y <= s->bottom && !s->hidden4c && !s->hidden48) {
				id = s->id;
				d2_CurrentElementId = id;
				if (((D2_CONTROL_TL*) d2_Controls)[id].kind == d2_CONTROL_WINDOW) {
					d2_HitWindowResult = s->result;
					return d2_HitWindowResult;
				}
				if (s->link) {
					d2_HitWindowResult = *(int*) (s->link + 0x27c);
				}
				return s->value;
			}
		}
	}
	d2_CurrentElementId = -1;
	return -1;
}
