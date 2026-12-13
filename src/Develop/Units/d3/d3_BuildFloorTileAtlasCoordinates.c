#include "Develop/Units/d3/d3_object.h"
#include <stdlib.h>
extern char d3_TwoPi[];
extern float flt_1;

/* Inferred: one inset base record followed by 63 randomized coordinate records. */
/* ADDRESS: GOLD 0x0043f300 */
void d3_BuildFloorTileAtlasCoordinates(float* output)
{
	float inset, extent, full_extent;
	float x1, y1, scale1;
	float x2, y2, scale2;
	float x3, y3, scale3;
	float x4, y4, scale4;
	float angle1[3], matrix1[16];
	float angle2[3], matrix2[16];
	float angle3[3], matrix3[16];
	float angle4[3], matrix4[16];
	float ux1, uy1, vx1, vy1, diagonal_x1, diagonal_y1;
	float ux2, uy2, vx2, vy2, diagonal_x2, diagonal_y2;
	float ux3, uy3, vx3, vy3, diagonal_x3, diagonal_y3;
	float ux4, uy4, vx4, vy4, diagonal_x4, diagonal_y4;
	float* out;
	int record;

	inset = flt_1 / (float) *(unsigned int*) 0x633748;
	extent = flt_1 - inset;
	extent = extent - inset;

	out = output;
	out[2] = inset;
	out[3] = inset;
	out[0] = inset;
	full_extent = extent + inset;
	out[1] = full_extent;
	out[4] = full_extent;
	out[5] = inset;
	out[6] = full_extent;
	out[7] = inset;
	out[8] = full_extent;
	out[9] = extent;
	out[10] = inset;
	out[11] = full_extent;
	out[12] = inset;
	out[13] = inset;
	out[14] = full_extent;
	out[15] = extent;
	out[16] = inset;
	out[17] = full_extent;
	out[18] = inset;
	out[19] = inset;
	out[20] = full_extent;
	out[21] = inset;
	out[22] = full_extent;
	out[23] = extent;

	out = output + 32;

	for (record = 0; record < 63; ++record) {
		x1 = (float) rand() * *(float*) 0x5eb8f8;
		y1 = (float) rand() * *(float*) 0x5eb8f8;
		scale1 = (float) rand() * *(float*) 0x5ebad0 + *(float*) 0x5ebacc;

		angle1[0] = 0.0f;
		angle1[2] = (float) rand() * *(float*) d3_TwoPi;
		angle1[1] = 0.0f;
		angle1[2] = angle1[2] * *(float*) 0x5eb8f8;

		d3_BuildEulerRotationMatrix(angle1, matrix1);

		ux1 = matrix1[4] * 0.0f + matrix1[8] * 0.0f + matrix1[0];
		uy1 = matrix1[5] * 0.0f + matrix1[9] * 0.0f + matrix1[1];
		vx1 = matrix1[0] * 0.0f + matrix1[8] * 0.0f + matrix1[4];
		vy1 = matrix1[1] * 0.0f + matrix1[9] * 0.0f + matrix1[5];
		diagonal_x1 = matrix1[8] * 0.0f + matrix1[4] + matrix1[0];
		diagonal_y1 = matrix1[9] * 0.0f + matrix1[5] + matrix1[1];

		out[-6] = x1;
		out[-5] = y1;
		out[-8] = vx1 * scale1 + x1;
		out[-7] = vy1 * scale1 + y1;
		out[-4] = ux1 * scale1 + x1;
		out[-3] = uy1 * scale1 + y1;

		x2 = (float) rand() * *(float*) 0x5eb8f8;
		y2 = (float) rand() * *(float*) 0x5eb8f8;
		scale2 = (float) rand() * *(float*) 0x5ebad0 + *(float*) 0x5ebacc;

		angle2[0] = 0.0f;
		angle2[2] = (float) rand() * *(float*) d3_TwoPi;
		angle2[1] = 0.0f;
		angle2[2] = angle2[2] * *(float*) 0x5eb8f8;

		d3_BuildEulerRotationMatrix(angle2, matrix2);

		ux2 = matrix2[4] * 0.0f + matrix2[8] * 0.0f + matrix2[0];
		uy2 = matrix2[5] * 0.0f + matrix2[9] * 0.0f + matrix2[1];
		vx2 = matrix2[0] * 0.0f + matrix2[8] * 0.0f + matrix2[4];
		vy2 = matrix2[1] * 0.0f + matrix2[9] * 0.0f + matrix2[5];
		diagonal_x2 = matrix2[8] * 0.0f + matrix2[4] + matrix2[0];
		diagonal_y2 = matrix2[9] * 0.0f + matrix2[5] + matrix2[1];

		out[-2] = ux2 * scale2 + x2;
		out[-1] = uy2 * scale2 + y2;
		out[0] = diagonal_x2 * scale2 + x2;
		out[1] = diagonal_y2 * scale2 + y2;
		out[2] = vx2 * scale2 + x2;
		out[3] = vy2 * scale2 + y2;

		x3 = (float) rand() * *(float*) 0x5eb8f8;
		y3 = (float) rand() * *(float*) 0x5eb8f8;
		scale3 = (float) rand() * *(float*) 0x5ebad0 + *(float*) 0x5ebacc;

		angle3[0] = 0.0f;
		angle3[2] = (float) rand() * *(float*) d3_TwoPi;
		angle3[1] = 0.0f;
		angle3[2] = angle3[2] * *(float*) 0x5eb8f8;

		d3_BuildEulerRotationMatrix(angle3, matrix3);

		ux3 = matrix3[4] * 0.0f + matrix3[8] * 0.0f + matrix3[0];
		uy3 = matrix3[5] * 0.0f + matrix3[9] * 0.0f + matrix3[1];
		vx3 = matrix3[0] * 0.0f + matrix3[8] * 0.0f + matrix3[4];
		vy3 = matrix3[1] * 0.0f + (matrix3[9] * 0.0f + matrix3[5]);
		diagonal_x3 = matrix3[8] * 0.0f + matrix3[4] + matrix3[0];
		diagonal_y3 = matrix3[9] * 0.0f + matrix3[5] + matrix3[1];

		out[4] = x3;
		out[5] = y3;
		out[6] = diagonal_x3 * scale3 + x3;
		out[7] = diagonal_y3 * scale3 + y3;
		out[8] = vx3 * scale3 + x3;
		out[9] = vy3 * scale3 + y3;

		x4 = (float) rand() * *(float*) 0x5eb8f8;
		y4 = (float) rand() * *(float*) 0x5eb8f8;
		scale4 = (float) rand() * *(float*) 0x5ebad0 + *(float*) 0x5ebacc;

		angle4[0] = 0.0f;
		angle4[1] = 0.0f;
		angle4[2] = (float) rand() * *(float*) d3_TwoPi * *(float*) 0x5eb8f8;

		d3_BuildEulerRotationMatrix(angle4, matrix4);

		ux4 = matrix4[4] * 0.0f + matrix4[8] * 0.0f + matrix4[0];
		uy4 = matrix4[5] * 0.0f + matrix4[9] * 0.0f + matrix4[1];
		vx4 = matrix4[0] * 0.0f + matrix4[8] * 0.0f + matrix4[4];
		vy4 = matrix4[1] * 0.0f + matrix4[9] * 0.0f + matrix4[5];
		diagonal_x4 = matrix4[8] * 0.0f + matrix4[4] + matrix4[0];
		diagonal_y4 = matrix4[9] * 0.0f + matrix4[5] + matrix4[1];

		out[10] = x4;
		out[11] = y4;
		out[12] = ux4 * scale4 + x4;
		out[13] = uy4 * scale4 + y4;
		out[14] = diagonal_x4 * scale4 + x4;
		out[15] = diagonal_y4 * scale4 + y4;

		out += 24;
	}
}
