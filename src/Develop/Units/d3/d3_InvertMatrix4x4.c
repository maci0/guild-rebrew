/* clang-format off */
#include "Develop/Units/d3/d3_object.h"
#include <math.h>
/* clang-format on */

/* ADDRESS: GOLD 0x00454060 */
/* ADDRESS: GOLDDE 0x00454070 */
void d3_InvertMatrix4x4(float* a, float* out)
{
	unsigned char row3_z = 14;
	double p, q, r, s, t;
	float u;
	float first, determinant, scale;

	q = a[6] * a[15] - a[row3_z] * a[7];
	p = a[10] * a[15] - a[14] * a[11];
	r = a[6] * a[11] - a[7] * a[10];
	first = a[5] * p - a[9] * q + a[13] * r;
	s = a[15] * a[2] - a[14] * a[3];
	t = a[11] * a[2] - a[3] * a[10];
	u = a[7] * a[2] - a[3] * a[6];
	determinant = first * a[0] - (a[1] * p - a[9] * s + a[13] * t) * a[4] + (a[1] * q - a[5] * s + a[13] * u) * a[8] -
				  (a[1] * r - a[5] * t + a[9] * u) * a[12];
	if (fabs(determinant) < 1.0e-7f) {
		d3_TransposeMatrix4x4((int*) a, (int*) out);
		return;
	}
	else {
		scale = 1.0f / determinant;
		out[0] = scale * first;
		out[1] =
			-(((a[10] * a[15] - a[14] * a[11]) * a[1] - (a[15] * a[2] - a[14] * a[3]) * a[9] +
			   (a[11] * a[2] - a[3] * a[10]) * a[13]) *
			  scale);
		out[2] = ((a[6] * a[15] - a[14] * a[7]) * a[1] - (a[15] * a[2] - a[14] * a[3]) * a[5] +
				  (a[7] * a[2] - a[3] * a[6]) * a[13]) *
				 scale;
		out[3] =
			-(((a[6] * a[11] - a[7] * a[10]) * a[1] - (a[11] * a[2] - a[3] * a[10]) * a[5] +
			   (a[7] * a[2] - a[3] * a[6]) * a[9]) *
			  scale);
		out[4] =
			-(((a[15] * a[10] - a[14] * a[11]) * a[4] - (a[6] * a[15] - a[14] * a[7]) * a[8] +
			   (a[6] * a[11] - a[7] * a[10]) * a[12]) *
			  scale);
		out[5] = (((a[15] * a[10]) - a[14] * a[11]) * a[0] - (a[15] * a[2] - a[3] * a[14]) * a[8] +
				  (a[11] * a[2] - a[3] * a[10]) * a[12]) *
				 scale;
		out[6] =
			-(((a[6] * a[15] - a[14] * a[7]) * a[0] - (a[15] * a[2] - a[14] * a[3]) * a[4] +
			   (a[7] * a[2] - a[3] * a[6]) * a[12]) *
			  scale);
		out[7] = ((a[6] * a[11] - a[7] * a[10]) * a[0] - (a[11] * a[2] - a[3] * a[10]) * a[4] +
				  (a[7] * a[2] - a[3] * a[6]) * a[8]) *
				 scale;
		out[8] = ((a[9] * a[15] - a[13] * a[11]) * a[4] - (a[15] * a[5] - a[7] * a[13]) * a[8] +
				  (a[11] * a[5] - a[9] * a[7]) * a[12]) *
				 scale;
		out[9] =
			-(((a[9] * a[15] - a[13] * a[11]) * a[0] - (a[1] * a[15] - a[3] * a[13]) * a[8] +
			   (a[1] * a[11] - a[9] * a[3]) * a[12]) *
			  scale);
		out[10] = ((a[15] * a[5] - a[7] * a[13]) * a[0] - (a[1] * a[15] - a[3] * a[13]) * a[4] +
				   (a[7] * a[1] - a[3] * a[5]) * a[12]) *
				  scale;
		out[11] =
			-(((a[11] * a[5] - a[9] * a[7]) * a[0] - (a[1] * a[11] - a[9] * a[3]) * a[4] +
			   (a[7] * a[1] - a[3] * a[5]) * a[8]) *
			  scale);
		out[12] =
			-(((a[14] * a[9] - a[13] * a[10]) * a[4] - (a[14] * a[5] - a[13] * a[6]) * a[8] +
			   (a[10] * a[5] - a[9] * a[6]) * a[12]) *
			  scale);
		out[13] = ((a[14] * a[9] - a[13] * a[10]) * a[0] - (a[14] * a[1] - a[13] * a[2]) * a[8] +
				   (a[1] * a[10] - a[9] * a[2]) * a[12]) *
				  scale;
		out[14] =
			-(((a[14] * a[5] - a[13] * a[6]) * a[0] - (a[14] * a[1] - a[13] * a[2]) * a[4] +
			   (a[1] * a[6] - a[5] * a[2]) * a[12]) *
			  scale);
		out[15] = ((a[10] * a[5] - a[9] * a[6]) * a[0] - ((a[1] * a[10]) - a[9] * a[2]) * a[4] +
				   (a[1] * a[6] - a[5] * a[2]) * a[8]) *
				  scale;
	}
}
