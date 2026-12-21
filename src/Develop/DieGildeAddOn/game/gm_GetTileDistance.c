extern char dbl_2_9081633[];

/* clang-format off */
#include <math.h>
/* clang-format on */

#pragma intrinsic(fabs, sqrt)

/* ADDRESS: GOLDDETL 0x004ede60 */
/* ADDRESS: GOLDDE 0x004ffc90 */
double gm_GetTileDistance(int x1, int y1, int x2, int y2)
{
	double dx;
	double dy;

	dx = fabs((double) x1 - (double) x2);
	dy = fabs((double) y1 - (double) y2);
	return sqrt(dx * dx + dy * dy) * *(double*) dbl_2_9081633;
}
