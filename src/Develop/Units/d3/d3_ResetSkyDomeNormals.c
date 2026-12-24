#ifdef REBREW_GOLD
/* clang-format off */
#include "Develop/Units/d3/d3_object.h"
#include <math.h>
/* clang-format on */

extern float d3_FrustumCornerRays[];

#define d3_SKY_VIEWPORT ((int*) d3_ViewportRect)

typedef struct D3_SKY_DOME {
	float vertices[6 * 8][8]; /* x, y, z, rhw */
	float samples[6 * 8][4];  /* [3]: direction of the vertex */
	char unknown_900[0x1a8];
	int last_index;
} D3_SKY_DOME;

/* ADDRESS: GOLDDE 0x0045d690 */
void d3_ResetSkyDomeNormals(char* sky, char flags)
{
	D3_SKY_DOME* dome;
	float direction[4];
	float edges[2][4];
	float row_fraction;
	float screen_y, screen_x;
	float column_step, row_step;
	int viewport_width, viewport_height;
	int row, column;

	dome = (D3_SKY_DOME*) sky;
	if (dome == 0) {
		return;
	}
	dome->last_index = -1;
	if (flags == 0) {
		return;
	}
	viewport_width = d3_SKY_VIEWPORT[2] - d3_SKY_VIEWPORT[0];
	viewport_height = d3_SKY_VIEWPORT[3] - d3_SKY_VIEWPORT[1];
	column_step = (float) viewport_width * 0.14285715f;
	row_step = (float) viewport_height * 0.2f;
	screen_y = d3_SKY_VIEWPORT[1];
	for (row = 0; row < 6; row++) {
		row_fraction = (float) row * 0.2f;
		d3_LerpVec3(&d3_FrustumCornerRays[12], &d3_FrustumCornerRays[4], row_fraction, edges[0]);
		d3_LerpVec3(&d3_FrustumCornerRays[8], d3_FrustumCornerRays, row_fraction, edges[1]);
		screen_x = d3_SKY_VIEWPORT[0];
		for (column = 0; column < 8; column++) {
			d3_LerpVec3(edges[0], edges[1], (float) column * 0.14285715f, direction);
			d3_NormalizeVector(direction);
			dome->samples[row * 8 + column][3] = atan2(direction[0], direction[2]);
			dome->vertices[row * 8 + column][0] = screen_x;
			dome->vertices[row * 8 + column][1] = screen_y;
			dome->vertices[row * 8 + column][2] = 1.0f;
			dome->vertices[row * 8 + column][3] = 1.0f;
			screen_x += column_step;
		}
		screen_y += row_step;
	}
}
#else
/* clang-format off */
#include "Develop/Units/d3/d3_object.h"
#include <math.h>
/* clang-format on */

extern float d3_FrustumCornerRays[];

/* ADDRESS: GOLDDETL 0x0044eed0 */
void d3_ResetSkyDomeNormals(char* sky, char flags)
{
	float direction[4];
	float edges[2][4];
	float row_fraction;
	int row;
	int column;

	if (sky == 0) {
		return;
	}
	*(int*) (sky + 0xc) = -1;
	if (flags == 0) {
		return;
	}
	for (row = 0; row < 6; row++) {
		row_fraction = row * 0.2f;
		d3_LerpVec3(&d3_FrustumCornerRays[12], &d3_FrustumCornerRays[4], row_fraction, edges[0]);
		d3_LerpVec3(&d3_FrustumCornerRays[8], d3_FrustumCornerRays, row_fraction, edges[1]);
		for (column = 0; column < 8; column++) {
			d3_LerpVec3(edges[0], edges[1], column * 0.14285715f, direction);
			d3_NormalizeVector(direction);
			*(float*) (sky + 0x9c + (row * 8 + column) * 0x10) = atan2(direction[0], direction[2]);
		}
	}
}
#endif
