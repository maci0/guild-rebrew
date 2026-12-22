/* gm_IsInRange: r=gm_MapEntityStatRange(a); return 0 for 0xa <= r <= 0xe, otherwise 2. */

/* clang-format off */
#include "spiel.h"
/* clang-format on */

/* ADDRESS: GOLD 0x00503f30 */
/* ADDRESS: GOLDDE 0x00503f30 */
/* ADDRESS: GOLDTL 0x00506df0 */
/* ADDRESS: GOLDDETL 0x004f2100 */
int gm_IsInRange(int a)
{
	int r;
	r = gm_MapEntityStatRange(a);
	if (r >= 0xa && r <= 0xe) {
		return 0;
	}
	return 2;
}

int gm_GetDefaultStatRangeResult(void)
{
	return 2;
}
