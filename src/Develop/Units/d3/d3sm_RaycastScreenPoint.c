#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d3/d3_camera.h"
#include "Develop/Units/d3/d3_object.h"

#include <math.h>

extern float flt_0_0;
extern double dbl_0_0001f;

float* __stdcall D3DXMatrixTranspose(float* out, const float* in);

typedef struct {
	float x;
	float y;
	float z;
	float w;
} d3sm_Vec4;
/* ADDRESS: GOLDTL 0x0045bad0 */
/* ADDRESS: GOLDDETL 0x00450b90 */
char d3sm_RaycastScreenPoint(char* e, int gx, int gy, int* ox, int* oy)
{
	float m[16];
	d3sm_Vec4 p;
	d3sm_Vec4 o;
	d3sm_Vec4 uv;
	float t;
	int ix;
	int iz;
	int iw;
	int cell;

	if (e == 0) {
		return 0;
	}
	o.x = *(float*) (d3_ActiveCamera + 0x4c) - *(float*) (e + 0);
	o.y = *(float*) (d3_ActiveCamera + 0x50) - *(float*) (e + 4);
	o.z = *(float*) (d3_ActiveCamera + 0x54) - *(float*) (e + 8);
	o.x = o.x / *(float*) (e + 0x10);
	o.y = o.y / *(float*) (e + 0x14);
	o.z = o.z / *(float*) (e + 0x18);
	uv.x = ((float) gx - d3_ViewportCenterX) / d3_ProjectionDist;
	uv.y = ((float) gy - d3_ViewportCenterY) / d3_ProjectionScaleY;
	D3DXMatrixTranspose(m, (float*) (d3_ActiveCamera + 0x18c));
	p.x = m[4] * uv.y + m[0] * uv.x + m[8];
	p.y = m[5] * uv.y + m[1] * uv.x + m[9];
	p.z = m[6] * uv.y + m[2] * uv.x + m[10];
	p.x = p.x / *(float*) (e + 0x10);
	p.y = p.y / *(float*) (e + 0x14);
	p.z = p.z / *(float*) (e + 0x18);
	if (fabs(p.x) < dbl_0_0001f && fabs(p.z) < dbl_0_0001f) {
		ix = (int) o.x;
		iz = (int) o.z;
		if (p.y > flt_0_0) {
			cell = *(unsigned char*) (*(int*) (e + 0x28) + *(int*) (e + 0x20) * iz + ix);
			if ((float) cell < o.y) {
				return 0;
			}
		}
		*ox = ix;
		*oy = iz;
		return 1;
	}
	t = 1.0f / (float) (fabs(p.x) > fabs(p.z) ? fabs(p.x) : fabs(p.z));
	p.x = p.x * t;
	p.y = p.y * t;
	p.z = p.z * t;
	if (!(o.x >= flt_0_0)) {
		return 0;
	}
	iw = *(int*) (e + 0x20);
	t = (float) iw;
	do {
		if (!(o.x < t)) {
			return 0;
		}
		if (!(o.z >= flt_0_0)) {
			return 0;
		}
		if (!(o.z < t)) {
			return 0;
		}
		iz = (int) o.z;
		cell = *(unsigned char*) (*(int*) (e + 0x28) + iw * iz + (int) o.x);
		if ((float) cell >= o.y) {
			*ox = (int) o.x;
			*oy = (int) o.z;
			return 1;
		}
		o.x = o.x + p.x;
		o.y = o.y + p.y;
		o.z = o.z + p.z;
	} while (o.x >= flt_0_0);
	return 0;
}
