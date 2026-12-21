/* clang-format off */
#include "Develop/DieGildeAddOn/game/head_set.h"
/* clang-format on */

/* SIZE 0x44 */

void gm_ResolveHeadSetIcons(HEAD_SET*);

/* ADDRESS: GOLDDETL 0x004e9500 */
/* ADDRESS: GOLDDE 0x004fb330 */
HEAD_SET* gm_FindOrAllocHeadSet(int which, int key)
{
	HEAD_SET* base;
	int i;

	i = 0;
	if (which == 0) {
		base = gm_MaleHeadSets;
	}
	else if (which == 1) {
		base = gm_FemaleHeadSets;
	}
	else {
		return 0;
	}
	for (; i < 0x5f; i++) {
		if (base[i].key == 0) {
			break;
		}
		if (base[i].key == key) {
			gm_ResolveHeadSetIcons(&base[i]);
			return &base[i];
		}
	}
	return &base[i];
}
