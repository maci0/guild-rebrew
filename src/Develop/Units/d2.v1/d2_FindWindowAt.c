/* clang-format off */
#include "Develop/Units/d2.v1/d2_gui.h"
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

extern int d2_MaxAllocatedElementId;
/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */

/* ADDRESS: GOLDTL 0x0046b210 */
int d2_FindWindowAt(int x, int y)
{
	int i;
	Slot* s;

	for (i = d2_MaxAllocatedElementId; i >= 0; i--) {
		s = &((Slot*) d2_Controls)[i];
		if (x >= s->x && x <= s->x + s->w && y >= s->y && y <= s->y + s->h && s->type == 0x40) {
			if (s->used == 0) {
				break;
			}
			if (y >= s->top && y <= s->bottom && s->hidden4c == 0) {
				d2_CurrentElementId = i;
				return s->value;
			}
		}
	}
	d2_CurrentElementId = -1;
	return -1;
}
