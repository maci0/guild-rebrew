#include "Develop/DieGildeAddOn/game/game_data.h"
extern float d3_ProjectionDist;
extern float d3_ViewportCenterY;
/* ADDRESS: GOLD 0x0045f160 */
char d3_SampleHeightmap(float* tex, float* pt, int* outx, int* outy, float* out)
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
		t10 = ((float) (*(unsigned char**) (tex + 10))[*(int*) (tex + 8) * ((y + 1) & (*(int*) (tex + 8) - 1)) + x] + 0.5f) * tex[5] + tex[1];
		fx = (pt[0] - (x * tex[4] + tex[0])) / tex[4];
		t01 = ((float) (*(unsigned char**) (tex + 10))[*(int*) (tex + 8) * y + ((x + 1) & (*(int*) (tex + 8) - 1))] + 0.5f) * tex[5] + tex[1];
		*out = (t01 - s) * fx + (t10 - s) * fy + s;
	}
	return 1;
}

void d3_TransposeMatrix4x4(float*, float*);

char d3_PickSupermapCell(float* smap, int sx, int sy, int* outX, int* outY)
{
	float* cam;
	float m[16];
	float px, py, pz;
	float nx, ny;
	float dx, dy, dz;
	float adx, adz;
	float invMax;
	float minBound, maxBound, mapSizeF;
	float stepX, stepY, stepZ;
	int mapSize;
	unsigned char* hmap;
	int ix, iz;
	float hval;

	if (smap == 0) {
		return 0;
	}
	cam = d3_ActiveCamera;
	px = (*(float*) (cam + 0x4c) - smap[0]) / smap[4];
	py = (*(float*) (cam + 0x50) - smap[1]) / smap[5];
	pz = (*(float*) (cam + 0x54) - smap[2]) / smap[6];
	nx = ((float) sx - d3_ViewportCenterX) / d3_ProjectionDist;
	ny = ((float) sy - d3_ViewportCenterY) / *(float*) 0xfc2944;
	d3_TransposeMatrix4x4((float*) (cam + 0x18c), m);
	dx = (m[0] * nx + m[4] * ny + m[8]) / smap[4];
	dy = (m[1] * nx + m[5] * ny + m[9]) / smap[5];
	dz = (m[2] * nx + m[6] * ny + m[10]) / smap[6];
	mapSize = ((int*) smap)[8];
	hmap = ((unsigned char**) smap)[10];
	adx = dx < 0.0f ? -dx : dx;
	adz = dz < 0.0f ? -dz : dz;
	if ((double) adx < 0.0001 && (double) adz < 0.0001) {
		ix = (int) px;
		iz = (int) pz;
		hval = (float) hmap[mapSize * iz + ix];
		if (py > hval) {
			return 0;
		}
		*outX = ix;
		*outY = iz;
		return 1;
	}
	invMax = (float) (1.0 / ((adx >= adz) ? (double) adx : (double) adz));
	mapSizeF = (float) mapSize;
	adx = (float) (-mapSize) * 1.75f;
	minBound = (float) (-mapSize) * 0.75f;
	stepX = invMax * dx;
	stepY = invMax * dy;
	stepZ = invMax * dz;
	maxBound = (float) mapSize * 1.75f;
	while (px >= minBound && px < maxBound && pz > adx && pz < maxBound) {
		if (px >= 0.0f && px < mapSizeF && pz >= 0.0f && pz < mapSizeF) {
			ix = (int) ((double) px + 0.5);
			iz = (int) ((double) pz + 0.5);
			hval = (float) hmap[iz * mapSize + ix];
			if (py <= hval) {
				*outX = (int) ((double) px + 0.5);
				*outY = (int) ((double) pz + 0.5);
				return 1;
			}
		}
		px += stepX;
		py += stepY;
		pz += stepZ;
	}
	return 0;
}
