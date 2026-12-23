/* clang-format off */
#include "Develop/Units/d3/d3_object.h"
#include <stdlib.h>
/* clang-format on */
extern char d3_TwoPi[];
extern float flt_1;

/* Inferred: one inset base record followed by 63 randomized coordinate records. */
/* ADDRESS: GOLD 0x0043f300 */
/* ADDRESS: GOLDDE 0x0043f300 */
void d3_BuildFloorTileAtlasCoordinates(float* output)
{
	float inset, extent;
	float x1, y1, scale1;
	float x2, y2, scale2;
	float x4, y4, scale4;
	float x3, y3, scale3;
	float angle2[3];
	float angle1[3], matrix[16];
	float angle3[3];
	float angle4[3];
	float prod1, prod2, sum1, sum2;

	float* out;
	int record;

	inset = flt_1 / (float) *(unsigned int*) &d3_FloorTileTexResolution;
	extent = flt_1 - inset;
	extent = extent - inset;
	prod1 = extent;
	prod2 = extent;
	sum2 = prod2 + inset;
	sum1 = prod1 + inset;

	out = output;
	out[2] = inset;
	out[3] = inset;
	out[0] = inset;

	out[1] = sum1;
	out[4] = sum2;
	out[5] = inset;
	out[6] = sum1;
	out[7] = inset;
	out[8] = sum2;
	out[9] = sum1;
	out[10] = inset;
	out[11] = sum2;
	out[12] = inset;
	out[13] = inset;
	out[14] = sum1;
	out[15] = sum2;
	out[16] = inset;
	out[17] = sum1;
	out[18] = inset;
	out[19] = inset;
	out[20] = sum2;
	out[21] = inset;
	out[22] = sum1;
	out[23] = sum2;

	out = output + 32;

	for (record = 0; record < 63; ++record) {
		x1 = (float) rand() * 3.051851e-05f;
		y1 = (float) rand() * 3.051851e-05f;
		scale1 = (float) rand() * 1.01728365e-05f + 0.9f;

		angle1[0] = 0.0f;
		prod1 = (float) rand() * *(float*) d3_TwoPi;
		angle1[2] = prod1 * 3.051851e-05f;
		angle1[1] = 0.0f;

		d3_BuildEulerRotationMatrix(angle1, matrix);

		prod1 = matrix[8] * 0.0f;
		prod2 = matrix[4] * 0.0f;
		out[-6] = x1;
		out[-5] = y1;
		sum1 = prod1 + prod2 + matrix[0];
		prod2 = matrix[5] * 0.0f;
		prod1 = matrix[9] * 0.0f;
		sum2 = (prod1 + prod2) + matrix[1];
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

		x2 = (float) rand() * 3.051851e-05f;
		y2 = (float) rand() * 3.051851e-05f;
		scale2 = (float) rand() * 1.01728365e-05f + 0.9f;

		angle2[0] = 0.0f;
		prod1 = (float) rand() * *(float*) d3_TwoPi;
		angle2[1] = 0.0f;
		angle2[2] = prod1 * 3.051851e-05f;

		d3_BuildEulerRotationMatrix(angle2, matrix);

		prod1 = matrix[4] * 0.0f;
		prod2 = matrix[8] * 0.0f;
		sum1 = prod1 + prod2 + matrix[0];
		prod1 = matrix[5] * 0.0f;
		prod2 = matrix[9] * 0.0f;
		sum2 = prod1 + prod2 + matrix[1];
		out[-1] = sum2 * scale2 + y2;
		out[-2] = sum1 * scale2 + x2;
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
		out[3] = sum2 * scale2 + y2;
		out[2] = sum1 * scale2 + x2;

		x3 = (float) rand() * 3.051851e-05f;
		y3 = (float) rand() * 3.051851e-05f;
		scale3 = (float) rand() * 1.01728365e-05f + 0.9f;

		angle3[0] = 0.0f;
		prod1 = (float) rand() * *(float*) d3_TwoPi;
		angle3[1] = 0.0f;
		angle3[2] = prod1 * 3.051851e-05f;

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
		{
			sum1 = (prod1 + prod2);
			sum1 += matrix[4];
		}
		prod1 = matrix[1] * 0.0f;
		prod2 = matrix[9] * 0.0f;
		sum2 = prod1 + prod2 + matrix[5];
		out[8] = sum1 * scale3 + x3;
		out[9] = sum2 * scale3 + y3;

		x4 = (float) rand() * 3.051851e-05f;
		y4 = (float) rand() * 3.051851e-05f;
		scale4 = (float) rand() * 1.01728365e-05f + 0.9f;

		angle4[0] = 0.0f;
		angle4[1] = 0.0f;
		prod1 = (float) rand() * *(float*) d3_TwoPi;
		angle4[2] = prod1 * 3.051851e-05f;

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
	}
}
