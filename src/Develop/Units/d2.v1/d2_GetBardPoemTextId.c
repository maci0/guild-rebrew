#include "Develop/DieGildeAddOn/game/bard_event.h"
BARD_EVENT* gm_GetBardEventEntry(unsigned short a);

/* ADDRESS: GOLDTL 0x004ac2c0 */
/* ADDRESS: GOLDDE 0x0049a600 */
unsigned short d2_GetBardPoemTextId(unsigned short a0, unsigned short a1)
{
	unsigned short v;
	BARD_EVENT* r;

	v = a1;
	if (v >= 9) {
		v = 9;
	}
	r = gm_GetBardEventEntry(a0);
	if (r != 0) {
		if (r->f_8 == 0) {
			return v + 0x1e2b;
		}
		return v + 0x1e35;
	}
	return *((unsigned short*) ((unsigned short*) &a0 + 1));
}
