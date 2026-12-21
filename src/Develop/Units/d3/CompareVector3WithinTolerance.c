/* clang-format off */
#include <math.h>
#include "Develop/Units/d3/client_scene_transform.h"
/* clang-format on */

/* ADDRESS: GOLDTL 0x00451840 */
/* ADDRESS: GOLDDETL 0x00447420 */
/* ADDRESS: GOLDDE 0x00453e80 */
int CompareVector3WithinTolerance(float* a, float* b, float eps)
{
	if (!(fabs(b[0] - a[0]) <= eps) || !(fabs(b[1] - a[1]) <= eps) || !(fabs(b[2] - a[2]) <= eps)) {
		return 0;
	}
	return 1;
}
