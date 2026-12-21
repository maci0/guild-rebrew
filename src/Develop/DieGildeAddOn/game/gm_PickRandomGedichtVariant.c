/* clang-format off */
#include "Develop/DieGildeAddOn/game/bard_event.h"
/* clang-format on */
BARD_EVENT* gm_GetBardEventEntry(int);
unsigned short gm_RandomMod(int);

/* ADDRESS: GOLD 0x004ac170 */
/* ADDRESS: GOLDTL 0x004ac290 */
/* ADDRESS: GOLDDETL 0x0049a5d0 */
/* ADDRESS: GOLDDE 0x004ac170 */
unsigned short gm_PickRandomGedichtVariant(int id)
{
	unsigned short variantId;
	BARD_EVENT* p;

	variantId = 0x1e2b;
	p = gm_GetBardEventEntry(id);
	if (p != 0) {
		/* NOLINTNEXTLINE(bugprone-branch-clone): identical branches reproduce the native code */
		if (p->f_8 == 0) {
			variantId = gm_RandomMod(10);
		}
		else {
			variantId = gm_RandomMod(10);
		}
	}
	return variantId;
}
