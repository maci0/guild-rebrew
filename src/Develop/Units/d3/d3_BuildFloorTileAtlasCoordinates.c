#include "Develop/Units/d3/d3_object.h"
#include <stdlib.h>
extern char d3_TwoPi[];
extern float flt_1;

/* Inferred: one inset base record followed by 63 randomized coordinate records. */
/* ADDRESS: GOLD 0x0043f300 */
void d3_BuildFloorTileAtlasCoordinates(float* output)
{
	float inset, extent, high;
	float x, y, scale;
	float angle[3], matrix[16];
	float ux, uy, vx, vy, diagonal_x, diagonal_y;
	float* out;
	int record;

	inset = flt_1 / (float) *(unsigned int*) 0x633748;
	extent = flt_1 - inset;
	extent = extent - inset;
	high = extent + inset;

	out = output;
	out[2] = inset;
	out[3] = inset;
	out[0] = inset;
	out[1] = high;
	out[4] = high;
	out[5] = high;
	out[6] = high;
	out[7] = inset;
	out[8] = high;
	out[9] = high;
	out[10] = inset;
	out[11] = high;
	out[12] = inset;
	out[13] = inset;
	out[14] = high;
	out[15] = high;
	out[16] = inset;
	out[17] = high;
	out[18] = inset;
	out[19] = inset;
	out[20] = high;
	out[21] = inset;
	out[22] = high;
	out[23] = high;

	out = output + 32;

	for (record = 0; record < 63; ++record) {
		x = (float) rand() * *(float*) 0x5eb8f8;
		y = (float) rand() * *(float*) 0x5eb8f8;
		scale = (float) rand() * *(float*) 0x5ebad0 + *(float*) 0x5ebacc;

		angle[0] = 0.0f;
		angle[2] = (float) rand() * *(float*) d3_TwoPi * *(float*) 0x5eb8f8;
		angle[1] = 0.0f;

		d3_BuildEulerRotationMatrix(angle, matrix);

		ux = matrix[8] * 0.0f;
		ux += matrix[4] * 0.0f;
		ux += matrix[0];
		uy = matrix[9] * 0.0f;
		uy += matrix[5] * 0.0f;
		uy += matrix[1];
		vx = matrix[8] * 0.0f;
		vx += matrix[0] * 0.0f;
		vx += matrix[4];
		vy = matrix[9] * 0.0f;
		vy += matrix[1] * 0.0f;
		vy += matrix[5];
		diagonal_x = matrix[8] * 0.0f;
		diagonal_x += matrix[4];
		diagonal_x += matrix[0];
		diagonal_y = matrix[9] * 0.0f;
		diagonal_y += matrix[5];
		diagonal_y += matrix[1];

		out[0] = vx * scale + x;
		out[1] = vy * scale + y;
		out[2] = x;
		out[3] = y;
		out[4] = ux * scale + x;
		out[5] = uy * scale + y;

		x = (float) rand() * *(float*) 0x5eb8f8;
		y = (float) rand() * *(float*) 0x5eb8f8;
		scale = (float) rand() * *(float*) 0x5ebad0 + *(float*) 0x5ebacc;

		angle[0] = 0.0f;
		angle[2] = (float) rand() * *(float*) d3_TwoPi * *(float*) 0x5eb8f8;
		angle[1] = 0.0f;

		d3_BuildEulerRotationMatrix(angle, matrix);

		ux = matrix[8] * 0.0f;
		ux += matrix[4] * 0.0f;
		ux += matrix[0];
		uy = matrix[9] * 0.0f;
		uy += matrix[5] * 0.0f;
		uy += matrix[1];
		vx = matrix[8] * 0.0f;
		vx += matrix[0] * 0.0f;
		vx += matrix[4];
		vy = matrix[9] * 0.0f;
		vy += matrix[1] * 0.0f;
		vy += matrix[5];
		diagonal_x = matrix[8] * 0.0f;
		diagonal_x += matrix[4];
		diagonal_x += matrix[0];
		diagonal_y = matrix[9] * 0.0f;
		diagonal_y += matrix[5];
		diagonal_y += matrix[1];

		out[6] = ux * scale + x;
		out[7] = uy * scale + y;
		out[8] = diagonal_x * scale + x;
		out[9] = diagonal_y * scale + y;
		out[10] = vx * scale + x;
		out[11] = vy * scale + y;

		x = (float) rand() * *(float*) 0x5eb8f8;
		y = (float) rand() * *(float*) 0x5eb8f8;
		scale = (float) rand() * *(float*) 0x5ebad0 + *(float*) 0x5ebacc;

		angle[0] = 0.0f;
		angle[2] = (float) rand() * *(float*) d3_TwoPi * *(float*) 0x5eb8f8;
		angle[1] = 0.0f;

		d3_BuildEulerRotationMatrix(angle, matrix);

		ux = matrix[8] * 0.0f;
		ux += matrix[4] * 0.0f;
		ux += matrix[0];
		uy = matrix[9] * 0.0f;
		uy += matrix[5] * 0.0f;
		uy += matrix[1];
		vx = matrix[8] * 0.0f;
		vx += matrix[0] * 0.0f;
		vx += matrix[4];
		vy = matrix[9] * 0.0f;
		vy += matrix[1] * 0.0f;
		vy += matrix[5];
		diagonal_x = matrix[8] * 0.0f;
		diagonal_x += matrix[4];
		diagonal_x += matrix[0];
		diagonal_y = matrix[9] * 0.0f;
		diagonal_y += matrix[5];
		diagonal_y += matrix[1];

		out[12] = x;
		out[13] = y;
		out[14] = diagonal_x * scale + x;
		out[15] = diagonal_y * scale + y;
		out[16] = vx * scale + x;
		out[17] = vy * scale + y;

		x = (float) rand() * *(float*) 0x5eb8f8;
		y = (float) rand() * *(float*) 0x5eb8f8;
		scale = (float) rand() * *(float*) 0x5ebad0 + *(float*) 0x5ebacc;

		angle[0] = 0.0f;
		angle[1] = 0.0f;
		angle[2] = (float) rand() * *(float*) d3_TwoPi * *(float*) 0x5eb8f8;

		d3_BuildEulerRotationMatrix(angle, matrix);

		ux = matrix[8] * 0.0f;
		ux += matrix[4] * 0.0f;
		ux += matrix[0];
		uy = matrix[9] * 0.0f;
		uy += matrix[5] * 0.0f;
		uy += matrix[1];
		vx = matrix[8] * 0.0f;
		vx += matrix[0] * 0.0f;
		vx += matrix[4];
		vy = matrix[9] * 0.0f;
		vy += matrix[1] * 0.0f;
		vy += matrix[5];
		diagonal_x = matrix[8] * 0.0f;
		diagonal_x += matrix[4];
		diagonal_x += matrix[0];
		diagonal_y = matrix[9] * 0.0f;
		diagonal_y += matrix[5];
		diagonal_y += matrix[1];

		out[18] = x;
		out[19] = y;
		out[20] = ux * scale + x;
		out[21] = uy * scale + y;
		out[22] = diagonal_x * scale + x;
		out[23] = diagonal_y * scale + y;

		out += 24;
	}
}
