/* clang-format off */
#include "d2_capacity.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include <string.h>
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

extern void** d2_ZOrderStack;
extern char s_67d59c[];

/* clang-format off */
#include "Develop/Units/Error/error_message.h"
#include "Develop/Units/d2.v1/d2_gui.h"
/* clang-format on */

/* GOLDDETL native has no bound test before either memmove (0x462bf7). */
#if defined(REBREW_GOLDDETL)
#define MOVE_BOUND_CHECK 1
#else
#define MOVE_BOUND_CHECK (i < d2_ELEMENT_CAPACITY - 1)
#endif
/* ADDRESS: GOLDTL 0x0046f650 */
/* ADDRESS: GOLDDETL 0x00462bb0 */
void d2_InsertControlAfterWindow(int slot, char* parent)
{
	int i;
	Slot* p;

	for (i = 0; i < d2_ELEMENT_CAPACITY - 1; i++) {
		if (((Slot**) d2_ZOrderStack)[i] == (Slot*) &((D2_CONTROL_TL*) d2_Controls)[slot]) {
			if (i == d2_ELEMENT_CAPACITY - 1) {
				((Slot**) d2_ZOrderStack)[d2_ELEMENT_CAPACITY - 1] = 0;
			}
			else if (MOVE_BOUND_CHECK) {
				memmove(
					&((Slot**) d2_ZOrderStack)[i],
					&((Slot**) d2_ZOrderStack)[i + 1],
					(d2_ELEMENT_CAPACITY - 2) * 4 - i * 4
				);
			}
			break;
		}
	}
	for (i = d2_ELEMENT_CAPACITY - 1; i >= 0; i--) {
		p = ((Slot**) d2_ZOrderStack)[i];
		if (p && ((p->link == parent && p->type != 0x40) || p->id == *(int*) (parent + 0x27c))) {
			break;
		}
	}
	if (i >= 0) {
		if (MOVE_BOUND_CHECK) {
			memmove(
				&((Slot**) d2_ZOrderStack)[i + 2],
				&((Slot**) d2_ZOrderStack)[i + 1],
				(d2_ELEMENT_CAPACITY - 2) * 4 - i * 4
			);
		}
		((Slot**) d2_ZOrderStack)[i + 1] = (Slot*) &((D2_CONTROL_TL*) d2_Controls)[slot];
	}
	else {
		ReportClientMessage(s_67d59c);
	}
}
