/* clang-format off */
#include <math.h>
/* clang-format on */

/* Flat distance between a2's position and the position reached from a1. */
/* ADDRESS: GOLDTL 0x004cefb0 */
/* ADDRESS: GOLDDETL 0x004bc510 */
/* ADDRESS: GOLD 0x004ce1b0 */
/* ADDRESS: GOLDDE 0x004ce1b0 */
float gm_CalcEntityFlatDistance(char* source, char* target)
{
	char* p;
	float a[2];
	struct {
		float z, x;
	} b;

	a[0] = *(float*) (target + 0x4c);
	a[1] = *(float*) (target + 0x54);
	p = *(char**) (*(char**) (source + 0x184) + 0x34);
	b.x = *(float*) (p + 0x4c);
	b.z = *(float*) (p + 0x54);
	a[0] -= b.x;
	return sqrt((a[1] - b.z) * (a[1] - b.z) + a[0] * a[0]);
}
