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
	float angle1[3], matrix1[16];
	float angle2[3], matrix2[16];
	float angle3[3], matrix3[16];
	float angle4[3], matrix4[16];
	float* out;
	int record;

	inset = 1.0f / (float) *(unsigned int*) 0x633748;
	extent = 1.0f - inset;
	extent = extent - inset;

	out = output;
	out[2] = inset;
	out[3] = inset;
	out[0] = inset;
	out[1] = extent + inset;
	out[4] = extent + inset;
	out[5] = inset;
	out[6] = extent + inset;
	out[7] = inset;
	out[8] = extent + inset;
	out[9] = extent + inset;
	out[10] = inset;
	out[11] = extent + inset;
	out[12] = inset;
	out[13] = inset;
	out[14] = extent + inset;
	out[15] = extent + inset;
	out[16] = inset;
	out[17] = extent + inset;
	out[18] = inset;
	out[19] = inset;
	out[20] = extent + inset;
	out[21] = inset;
	out[22] = extent + inset;
	out[23] = extent + inset;

	out = output + 24;

	for (record = 0; record < 63; ++record) {
		x1 = (float) rand() * *(float*) 0x5eb8f8;
		y1 = (float) rand() * *(float*) 0x5eb8f8;
		scale1 = (float) rand() * *(float*) 0x5ebad0 + *(float*) 0x5ebacc;

		angle1[0] = 0.0f;
		angle1[1] = 0.0f;
		angle1[2] = (float) rand() * *(float*) d3_TwoPi;
		angle1[2] = angle1[2] * *(float*) 0x5eb8f8;

		d3_BuildEulerRotationMatrix(angle1, matrix1);

		out[0] = (matrix1[0] * 1.0f + matrix1[4] * 0.0f + matrix1[8] * 0.0f) * scale1 + x1;
		out[1] = (matrix1[1] * 1.0f + matrix1[5] * 0.0f + matrix1[9] * 0.0f) * scale1 + y1;
		out[2] = (matrix1[0] * 0.0f + matrix1[4] * 0.0f + matrix1[8] * 0.0f) * scale1 + x1;
		out[3] = (matrix1[1] * 0.0f + matrix1[5] * 0.0f + matrix1[9] * 0.0f) * scale1 + y1;
		out[4] = (matrix1[0] * 0.0f + matrix1[4] * 1.0f + matrix1[8] * 0.0f) * scale1 + x1;
		out[5] = (matrix1[1] * 0.0f + matrix1[5] * 1.0f + matrix1[9] * 0.0f) * scale1 + y1;

		x2 = (float) rand() * *(float*) 0x5eb8f8;
		y2 = (float) rand() * *(float*) 0x5eb8f8;
		scale2 = (float) rand() * *(float*) 0x5ebad0 + *(float*) 0x5ebacc;

		angle2[0] = 0.0f;
		angle2[1] = 0.0f;
		angle2[2] = (float) rand() * *(float*) d3_TwoPi;
		angle2[2] = angle2[2] * *(float*) 0x5eb8f8;

		d3_BuildEulerRotationMatrix(angle2, matrix2);

		out[6] = (matrix2[0] * 0.0f + matrix2[4] * 1.0f + matrix2[8] * 0.0f) * scale2 + x2;
		out[7] = (matrix2[1] * 0.0f + matrix2[5] * 1.0f + matrix2[9] * 0.0f) * scale2 + y2;
		out[8] = (matrix2[0] * 1.0f + matrix2[4] * 1.0f + matrix2[8] * 0.0f) * scale2 + x2;
		out[9] = (matrix2[1] * 1.0f + matrix2[5] * 1.0f + matrix2[9] * 0.0f) * scale2 + y2;
		out[10] = (matrix2[0] * 1.0f + matrix2[4] * 0.0f + matrix2[8] * 0.0f) * scale2 + x2;
		out[11] = (matrix2[1] * 1.0f + matrix2[5] * 0.0f + matrix2[9] * 0.0f) * scale2 + y2;

		x3 = (float) rand() * *(float*) 0x5eb8f8;
		y3 = (float) rand() * *(float*) 0x5eb8f8;
		scale3 = (float) rand() * *(float*) 0x5ebad0 + *(float*) 0x5ebacc;

		angle3[0] = 0.0f;
		angle3[1] = 0.0f;
		angle3[2] = (float) rand() * *(float*) d3_TwoPi;
		angle3[2] = angle3[2] * *(float*) 0x5eb8f8;

		d3_BuildEulerRotationMatrix(angle3, matrix3);

		out[12] = (matrix3[0] * 0.0f + matrix3[4] * 0.0f + matrix3[8] * 0.0f) * scale3 + x3;
		out[13] = (matrix3[1] * 0.0f + matrix3[5] * 0.0f + matrix3[9] * 0.0f) * scale3 + y3;
		out[14] = (matrix3[0] * 1.0f + matrix3[4] * 1.0f + matrix3[8] * 0.0f) * scale3 + x3;
		out[15] = (matrix3[1] * 1.0f + matrix3[5] * 1.0f + matrix3[9] * 0.0f) * scale3 + y3;
		out[16] = (matrix3[0] * 1.0f + matrix3[4] * 0.0f + matrix3[8] * 0.0f) * scale3 + x3;
		out[17] = (matrix3[1] * 1.0f + matrix3[5] * 0.0f + matrix3[9] * 0.0f) * scale3 + y3;

		x4 = (float) rand() * *(float*) 0x5eb8f8;
		y4 = (float) rand() * *(float*) 0x5eb8f8;
		scale4 = (float) rand() * *(float*) 0x5ebad0 + *(float*) 0x5ebacc;

		angle4[0] = 0.0f;
		angle4[1] = 0.0f;
		angle4[2] = (float) rand() * *(float*) d3_TwoPi;
		angle4[2] = angle4[2] * *(float*) 0x5eb8f8;

		d3_BuildEulerRotationMatrix(angle4, matrix4);

		out[18] = (matrix4[0] * 0.0f + matrix4[4] * 0.0f + matrix4[8] * 0.0f) * scale4 + x4;
		out[19] = (matrix4[1] * 0.0f + matrix4[5] * 0.0f + matrix4[9] * 0.0f) * scale4 + y4;
		out[20] = (matrix4[0] * 0.0f + matrix4[4] * 1.0f + matrix4[8] * 0.0f) * scale4 + x4;
		out[21] = (matrix4[1] * 0.0f + matrix4[5] * 1.0f + matrix4[9] * 0.0f) * scale4 + y4;
		out[22] = (matrix4[0] * 1.0f + matrix4[4] * 1.0f + matrix4[8] * 0.0f) * scale4 + x4;
		out[23] = (matrix4[1] * 1.0f + matrix4[5] * 1.0f + matrix4[9] * 0.0f) * scale4 + y4;

		out += 24;
	}
}
