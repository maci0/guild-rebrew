#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d3/d3_object.h"


/* ADDRESS: GOLDTL 0x0045a1c0 */
int __cdecl d3_GetAllAnimsMemorySize(void)
{
	int n;
	char* p;

	n = 0;
	d3_ResetMemoryCountFlags(0x104);
	for (p = g_1042320; p != d3_AnimListSentinel; p = *(char**) (p + 0x160)) {
		n += d3_GetAnimMemorySize(p);
	}
	return n;
}
