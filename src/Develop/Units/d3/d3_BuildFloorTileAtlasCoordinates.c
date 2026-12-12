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
	extent = flt_1 - inset - inset;
	high = extent + inset;

	out = output;
	out[0] = inset;
	out[1] = high;
	out[2] = inset;
	out[3] = inset;
	out[4] = high;
	out[5] = inset;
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
	record = 63;
	do {
		x = (float) rand() * *(float*) 0x5eb8f8;
		y = (float) rand() * *(float*) 0x5eb8f8;
		scale = (float) rand() * *(float*) 0x5ebad0 + *(float*) 0x5ebacc;

		angle[0] = 0.0f;
		angle[1] = 0.0f;
		angle[2] = (float) rand() * *(float*) d3_TwoPi * *(float*) 0x5eb8f8;

		d3_BuildEulerRotationMatrix(angle, matrix);

		ux = matrix[4] * 0.0f + matrix[8] * 0.0f + matrix[0];
		uy = matrix[5] * 0.0f + matrix[9] * 0.0f + matrix[1];
		vx = matrix[0] * 0.0f + matrix[8] * 0.0f + matrix[4];
		vy = matrix[1] * 0.0f + matrix[9] * 0.0f + matrix[5];
		diagonal_x = matrix[8] * 0.0f + matrix[4] + matrix[0];
		diagonal_y = matrix[9] * 0.0f + matrix[5] + matrix[1];

		out[-8] = vx * scale + x;
		out[-7] = vy * scale + y;
		out[-6] = x;
		out[-5] = y;
		out[-4] = ux * scale + x;
		out[-3] = uy * scale + y;

		x = (float) rand() * *(float*) 0x5eb8f8;
		y = (float) rand() * *(float*) 0x5eb8f8;
		scale = (float) rand() * *(float*) 0x5ebad0 + *(float*) 0x5ebacc;

		angle[0] = 0.0f;
		angle[1] = 0.0f;
		angle[2] = (float) rand() * *(float*) d3_TwoPi * *(float*) 0x5eb8f8;

		d3_BuildEulerRotationMatrix(angle, matrix);

		ux = matrix[4] * 0.0f + matrix[8] * 0.0f + matrix[0];
		uy = matrix[5] * 0.0f + matrix[9] * 0.0f + matrix[1];
		vx = matrix[0] * 0.0f + matrix[8] * 0.0f + matrix[4];
		vy = matrix[1] * 0.0f + matrix[9] * 0.0f + matrix[5];
		diagonal_x = matrix[8] * 0.0f + matrix[4] + matrix[0];
		diagonal_y = matrix[9] * 0.0f + matrix[5] + matrix[1];

		out[0] = x;
		out[1] = y;
		out[2] = ux * scale + x;
		out[3] = uy * scale + y;
		out[4] = diagonal_x * scale + x;
		out[5] = diagonal_y * scale + y;

		x = (float) rand() * *(float*) 0x5eb8f8;
		y = (float) rand() * *(float*) 0x5eb8f8;
		scale = (float) rand() * *(float*) 0x5ebad0 + *(float*) 0x5ebacc;

		angle[0] = 0.0f;
		angle[1] = 0.0f;
		angle[2] = (float) rand() * *(float*) d3_TwoPi * *(float*) 0x5eb8f8;

		d3_BuildEulerRotationMatrix(angle, matrix);

		ux = matrix[4] * 0.0f + matrix[8] * 0.0f + matrix[0];
		uy = matrix[5] * 0.0f + matrix[9] * 0.0f + matrix[1];
		vx = matrix[0] * 0.0f + matrix[8] * 0.0f + matrix[4];
		vy = matrix[1] * 0.0f + matrix[9] * 0.0f + matrix[5];
		diagonal_x = matrix[8] * 0.0f + matrix[4] + matrix[0];
		diagonal_y = matrix[9] * 0.0f + matrix[5] + matrix[1];

		out[6] = vx * scale + x;
		out[7] = vy * scale + y;
		out[8] = diagonal_x * scale + x;
		out[9] = diagonal_y * scale + y;
		out[10] = x;
		out[11] = y;

		x = (float) rand() * *(float*) 0x5eb8f8;
		y = (float) rand() * *(float*) 0x5eb8f8;
		scale = (float) rand() * *(float*) 0x5ebad0 + *(float*) 0x5ebacc;

		angle[0] = 0.0f;
		angle[1] = 0.0f;
		angle[2] = (float) rand() * *(float*) d3_TwoPi * *(float*) 0x5eb8f8;

		d3_BuildEulerRotationMatrix(angle, matrix);

		ux = matrix[4] * 0.0f + matrix[8] * 0.0f + matrix[0];
		uy = matrix[5] * 0.0f + matrix[9] * 0.0f + matrix[1];
		vx = matrix[0] * 0.0f + matrix[8] * 0.0f + matrix[4];
		vy = matrix[1] * 0.0f + matrix[9] * 0.0f + matrix[5];
		diagonal_x = matrix[8] * 0.0f + matrix[4] + matrix[0];
		diagonal_y = matrix[9] * 0.0f + matrix[5] + matrix[1];

		out[12] = ux * scale + x;
		out[13] = uy * scale + y;
		out[14] = diagonal_x * scale + x;
		out[15] = diagonal_y * scale + y;
		out[10] = x;
		out[11] = y;

		out += 24;
	} while (--record);
}
