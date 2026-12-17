/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d3/d3_object.h"
/* clang-format on */

/* ADDRESS: GOLDTL 0x0045a1c0 */
int d3_GetAllAnimsMemorySize(void)
{
	int n;
	char* p;

	n = 0;
	d3_ResetMemoryCountFlags(0x104);
	for (p = d3_AnimListHead; p != d3_AnimListSentinel; p = *(char**) (p + 0x160)) {
		n += d3_GetAnimMemorySize(p);
	}
	return n;
}
