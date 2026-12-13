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

	inset = flt_1 / (float) *(unsigned int*) 0x633748;
	extent = flt_1 - inset - inset;

	out = output;
	out[2] = inset;
	out[3] = inset;
	out[0] = inset;
	extent = extent + inset;
	out[1] = extent;
	out[4] = extent;
	out[5] = inset;
	out[6] = extent;
	out[7] = inset;
	out[8] = extent;
	out[9] = extent;
	out[10] = inset;
	out[11] = extent;
	out[12] = inset;
	out[13] = inset;
	out[14] = extent;
	out[15] = extent;
	out[16] = inset;
	out[17] = extent;
	out[18] = inset;
	out[19] = inset;
	out[20] = extent;
	out[21] = inset;
	out[22] = extent;
	out[23] = extent;

	out = output + 32;

	record = 63;
	do {
		x1 = (float) rand() * *(float*) 0x5eb8f8;
		y1 = (float) rand() * *(float*) 0x5eb8f8;
		scale1 = (float) rand() * *(float*) 0x5ebad0 + *(float*) 0x5ebacc;

		angle1[0] = 0.0f;
		angle1[2] = (float) rand() * *(float*) d3_TwoPi * *(float*) 0x5eb8f8;
		angle1[1] = 0.0f;

		d3_BuildEulerRotationMatrix(angle1, matrix1);

		out[-6] = x1;
		out[-5] = y1;
		out[-8] = (matrix1[8] * 0.0f + matrix1[0] + matrix1[4]) * scale1 + x1;
		out[-7] = (matrix1[9] * 0.0f + matrix1[1] + matrix1[5]) * scale1 + y1;
		out[-4] = (matrix1[4] * 0.0f + matrix1[8] * 0.0f + matrix1[0]) * scale1 + x1;
		out[-3] = (matrix1[5] * 0.0f + matrix1[9] * 0.0f + matrix1[1]) * scale1 + y1;

		x2 = (float) rand() * *(float*) 0x5eb8f8;
		y2 = (float) rand() * *(float*) 0x5eb8f8;
		scale2 = (float) rand() * *(float*) 0x5ebad0 + *(float*) 0x5ebacc;

		angle2[0] = 0.0f;
		angle2[2] = (float) rand() * *(float*) d3_TwoPi * *(float*) 0x5eb8f8;
		angle2[1] = 0.0f;

		d3_BuildEulerRotationMatrix(angle2, matrix2);

		out[-2] = (matrix2[8] * 0.0f + matrix2[4] * 0.0f + matrix2[0]) * scale2 + x2;
		out[-1] = (matrix2[9] * 0.0f + matrix2[5] * 0.0f + matrix2[1]) * scale2 + y2;
		out[0] = (matrix2[8] * 0.0f + matrix2[4] + matrix2[0]) * scale2 + x2;
		out[1] = (matrix2[9] * 0.0f + matrix2[5] + matrix2[1]) * scale2 + y2;
		out[2] = (matrix2[0] * 0.0f + matrix2[8] * 0.0f + matrix2[4]) * scale2 + x2;
		out[3] = (matrix2[1] * 0.0f + matrix2[9] * 0.0f + matrix2[5]) * scale2 + y2;

		x3 = (float) rand() * *(float*) 0x5eb8f8;
		y3 = (float) rand() * *(float*) 0x5eb8f8;
		scale3 = (float) rand() * *(float*) 0x5ebad0 + *(float*) 0x5ebacc;

		angle3[0] = 0.0f;
		angle3[2] = (float) rand() * *(float*) d3_TwoPi * *(float*) 0x5eb8f8;
		angle3[1] = 0.0f;

		d3_BuildEulerRotationMatrix(angle3, matrix3);

		out[4] = x3;
		out[5] = y3;
		out[6] = (matrix3[8] * 0.0f + matrix3[4] + matrix3[0]) * scale3 + x3;
		out[7] = (matrix3[9] * 0.0f + matrix3[5] + matrix3[1]) * scale3 + y3;
		out[8] = (matrix3[0] * 0.0f + matrix3[8] * 0.0f + matrix3[4]) * scale3 + x3;
		out[9] = (matrix3[1] * 0.0f + matrix3[9] * 0.0f + matrix3[5]) * scale3 + y3;

		x4 = (float) rand() * *(float*) 0x5eb8f8;
		y4 = (float) rand() * *(float*) 0x5eb8f8;
		scale4 = (float) rand() * *(float*) 0x5ebad0 + *(float*) 0x5ebacc;

		angle4[0] = 0.0f;
		angle4[1] = 0.0f;
		angle4[2] = (float) rand() * *(float*) d3_TwoPi * *(float*) 0x5eb8f8;

		d3_BuildEulerRotationMatrix(angle4, matrix4);

		out[10] = x4;
		out[11] = y4;
		out[12] = (matrix4[8] * 0.0f + matrix4[4] * 0.0f + matrix4[0]) * scale4 + x4;
		out[13] = (matrix4[9] * 0.0f + matrix4[5] * 0.0f + matrix4[1]) * scale4 + y4;
		out[14] = (matrix4[8] * 0.0f + matrix4[4] + matrix4[0]) * scale4 + x4;
		out[15] = (matrix4[9] * 0.0f + matrix4[5] + matrix4[1]) * scale4 + y4;

		out += 24;
	} while (--record);
}
