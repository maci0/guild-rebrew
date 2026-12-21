/* clang-format off */
#include <math.h>
/* clang-format on */

/* ADDRESS: GOLDDETL 0x00447300 */
/* ADDRESS: GOLDDE 0x00453d60 */
void d3_WrapEulerAnglesPi(float* a, float* b, float* oa, float* ob)
{
	int k;
	float t;
	float d;
	float x;

	for (k = 0; k < 3; k++) {
		oa[k] = (fmod(a[k], 6.2831855f));
		ob[k] = t = fmod(b[k], 6.2831855f);
		d = (fabs(t - oa[k]));
		x = oa[k] + 6.2831855f;
		if (d > fabs(t - x)) {
			oa[k] = x;
		}
		else {
			x = oa[k] - 6.2831855f;
			if (d > fabs(t - x)) {
				oa[k] = x;
			}
		}
	}
}
