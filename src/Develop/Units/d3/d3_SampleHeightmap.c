#include "Develop/DieGildeAddOn/game/game_data.h"

#include <math.h>

extern float d3_ProjectionDist;
extern float d3_ViewportCenterY;
/* ADDRESS: GOLD 0x0045f160 */
/* ADDRESS: GOLDDE 0x0045f170 */
char d3sm_3D2SuperMap(float* tex, float* pt, int* outx, int* outy, float* out)
{
	int x;
	int y;
	float s;
	float fx;
	float fy;
	float t10;
	float t01;

	if (tex == 0) {
		return 0;
	}
	x = ((pt[0] - tex[0]) / tex[4]);
	y = ((pt[2] - tex[2]) / tex[6]);
	if (x < 0 || x >= *(int*) (tex + 8) || y < 0 || y >= *(int*) (tex + 8) || outx == 0 || outy == 0) {
		return 0;
	}
	*outx = x;
	*outy = y;
	if (out != 0) {
		s = ((float) (*(unsigned char**) (tex + 10))[*(int*) (tex + 8) * y + x] + 0.5f) * tex[5] + tex[1];
		fy = (pt[2] - (y * tex[6] + tex[2])) / tex[6];
		t10 = ((float) (*(unsigned char**) (tex + 10))[*(int*) (tex + 8) * ((y + 1) & (*(int*) (tex + 8) - 1)) + x] +
			   0.5f) *
				  tex[5] +
			  tex[1];
		fx = (pt[0] - (x * tex[4] + tex[0])) / tex[4];
		t01 = ((float) (*(unsigned char**) (tex + 10))[*(int*) (tex + 8) * y + ((x + 1) & (*(int*) (tex + 8) - 1))] +
			   0.5f) *
				  tex[5] +
			  tex[1];
		*out = (t01 - s) * fx + (t10 - s) * fy + s;
	}
	return 1;
}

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
