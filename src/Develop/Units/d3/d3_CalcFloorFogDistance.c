/* Quad/frustum clipping test against the basis matrix at camRot and the five
 * stored planes (d3_FrustumCornerRays), returning the nearest
 * positive crossing. */

#include "Develop/DieGildeAddOn/game/game_data.h"

#include <math.h>
extern float flt_1;
extern float d3_FrustumCornerRays[];

#define MIN(a, b) ((a) < (b) ? (a) : (b))

#if defined(REBREW_GOLD)
/* ADDRESS: GOLD 0x00446990 */
/* ADDRESS: GOLDDE 0x00446990 */
float d3_CalcFloorFogDistance(float* floor, float* camPos, float* camRot)
{
	float* tp;
	float t[4];
	float u[4];
	float c0;
	float c1;
	float c2;
	float plane_basis_x;
	float plane_basis_y;
	float plane_basis_z;
	float k;
	float d;
	float cross_t;
	float mn;
	float best;
	float plane[4][4];
	int i;
	int j;

	u[0] = floor[36] - camPos[0];
	u[1] = floor[37] - camPos[1];
	u[2] = floor[38] - camPos[2];
	t[0] = u[0] * camRot[0] + u[2] * camRot[8] + u[1] * camRot[4];
	t[1] = u[0] * camRot[1] + u[2] * camRot[9] + u[1] * camRot[5];
	t[2] = u[2] * camRot[10] + u[1] * camRot[6] + u[0] * camRot[2];

	u[0] = 0.0f;
	u[1] = 0.0f;
	u[2] = -1.0f;
	plane[0][0] = u[0] * camRot[0] + u[2] * camRot[8] + u[1] * camRot[4];
	plane[0][1] = u[0] * camRot[1] + u[2] * camRot[9] + u[1] * camRot[5];
	plane[0][2] = u[2] * camRot[10] + u[1] * camRot[6] + u[0] * camRot[2];
	plane[0][3] = plane[0][2] * t[2] + plane[0][1] * t[1] + plane[0][0] * t[0];

	u[0] = 1.0f;
	u[1] = 0.0f;
	u[2] = 0.0f;
	plane[1][0] = u[0] * camRot[0] + u[2] * camRot[8] + u[1] * camRot[4];
	plane[1][1] = u[0] * camRot[1] + u[2] * camRot[9] + u[1] * camRot[5];
	plane[1][2] = u[2] * camRot[10] + u[1] * camRot[6] + u[0] * camRot[2];
	plane[1][3] = plane[1][2] * t[2] + plane[1][1] * t[1] + plane[1][0] * t[0];

	k = (*(int*) floor - 4);
	u[0] = k * floor[40] + floor[36];
	u[1] = k * floor[41] + floor[37];
	u[2] = k * floor[42] + floor[38];
	u[0] += k * floor[44];
	u[1] += k * floor[45];
	u[2] += k * floor[46];
	u[0] -= camPos[0];
	u[1] -= camPos[1];
	u[2] -= camPos[2];
	t[0] = u[0] * camRot[0] + u[2] * camRot[8] + u[1] * camRot[4];
	t[1] = u[0] * camRot[1] + u[2] * camRot[9] + u[1] * camRot[5];
	t[2] = u[2] * camRot[10] + u[1] * camRot[6] + u[0] * camRot[2];

	u[0] = -1.0f;
	u[1] = 0.0f;
	u[2] = 0.0f;
	plane[2][0] = u[0] * camRot[0] + u[2] * camRot[8] + u[1] * camRot[4];
	plane[2][1] = u[0] * camRot[1] + u[2] * camRot[9] + u[1] * camRot[5];
	plane[2][2] = u[2] * camRot[10] + u[1] * camRot[6] + u[0] * camRot[2];
	plane[2][3] = plane[2][2] * t[2] + plane[2][1] * t[1] + plane[2][0] * t[0];

	u[0] = 0.0f;
	u[1] = 0.0f;
	u[2] = 1.0f;
	plane[3][0] = u[0] * camRot[0] + u[2] * camRot[8] + u[1] * camRot[4];
	plane[3][1] = u[0] * camRot[1] + u[2] * camRot[9] + u[1] * camRot[5];
	plane[3][2] = u[2] * camRot[10] + u[1] * camRot[6] + u[0] * camRot[2];
	plane[3][3] = plane[3][2] * t[2] + plane[3][1] * t[1] + plane[3][0] * t[0];

	mn = MIN(plane[0][3], MIN(plane[1][3], MIN(plane[2][3], plane[3][3])));
	best = 1e10;
	tp = (float*) d3_FrustumCornerRays;
	for (j = 0; j < 5; j++) {
		for (i = 0; i < 4; i++) {
			d = plane[i][0];
			d = d * tp[0] + plane[i][2] * tp[2] + tp[1] * plane[i][1];
			if (d < -1e-7f || d > 1e-7f) {
				cross_t = plane[i][3] / d;
				if (cross_t > 0.0f) {
					if (cross_t > mn) {
						if (cross_t < best) {
							best = cross_t;
						}
					}
				}
			}
		}
		tp += 4;
	}
	if (best == 1e10) {
		return fabs(mn);
	}
	return best;
}
#else
/* The native body multiplies by the pool literal 1.0f at 0x6628a0 as a memory
 * operand, so it is read through its address; a source-level 1.0f multiply is
 * folded away by this compiler. The 0.0f, 1e-7f and 1e10 constants are plain
 * literals. */

/* ADDRESS: GOLDTL 0x004424c0 */
/* ADDRESS: GOLDDETL 0x0043a910 */
float d3_CalcFloorFogDistance(float* floor, float* camPos, float* camRot)
{
	float* tp;
	float t[4];
	float u[4];
	float c0;
	float c1;
	float c2;
	float plane_basis_x;
	float plane_basis_y;
	float plane_basis_z;
	float k;
	float d;
	float cross_t;
	float mn;
	float best;
	float plane[4][4];
	int i;
	int j;

	u[0] = floor[20] - camPos[0];
	u[1] = floor[21] - camPos[1];
	u[2] = floor[22] - camPos[2];
	t[0] = u[0] * camRot[0] + u[2] * camRot[8] + u[1] * camRot[4];
	t[1] = u[0] * camRot[1] + u[2] * camRot[9] + u[1] * camRot[5];
	t[2] = u[2] * camRot[10] + u[1] * camRot[6] + u[0] * camRot[2];
	u[0] = 0.0f;
	u[1] = 0.0f;
	u[2] = -1.0f;
	plane[0][0] = u[0] * camRot[0] + u[2] * camRot[8] + u[1] * camRot[4];
	plane[0][1] = u[0] * camRot[1] + u[2] * camRot[9] + u[1] * camRot[5];
	plane[0][2] = u[0] * camRot[2] + u[2] * camRot[10] + u[1] * camRot[6];
	plane[0][3] = plane[0][2] * t[2] + plane[0][1] * t[1] + plane[0][0] * t[0];
	u[0] = 1.0f;
	u[1] = 0.0f;
	u[2] = 0.0f;
	plane[1][0] = u[2] * camRot[8] + u[1] * camRot[4] + u[0] * camRot[0];
	plane[1][1] = u[2] * camRot[9] + u[1] * camRot[5] + u[0] * camRot[1];
	plane[1][2] = u[2] * camRot[10] + u[1] * camRot[6] + u[0] * camRot[2];
	plane[1][3] = plane[1][2] * t[2] + plane[1][1] * t[1] + plane[1][0] * t[0];
	k = (*(int*) floor - 4);
	u[0] = k * floor[24] + floor[20];
	u[1] = k * floor[25] + floor[21];
	u[2] = k * floor[26] + floor[22];
	u[0] += k * floor[28];
	u[1] += k * floor[29];
	u[2] += k * floor[30];
	u[0] -= camPos[0];
	u[1] -= camPos[1];
	u[2] -= camPos[2];
	t[0] = u[0] * camRot[0] + u[2] * camRot[8] + u[1] * camRot[4];
	t[1] = u[0] * camRot[1] + u[2] * camRot[9] + u[1] * camRot[5];
	t[2] = u[2] * camRot[10] + u[1] * camRot[6] + u[0] * camRot[2];
	u[0] = -1.0f;
	u[1] = 0.0f;
	u[2] = 0.0f;
	plane[2][0] = u[2] * camRot[8] + u[1] * camRot[4] + u[0] * camRot[0];
	plane[2][1] = u[2] * camRot[9] + u[1] * camRot[5] + u[0] * camRot[1];
	plane[2][2] = u[2] * camRot[10] + u[1] * camRot[6] + u[0] * camRot[2];
	plane[2][3] = plane[2][2] * t[2] + plane[2][1] * t[1] + plane[2][0] * t[0];
	u[0] = 0.0f;
	u[1] = 0.0f;
	u[2] = 1.0f;
	plane[3][0] = u[0] * camRot[0] + u[1] * camRot[4] + u[2] * camRot[8];
	plane[3][1] = u[0] * camRot[1] + u[1] * camRot[5] + u[2] * camRot[9];
	plane[3][2] = u[0] * camRot[2] + u[1] * camRot[6] + u[2] * camRot[10];
	plane[3][3] = plane[3][2] * t[2] + plane[3][1] * t[1] + plane[3][0] * t[0];
	mn = MIN(plane[0][3], MIN(plane[1][3], MIN(plane[2][3], plane[3][3])));
	best = 1e10;
	tp = d3_FrustumCornerRays;
	for (j = 0; j < 5; j++) {
		for (i = 0; i < 4; i++) {
			d = plane[i][0];
			d = d * tp[0] + plane[i][1] * tp[1] + plane[i][2] * tp[2];
			if (d < -1e-7f || d > 1e-7f) {
				cross_t = plane[i][3] / d;
				if (cross_t > 0.0f) {
					if (cross_t > mn) {
						if (cross_t < best) {
							best = cross_t;
						}
					}
				}
			}
		}
		tp += 4;
	}
	if (best == 1e10) {
		return fabs(mn);
	}
	return best;
}
/* Layout scaffolding: shifts the next source object to its reference
 * VA. 0x90 filler, not reconstruction. Layout filler only. */
#pragma data_seg(".text")
#endif
