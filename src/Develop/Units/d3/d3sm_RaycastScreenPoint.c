#ifdef REBREW_GOLD
#include "Develop/DieGildeAddOn/game/game_data.h"

#include <math.h>

extern float d3_ProjectionDist;
extern float d3_ViewportCenterY;
void d3_TransposeMatrix4x4(float*, float*);

extern float d3_ProjectionScaleY;

typedef struct {
	float x;
	float y;
	float z;
	float w;
} d3sm_Vec4;

/* ADDRESS: GOLDDE 0x0045f2b0 */
char d3sm_RaycastScreenPoint(float* smap, int sx, int sy, int* outX, int* outY)
{
	char* cam;
	float m[16];
	d3sm_Vec4 p;
	d3sm_Vec4 o;
	d3sm_Vec4 uv;
	float t;
	int ix;
	int iz;
	int mapSize;

	if (smap == 0) {
		return 0;
	}
	cam = (char*) d3_ActiveCamera;
	o.x = *(float*) (cam + 0x4c) - smap[0];
	o.y = *(float*) (cam + 0x50) - smap[1];
	o.z = *(float*) (cam + 0x54) - smap[2];
	o.x = o.x / smap[4];
	o.y = o.y / smap[5];
	o.z = o.z / smap[6];
	uv.x = ((float) sx - d3_ViewportCenterX) / d3_ProjectionDist;
	uv.y = ((float) sy - d3_ViewportCenterY) / d3_ProjectionScaleY;
	d3_TransposeMatrix4x4((float*) (cam + 0x18c), m);
	p.x = m[4] * uv.y + m[0] * uv.x + m[8];
	p.y = m[5] * uv.y + m[1] * uv.x + m[9];
	p.z = m[6] * uv.y + m[2] * uv.x + m[10];
	p.x = p.x / smap[4];
	p.y = p.y / smap[5];
	p.z = p.z / smap[6];
	if (fabs(p.x) < 0.0001f && fabs(p.z) < 0.0001f) {
		ix = (int) o.x;
		iz = (int) o.z;
		if (p.y > 0.0f) {
			if ((float) ((unsigned char**) smap)[10][((int*) smap)[8] * iz + ix] < o.y) {
				return 0;
			}
		}
		*outX = ix;
		*outY = iz;
		return 1;
	}
	t = 1.0f / (float) (fabs(p.x) > fabs(p.z) ? fabs(p.x) : fabs(p.z));
	p.x = p.x * t;
	p.y = p.y * t;
	p.z = p.z * t;
	mapSize = ((int*) smap)[8];
	while (o.x >= (float) -mapSize * 0.75f && o.x < (float) mapSize * 1.75f && o.z >= (float) -mapSize * 1.75f &&
		   o.z < (float) mapSize * 1.75f) {
		if (o.x >= 0.0f && o.x < (float) mapSize && o.z >= 0.0f && o.z < (float) mapSize) {
			if ((float) ((unsigned char**) smap)[10][(int) (o.z + 0.5f) * mapSize + (int) (o.x + 0.5f)] >= o.y) {
				*outX = (int) (o.x + 0.5f);
				*outY = (int) (o.z + 0.5f);
				return 1;
			}
		}
		o.x = o.x + p.x;
		o.y = o.y + p.y;
		o.z = o.z + p.z;
	}
	return 0;
}
#else
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d3/d3_camera.h"
#include "Develop/Units/d3/d3_object.h"

#include <math.h>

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
	if (fabs(p.x) < 0.0001f && fabs(p.z) < 0.0001f) {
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
#endif
