
/* gm_CheckStatInRange: r=gm_MapEntityStatRange(a); return 0 for 0xa <= r <= 0xe, otherwise 2. */

#include "spiel.h"

int __cdecl gm_CheckStatInRange(int a)
{
	int r;
	r = gm_MapEntityStatRange(a);
	if (r >= 0xa && r <= 0xe) {
		return 0;
	}
	return 2;
}

// gm_IsInRange



/* ADDRESS: GOLDTL 0x00506df0 */
/* ADDRESS: GOLDDE 0x004f2100 */
int __cdecl gm_IsInRange(int x)
{
	int stat_range;
	stat_range = gm_MapEntityStatRange(x);
	if (stat_range >= 10 && stat_range <= 14) {
		return 0;
	}
	return 2;
}

int __cdecl gm_GetDefaultStatRangeResult(void)
{
	return 2;
}
