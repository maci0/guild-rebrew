/* clang-format off */
#include "Develop/Units/d3/d3_object.h"
#include <math.h>
/* clang-format on */

extern float d3_FrustumCornerRays[];

/* ADDRESS: GOLDDETL 0x0044eed0 */
void d3_ResetSkyDomeNormals(char* sky, char flags)
{
	float direction[4];
	float edges[2][4];
	float row_fraction;
	int row;
	int column;

	if (sky == 0) {
		return;
	}
	*(int*) (sky + 0xc) = -1;
	if (flags == 0) {
		return;
	}
	for (row = 0; row < 6; row++) {
		row_fraction = row * 0.2f;
		d3_LerpVec3(&d3_FrustumCornerRays[12], &d3_FrustumCornerRays[4], row_fraction, edges[0]);
		d3_LerpVec3(&d3_FrustumCornerRays[8], d3_FrustumCornerRays, row_fraction, edges[1]);
		for (column = 0; column < 8; column++) {
			d3_LerpVec3(edges[0], edges[1], column * 0.14285715f, direction);
			d3_NormalizeVector(direction);
			*(float*) (sky + 0x9c + (row * 8 + column) * 0x10) = atan2(direction[0], direction[2]);
		}
	}
}
