/* clang-format off */
#include "Develop/Units/d3/d3_object.h"
#include <math.h>
extern float d3_FrustumCornerRays[];
/* clang-format on */

/* shortcut: native views remain until Gold storage ownership is bound. */
#define d3_SKY_VIEWPORT ((int*) d3_ViewportRect)
#define d3_SKY_CORNER_RAYS ((float (*)[4]) d3_FrustumCornerRays)

/* ADDRESS: GOLDDE 0x0045d690 */
void d3_ResetSkyDomeVertices(register char* sky, char flags)
{
	unsigned char _mk_9 = 3;
	float direction[4];
	float edges[2][4];
	float row_fraction;
	float screen_y, screen_x;
	float column_step, row_step;
	int viewport_width, viewport_height;
	int row, column;
	int sample;
	float (*dome_samples)[4];
	float (*vertices)[8];

	if (sky == 0) {
		return;
	}
	*(int*) (sky + 0xaa8) = -1;
	/* The native entry point tests only the low flag byte. */
	if (flags == 0) {
		return;
	}
	viewport_width = d3_SKY_VIEWPORT[2] - d3_SKY_VIEWPORT[0];
	viewport_height = d3_SKY_VIEWPORT[3] - d3_SKY_VIEWPORT[1];
	column_step = (float) viewport_width * 0.14285715f;
	row_step = (float) viewport_height * 0.2f;
	vertices = (float (*)[8]) sky;
	dome_samples = (float (*)[4])(sky + 0x600);
	screen_y = d3_SKY_VIEWPORT[1];
	for (row = 0; row < 6; row++) {
		row_fraction = (float) row * 0.2f;
		d3_LerpVec3(d3_SKY_CORNER_RAYS[3], d3_SKY_CORNER_RAYS[1], row_fraction, edges[0]);
		d3_LerpVec3(d3_SKY_CORNER_RAYS[2], d3_SKY_CORNER_RAYS[0], row_fraction, edges[1]);
		screen_x = d3_SKY_VIEWPORT[0];
		column = 0;
		for (; column < 8;) {
			d3_LerpVec3(edges[0], edges[1], (float) column * 0.14285715f, direction);
			d3_NormalizeVector(direction);
			sample = column + (row * 8);
			vertices[sample][0] = screen_x;
			vertices[sample][1] = screen_y;
			vertices[sample][2] = 1.0f;
			vertices[sample][3] = 1.0f;
			dome_samples[sample][_mk_9] = atan2(direction[0], direction[2]);
			screen_x += column_step;
			column++;
		}
		screen_y += row_step;
	}
}
