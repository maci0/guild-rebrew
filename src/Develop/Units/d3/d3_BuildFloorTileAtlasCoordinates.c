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
	float ux, uy, vx, vy;
	float* out;
	int record;

	inset = 1.0f / (float) *(unsigned int*) 0x633748;
	extent = 1.0f - inset;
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

	for (record = 0; record < 63; ++record) {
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

		out[2] = x;
		out[3] = y;
		out[0] = vx * scale + x;
		out[1] = vy * scale + y;
		out[4] = ux * scale + x;
		out[5] = uy * scale + y;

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

		out[6] = ux * scale + x;
		out[7] = uy * scale + y;
		out[8] = (ux + vx) * scale + x;
		out[9] = (uy + vy) * scale + y;
		out[10] = vx * scale + x;
		out[11] = vy * scale + y;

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

		out[12] = x;
		out[13] = y;
		out[14] = (ux + vx) * scale + x;
		out[15] = (uy + vy) * scale + y;
		out[16] = vx * scale + x;
		out[17] = vy * scale + y;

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

		out[18] = x;
		out[19] = y;
		out[20] = ux * scale + x;
		out[21] = uy * scale + y;
		out[22] = (ux + vx) * scale + x;
		out[23] = (uy + vy) * scale + y;

		out += 24;
	}
}
