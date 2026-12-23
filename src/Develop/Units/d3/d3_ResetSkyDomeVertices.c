/* clang-format off */
#include "Develop/Units/d3/d3_object.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include <math.h>
/* clang-format on */

extern float d3_FrustumCornerRays[];
extern float g_5ebbfc;
/* ADDRESS: GOLD 0x0045d680 */
/* ADDRESS: GOLDDE 0x0045d690 */
void d3_ResetSkyDomeNormals(char* sky, char flags)
{
	int width;
	int height;
	int column;
	float x_step;
	float y_step;
	float direction[4];
	float edges[2][4];
	int row;
	float x_base;
	float y_base;
	float row_fraction;

	if (sky == 0) {
		return;
	}
	*(int*) (sky + 0xaa8) = -1;
	if (flags == 0) {
		return;
	}

	width = d3_ViewportRect[2] - d3_ViewportRect[0];
	height = d3_ViewportRect[3] - d3_ViewportRect[1];
	x_step = width * g_5ebbfc;
	y_step = height * flt_0_2;
	y_base = d3_ViewportRect[1];

	for (row = 0; row < 6; row++) {
		row_fraction = row * flt_0_2;
		d3_LerpVec3(&d3_FrustumCornerRays[12], &d3_FrustumCornerRays[4], row_fraction, edges[0]);
		d3_LerpVec3(&d3_FrustumCornerRays[8], d3_FrustumCornerRays, row_fraction, edges[1]);
		x_base = d3_ViewportRect[0];
		for (column = 0; column < 8; column++) {
			d3_LerpVec3(edges[0], edges[1], column * g_5ebbfc, direction);
			d3_NormalizeVector(direction);
			*(float*) (sky + (row * 8 + column) * 0x20) = x_base;
			*(float*) (sky + (row * 8 + column) * 0x20 + 4) = y_base;
			*(float*) (sky + 0x60c + (row * 8 + column) * 0x10) = atan2(direction[0], direction[2]);
			*(float*) (sky + (row * 8 + column) * 0x20 + 8) = 1.0f;
			*(float*) (sky + (row * 8 + column) * 0x20 + 12) = 1.0f;
			x_base += x_step;
		}
		y_base += y_step;
	}
}
