/* clang-format off */
#include "d2_capacity.h"
#include <string.h>

#include "Develop/Units/d2.v1/d2_gui.h"
/* clang-format on */

typedef struct D2_STACK_ELEMENT_SLOT {
	char pad0[0x2f4];
} D2_STACK_ELEMENT_SLOT;

#ifndef REBREW_GOLD
extern void** d2_ZOrderStack;
#endif

#if defined(REBREW_GOLD)

extern GuiEnt** d2_ZOrderStack; /* 0x006ed964 */

/* ADDRESS: GOLD 0x00472f40 */
/* ADDRESS: GOLDDE 0x00472f50 */
void d2_ReorderControlStack(int slot)
{
	GuiEnt* s;
	int i;
	int free;

	free = -1;
	i = 0x2ff;
	s = &d2_Controls[slot];
	do {
		if (d2_ZOrderStack[i] == s) {
			if (free != -1) {
				d2_ZOrderStack[free] = d2_ZOrderStack[i];
				memmove(&d2_ZOrderStack[i], &d2_ZOrderStack[i + 1], 0xbf8 - i * 4);
			}
			return;
		}
		if (d2_ZOrderStack[i] != 0 && free == -1) {
			free = i + 1;
		}
		i--;
	} while (i > 0);
}

#else

/* A do-while (not a for loop) gives the reference's register roles. */
/* ADDRESS: GOLDTL 0x0046f4c0 */
/* ADDRESS: GOLDDETL 0x00462a20 */
void d2_ReorderControlStack(int slot)
{
	D2_STACK_ELEMENT_SLOT* s;
	int i;
	int free;

	free = -1;
	i = d2_ELEMENT_CAPACITY - 1;
	s = (D2_STACK_ELEMENT_SLOT*) &((D2_CONTROL_TL*) d2_Controls)[slot];
	do {
		if (((D2_STACK_ELEMENT_SLOT**) d2_ZOrderStack)[i] == s) {
			if (free != -1) {
				((D2_STACK_ELEMENT_SLOT**) d2_ZOrderStack)[free] = ((D2_STACK_ELEMENT_SLOT**) d2_ZOrderStack)[i];
				memmove(
					&((D2_STACK_ELEMENT_SLOT**) d2_ZOrderStack)[i],
					&((D2_STACK_ELEMENT_SLOT**) d2_ZOrderStack)[i + 1],
					(d2_ELEMENT_CAPACITY - 2) * 4 - i * 4
				);
			}
			return;
		}
		if (((D2_STACK_ELEMENT_SLOT**) d2_ZOrderStack)[i] != 0 && free == -1) {
			free = i + 1;
		}
		i--;
	} while (i > 0);
}

#endif
