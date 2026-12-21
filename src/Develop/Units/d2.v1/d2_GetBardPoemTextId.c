#include "Develop/DieGildeAddOn/game/bard_event.h"
BARD_EVENT* gm_GetBardEventEntry(unsigned short bardEventId);

/* ADDRESS: GOLDTL 0x004ac2c0 */
/* ADDRESS: GOLDDETL 0x0049a600 */
/* ADDRESS: GOLDDE 0x004ac1a0 */
unsigned short d2_GetBardPoemTextId(unsigned short bardEventId, unsigned short poemVariant)
{
	unsigned short poemVariantIndex;
	BARD_EVENT* bardEvent;
	poemVariantIndex = poemVariant >= 9 ? 9 : poemVariant;
	bardEvent = gm_GetBardEventEntry(bardEventId);
	if (bardEvent != 0) {
		if (bardEvent->f_8 == 0) {
			return poemVariantIndex + 0x1e2b;
		}
		return poemVariantIndex + 0x1e35;
	}
	return *(volatile unsigned short*) &poemVariant;
}
