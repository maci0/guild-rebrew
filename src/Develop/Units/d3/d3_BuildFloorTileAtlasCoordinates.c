#include "Develop/Units/d3/d3_object.h"

#include <stdlib.h>
extern char d3_TwoPi[];
extern float flt_1;

/* Inferred: one inset base record followed by 63 randomized coordinate records. */
/* ADDRESS: GOLD 0x0043f300 */
void d3_BuildFloorTileAtlasCoordinates(float* output)
{
	float inset, extent;
	float x1, y1, scale1;
	float x2, y2, scale2;
	float x3, y3, scale3;
	float x4, y4, scale4;
	float angle1[3], matrix[16];
	float angle2[3];
	float angle3[3];
	float angle4[3];
	float prod1, prod2, sum1, sum2;

	float* out;
	int record;

	inset = flt_1 / (float) *(unsigned int*) 0x633748;
	extent = flt_1 - inset;
	extent = extent - inset;

	out = output;
	out[2] = inset;
	out[3] = inset;
	out[0] = inset;
	out[1] = extent + inset;
	out[4] = extent + inset;
	out[5] = extent;
	out[6] = extent;
	out[7] = extent;
	out[8] = extent + inset;
	out[9] = extent + inset;
	out[10] = extent + inset;
	out[11] = extent + inset;
	out[12] = extent;
	out[13] = extent;
	out[14] = extent;
	out[15] = extent;
	out[16] = extent;
	out[17] = extent;
	out[18] = extent;
	out[19] = extent;
	out[20] = extent + inset;
	out[21] = extent;
	out[22] = extent + inset;
	out[23] = extent + inset;

	out = output + 32;
	record = 63;

	do {
		x1 = (float) rand() * *(float*) 0x5eb8f8;
		y1 = (float) rand() * *(float*) 0x5eb8f8;
		scale1 = (float) rand() * *(float*) 0x5ebad0 + *(float*) 0x5ebacc;

		angle1[0] = 0.0f;
		prod1 = (float) rand() * *(float*) d3_TwoPi;
		angle1[1] = 0.0f;
		angle1[2] = prod1 * *(float*) 0x5eb8f8;

		d3_BuildEulerRotationMatrix(angle1, matrix);

		prod1 = matrix[8] * 0.0f;
		prod2 = matrix[4] * 0.0f;
		out[-6] = x1;
		out[-5] = y1;
		sum1 = prod1 + (prod2 + matrix[0]);
		prod1 = matrix[9] * 0.0f;
		prod2 = matrix[5] * 0.0f;
		sum2 = prod1 + prod2 + matrix[1];
		out[-8] = sum1 * scale1 + x1;
		out[-7] = sum2 * scale1 + y1;
		prod1 = matrix[4] * 0.0f;
		prod2 = matrix[8] * 0.0f;
		sum1 = prod1 + prod2 + matrix[0];
		prod1 = matrix[5] * 0.0f;
		prod2 = matrix[9] * 0.0f;
		sum2 = prod1 + prod2 + matrix[1];
		out[-4] = sum1 * scale1 + x1;
		out[-3] = sum2 * scale1 + y1;

		x2 = (float) rand() * *(float*) 0x5eb8f8;
		y2 = (float) rand() * *(float*) 0x5eb8f8;
		scale2 = (float) rand() * *(float*) 0x5ebad0 + *(float*) 0x5ebacc;

		angle2[0] = 0.0f;
		prod1 = (float) rand() * *(float*) d3_TwoPi;
		angle2[1] = 0.0f;
		angle2[2] = prod1 * *(float*) 0x5eb8f8;

		d3_BuildEulerRotationMatrix(angle2, matrix);

		prod1 = matrix[4] * 0.0f;
		prod2 = matrix[8] * 0.0f;
		sum1 = prod1 + prod2 + matrix[0];
		prod1 = matrix[5] * 0.0f;
		prod2 = matrix[9] * 0.0f;
		sum2 = prod1 + prod2 + matrix[1];
		out[-2] = sum1 * scale2 + x2;
		out[-1] = sum2 * scale2 + y2;
		prod1 = matrix[8] * 0.0f;
		sum1 = prod1 + matrix[4] + matrix[0];
		prod1 = matrix[9] * 0.0f;
		sum2 = prod1 + matrix[5] + matrix[1];
		out[0] = sum1 * scale2 + x2;
		out[1] = sum2 * scale2 + y2;
		prod1 = matrix[0] * 0.0f;
		prod2 = matrix[8] * 0.0f;
		sum1 = prod1 + prod2 + matrix[4];
		prod1 = matrix[1] * 0.0f;
		prod2 = matrix[9] * 0.0f;
		sum2 = prod1 + prod2 + matrix[5];
		out[2] = sum1 * scale2 + x2;
		out[3] = sum2 * scale2 + y2;

		x3 = (float) rand() * *(float*) 0x5eb8f8;
		y3 = (float) rand() * *(float*) 0x5eb8f8;
		scale3 = (float) rand() * *(float*) 0x5ebad0 + *(float*) 0x5ebacc;

		angle3[0] = 0.0f;
		prod1 = (float) rand() * *(float*) d3_TwoPi;
		angle3[1] = 0.0f;
		angle3[2] = prod1 * *(float*) 0x5eb8f8;

		d3_BuildEulerRotationMatrix(angle3, matrix);

		prod1 = matrix[8] * 0.0f;
		out[4] = x3;
		out[5] = y3;
		sum1 = prod1 + matrix[4] + matrix[0];
		prod1 = matrix[9] * 0.0f;
		sum2 = prod1 + matrix[5] + matrix[1];
		out[6] = sum1 * scale3 + x3;
		out[7] = sum2 * scale3 + y3;
		prod1 = matrix[0] * 0.0f;
		prod2 = matrix[8] * 0.0f;
		sum1 = prod1 + prod2 + matrix[4];
		prod1 = matrix[1] * 0.0f;
		prod2 = matrix[9] * 0.0f;
		sum2 = prod1 + prod2 + matrix[5];
		out[8] = sum1 * scale3 + x3;
		out[9] = sum2 * scale3 + y3;

		x4 = (float) rand() * *(float*) 0x5eb8f8;
		y4 = (float) rand() * *(float*) 0x5eb8f8;
		scale4 = (float) rand() * *(float*) 0x5ebad0 + *(float*) 0x5ebacc;

		angle4[0] = 0.0f;
		angle4[1] = 0.0f;
		prod1 = (float) rand() * *(float*) d3_TwoPi;
		angle4[2] = prod1 * *(float*) 0x5eb8f8;

		d3_BuildEulerRotationMatrix(angle4, matrix);

		prod1 = matrix[4] * 0.0f;
		prod2 = matrix[8] * 0.0f;
		out[10] = x4;
		out[11] = y4;
		sum1 = prod1 + prod2 + matrix[0];
		prod1 = matrix[5] * 0.0f;
		prod2 = matrix[9] * 0.0f;
		sum2 = prod1 + prod2 + matrix[1];
		out[12] = sum1 * scale4 + x4;
		out[13] = sum2 * scale4 + y4;
		prod1 = matrix[8] * 0.0f;
		sum1 = prod1 + matrix[4] + matrix[0];
		prod1 = matrix[9] * 0.0f;
		sum2 = prod1 + matrix[5] + matrix[1];
		out[14] = sum1 * scale4 + x4;
		out[15] = sum2 * scale4 + y4;

		out += 24;
	} while (--record != 0);
}
