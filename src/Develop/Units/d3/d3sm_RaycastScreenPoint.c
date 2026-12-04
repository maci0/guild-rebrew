#include "Develop/Units/d3/d3_object.h"
#include <math.h>

extern char* d3_ActiveCamera;
#include "Develop/DieGildeAddOn/game/game_data.h"
extern float flt_0_0;
extern double dbl_0_0001f;

float* __stdcall D3DXMatrixTranspose(float* out, const float* in);

/* Projects the screen point into map space and steps along the ray until a
 * map cell (x, z) is at least as high as the ray's y. */
/* ADDRESS: GOLDTL 0x0045bad0 */
/* ADDRESS: GOLDDE 0x00450b90 */
char __cdecl d3sm_RaycastScreenPoint(char* e, int gx, int gy, int* ox, int* oy)
{
	float m[16];
	float u;
	float v;
	float o[3];
	float px;
	float py;
	float pz;
	float t;
	float lim;
	int ix;
	int iz;
	int iw;

	if (e == 0) {
		return 0;
	}
	o[0] = *(float*) (d3_ActiveCamera + 0x4c) - *(float*) (e + 0);
	o[1] = *(float*) (d3_ActiveCamera + 0x50) - *(float*) (e + 4);
	o[2] = *(float*) (d3_ActiveCamera + 0x54) - *(float*) (e + 8);
	o[0] = o[0] / *(float*) (e + 0x10);
	o[1] = o[1] / *(float*) (e + 0x14);
	o[2] = o[2] / *(float*) (e + 0x18);
	u = ((float) gx - d3_ViewportCenterX) / d3_ProjectionDist;
	v = ((float) gy - d3_ViewportCenterY) / d3_ProjectionScaleY;
	D3DXMatrixTranspose(m, (float*) (d3_ActiveCamera + 0x18c));
	px = m[4] * v + m[0] * u + m[8];
	py = m[5] * v + m[1] * u + m[9];
	pz = m[6] * v + m[2] * u + m[10];
	px = px / *(float*) (e + 0x10);
	py = py / *(float*) (e + 0x14);
	pz = pz / *(float*) (e + 0x18);
	if (fabs(px) < dbl_0_0001f && fabs(pz) < dbl_0_0001f) {
		ix = o[0];
		iz = o[2];
		if (py > flt_0_0) {
			if ((float) *(unsigned char*) (*(int*) (e + 0x28) + *(int*) (e + 0x20) * iz + ix) < o[1]) {
				return 0;
			}
		}
		*ox = ix;
		*oy = iz;
		return 1;
	}
	t = flt_1_0 / (fabs(px) > fabs(pz) ? fabs(px) : fabs(pz));
	px = px * t;
	py = py * t;
	pz = pz * t;
	if (!(o[0] >= flt_0_0)) {
		return 0;
	}
	iw = *(int*) (e + 0x20);
	lim = iw;
	do {
		if (!(o[0] < lim)) {
			return 0;
		}
		if (!(o[2] >= flt_0_0)) {
			return 0;
		}
		if (!(o[2] < lim)) {
			return 0;
		}
		if ((float) *(unsigned char*) (*(int*) (e + 0x28) + (int) o[2] * iw + (int) o[0]) >= o[1]) {
			*ox = o[0];
			*oy = o[2];
			return 1;
		}
		o[0] = o[0] + px;
		o[1] = o[1] + py;
		o[2] = o[2] + pz;
	} while (o[0] >= flt_0_0);
	return 0;
}
