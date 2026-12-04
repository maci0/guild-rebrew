#include "Develop/Units/d3/d3_object.h"
#include <math.h>

/* shortcut: native views remain until Gold storage ownership is bound. */
#define d3_SKY_VIEWPORT ((int*) 0xfc2930)
#define d3_SKY_CORNER_RAYS ((float (*)[4]) 0xfc2960)

void d3_ResetSkyDomeVertices(char* sky, char flags)
{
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
	dome_samples = (float (*)[4]) (sky + 0x600);
	vertices = (float (*)[8]) sky;
	screen_y = d3_SKY_VIEWPORT[1];
	for (row = 0; row < 6; row++) {
		row_fraction = (float) row * 0.2f;
		d3_LerpVec3(d3_SKY_CORNER_RAYS[3], d3_SKY_CORNER_RAYS[1], row_fraction, edges[0]);
		d3_LerpVec3(d3_SKY_CORNER_RAYS[2], d3_SKY_CORNER_RAYS[0], row_fraction, edges[1]);
		screen_x = d3_SKY_VIEWPORT[0];
		for (column = 0; column < 8; column++) {
			d3_LerpVec3(edges[0], edges[1], (float) column * 0.14285715f, direction);
			d3_NormalizeVector(direction);
			sample = row * 8 + column;
			vertices[sample][0] = screen_x;
			vertices[sample][1] = screen_y;
			vertices[sample][2] = 1.0f;
			vertices[sample][3] = 1.0f;
			dome_samples[sample][3] = atan2(direction[0], direction[2]);
			screen_x += column_step;
		}
		screen_y += row_step;
	}
}
