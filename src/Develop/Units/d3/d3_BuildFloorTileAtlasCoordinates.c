#include "Develop/Units/d3/d3_object.h"
#include <stdlib.h>
extern char d3_TwoPi[];
extern float flt_1;

/* Inferred: one inset base record followed by 63 randomized coordinate records. */
/* ADDRESS: GOLD 0x0043f300 */
void d3_BuildFloorTileAtlasCoordinates(float* output)
{
	float inset, extent;
	float x, y, scale;
	float angle[3], matrix[16];
	float* out;
	int record;

	inset = flt_1 / (float) *(unsigned int*) 0x633748;
	extent = flt_1 - inset;
	extent = extent - inset;
	out = output;
	out[0] = inset;
	out[1] = extent + inset;
	out[2] = inset;
	out[3] = inset;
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

		out[-8] = (matrix[8] * 0.0f + matrix[0] * 0.0f + matrix[4]) * scale + x;
		out[-7] = (matrix[9] * 0.0f + matrix[1] * 0.0f + matrix[5]) * scale + y;
		out[-6] = x;
		out[-5] = y;
		out[-4] = (matrix[4] * 0.0f + matrix[8] * 0.0f + matrix[0]) * scale + x;
		out[-3] = (matrix[5] * 0.0f + matrix[9] * 0.0f + matrix[1]) * scale + y;

		x = (float) rand() * *(float*) 0x5eb8f8;
		y = (float) rand() * *(float*) 0x5eb8f8;
		scale = (float) rand() * *(float*) 0x5ebad0 + *(float*) 0x5ebacc;

		angle[0] = 0.0f;
		angle[1] = 0.0f;
		angle[2] = (float) rand() * *(float*) d3_TwoPi * *(float*) 0x5eb8f8;

		d3_BuildEulerRotationMatrix(angle, matrix);

		out[-2] = (matrix[4] * 0.0f + matrix[8] * 0.0f + matrix[0]) * scale + x;
		out[-1] = (matrix[5] * 0.0f + matrix[9] * 0.0f + matrix[1]) * scale + y;
		out[0] = (matrix[8] * 0.0f + matrix[4] + matrix[0]) * scale + x;
		out[1] = (matrix[9] * 0.0f + matrix[5] + matrix[1]) * scale + y;
		out[2] = (matrix[8] * 0.0f + matrix[0] * 0.0f + matrix[4]) * scale + x;
		out[3] = (matrix[9] * 0.0f + matrix[1] * 0.0f + matrix[5]) * scale + y;

		x = (float) rand() * *(float*) 0x5eb8f8;
		y = (float) rand() * *(float*) 0x5eb8f8;
		scale = (float) rand() * *(float*) 0x5ebad0 + *(float*) 0x5ebacc;

		angle[0] = 0.0f;
		angle[1] = 0.0f;
		angle[2] = (float) rand() * *(float*) d3_TwoPi * *(float*) 0x5eb8f8;

		d3_BuildEulerRotationMatrix(angle, matrix);

		out[4] = x;
		out[5] = y;
		out[6] = (matrix[8] * 0.0f + matrix[4] + matrix[0]) * scale + x;
		out[7] = (matrix[9] * 0.0f + matrix[5] + matrix[1]) * scale + y;
		out[8] = (matrix[8] * 0.0f + matrix[0] * 0.0f + matrix[4]) * scale + x;
		out[9] = (matrix[9] * 0.0f + matrix[1] * 0.0f + matrix[5]) * scale + y;

		x = (float) rand() * *(float*) 0x5eb8f8;
		y = (float) rand() * *(float*) 0x5eb8f8;
		scale = (float) rand() * *(float*) 0x5ebad0 + *(float*) 0x5ebacc;

		angle[0] = 0.0f;
		angle[1] = 0.0f;
		angle[2] = (float) rand() * *(float*) d3_TwoPi * *(float*) 0x5eb8f8;

		d3_BuildEulerRotationMatrix(angle, matrix);

		out[10] = x;
		out[11] = y;
		out[12] = (matrix[4] * 0.0f + matrix[8] * 0.0f + matrix[0]) * scale + x;
		out[13] = (matrix[5] * 0.0f + matrix[9] * 0.0f + matrix[1]) * scale + y;
		out[14] = (matrix[8] * 0.0f + matrix[4] + matrix[0]) * scale + x;
		out[15] = (matrix[9] * 0.0f + matrix[5] + matrix[1]) * scale + y;

		out += 24;
	} while (--record);
}
