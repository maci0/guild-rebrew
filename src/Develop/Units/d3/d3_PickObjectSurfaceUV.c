/* clang-format off */
#include "Develop/Units/d3/d3_object.h"
#include <math.h>
/* clang-format on */

extern int d3_ScreenWidth;
extern int d3_ScreenHeight;
/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */

extern void d3_VisitSceneObjects(int, int, int, void*, void*);
extern int d3_CollectObjectScreenCorners(int, int*);

typedef struct {
	int x;
	int y;
} pick_point;

typedef struct {
	int obj;
	float pos[4][4];
	float uv[4][2];
	pick_point edge[4];
	unsigned char found;
} pick_ctx;

typedef struct {
	float w1;
	float w2;
	float t1;
	float e1x;
	float e1y;
	float e1z;
	float e2x;
	float e2y;
	float e2z;
	float qx;
	float qy;
	float min[2];
	int ic;
	int ib;
	int ia;
	float dx;
	float dy;
	float dz;
	float ay;
	pick_ctx ctx;
} pick_frame;

/* ADDRESS: GOLDTL 0x00444860 */
/* ADDRESS: GOLDDETL 0x0043c5f0 */
unsigned char d3_PickObjectSurfaceUV(float x, float y, int obj, int index, float* outx, float* outy)
{
	pick_frame fr;
	float ax;
	float ay;
	float az;
	float qx;
	float qy;
	float mn0;
	float mn1;
	float sum;
	float diff;
	float n1;
	float n2;
	float n3;
	float den;
	float t;
	float r;
	float r2;
	float qz;
	int i;
	int j;
	int id;
	float fx;
	float fy;

	if (!index) {
		return 0;
	}
	fr.ctx.obj = index;
	fr.ctx.edge[0].x = d3_ScreenWidth - 1;
	fr.ctx.edge[2].x = d3_ScreenWidth - 1;
	fr.ctx.edge[1].x = 0;
	fr.ctx.edge[3].x = 0;
	fr.ctx.edge[0].y = d3_ScreenHeight - 1;
	fr.ctx.edge[1].y = d3_ScreenHeight - 1;
	fr.ctx.edge[2].y = 0;
	fr.ctx.edge[3].y = 0;
	fr.ctx.found = 0;
	d3_VisitSceneObjects(d3_ActiveScene, obj, 0x40, d3_CollectObjectScreenCorners, &fr.ctx);
	if (!fr.ctx.found) {
		return 0;
	}

	mn0 = 1.0e10f;
	mn1 = mn0;
	for (i = 0; i < 4; i++) {
		if (mn0 > fr.ctx.uv[i][0]) {
			mn0 = fr.ctx.uv[i][0];
		}
		if (mn1 > fr.ctx.uv[i][1]) {
			mn1 = fr.ctx.uv[i][1];
		}
	}
	fr.min[0] = mn0;
	fr.min[1] = mn1;
	for (i = 0; i < 4; i++) {
		for (j = 0; j < 2; j++) {
			fr.ctx.uv[i][j] -= fr.min[j];
		}
		fr.ctx.uv[i][1] = 1.0f - fr.ctx.uv[i][1];
	}

	fr.ia = fr.ib = fr.ic = -1;
	fr.w1 = 1.0e10f;
	fr.w2 = -1.0e10f;
	fr.t1 = -1.0e10f;
	for (i = 0; i < 4; i++) {
		fy = fabs(fr.ctx.uv[i][1]);
		fx = fabs(fr.ctx.uv[i][0]);
		diff = fy - fx;
		if (diff > fr.t1) {
			fr.t1 = diff;
			fr.ia = i;
		}
		sum = fx + fy;
		if (sum > fr.w2) {
			fr.w2 = sum;
			fr.ib = i;
		}
		if (fr.w1 > sum) {
			fr.w1 = sum;
			fr.ic = i;
		}
	}
	if (fr.ia == -1 || fr.ib == -1 || fr.ic == -1) {
		return 0;
	}
	if (fr.ia == fr.ib || fr.ia == fr.ic || fr.ib == fr.ic) {
		return 0;
	}
	for (id = 0; id == fr.ib || id == fr.ia || id == fr.ic; id++)
		;

	ax = fr.ctx.pos[fr.ia][0];
	ay = fr.ctx.pos[fr.ia][1];
	az = fr.ctx.pos[fr.ia][2];
	fr.e1x = ax - fr.ctx.pos[fr.ib][0];
	fr.e1y = ay - fr.ctx.pos[fr.ib][1];
	fr.e1z = az - fr.ctx.pos[fr.ib][2];
	fr.e2x = ax - fr.ctx.pos[fr.ic][0];
	fr.e2y = ay - fr.ctx.pos[fr.ic][1];
	fr.e2z = az - fr.ctx.pos[fr.ic][2];
	n1 = fr.e2z * fr.e1y - fr.e2y * fr.e1z;
	n2 = fr.e2x * fr.e1z - fr.e2z * fr.e1x;
	fr.t1 = fr.e2y * fr.e1x;
	fr.w1 = fr.e2x * fr.e1y;
	n3 = fr.t1 - fr.w1;
	fr.dx = x - d3_ViewportCenterX;
	fr.dy = -(y - d3_ViewportCenterY);
	fr.dz = d3_ProjectionDist;
	den = fr.dz * n3 + fr.dy * n2 + fr.dx * n1;
	if (!(fabs(den) > 1e-7)) {
		return 0;
	}
	t = n1 * ax;
	t = t + n2 * ay;
	t = t + n3 * az;
	t = t + (n1 + n2 + n3) * 0.0f;
	t = t / den;
	qx = ax - t * fr.dx;
	qy = ay - t * fr.dy;
	qz = az - t * fr.dz;
	r = (qx * fr.e1y - qy * fr.e1x) / (fr.e2x * fr.e1y - fr.e2y * fr.e1x);
	qx = qx + r * -fr.e2x;
	qy = qy + r * -fr.e2y;
	qz = qz + r * -fr.e2z;
	r2 = (qx / fr.e1x + qy / fr.e1y + qz / fr.e1z) * (1.0f / 3.0f);
	if (r2 + r > 1.0) {
		ax = fr.ctx.pos[id][0];
		ay = fr.ctx.pos[id][1];
		az = fr.ctx.pos[id][2];
		fr.e1x = ax - fr.ctx.pos[fr.ib][0];
		fr.e1y = ay - fr.ctx.pos[fr.ib][1];
		fr.e1z = az - fr.ctx.pos[fr.ib][2];
		fr.e2x = ax - fr.ctx.pos[fr.ic][0];
		fr.e2y = ay - fr.ctx.pos[fr.ic][1];
		fr.e2z = az - fr.ctx.pos[fr.ic][2];
		n1 = fr.e2z * fr.e1y - fr.e2y * fr.e1z;
		n2 = fr.e2x * fr.e1z - fr.e2z * fr.e1x;
		fr.t1 = fr.e2y * fr.e1x;
		fr.w1 = fr.e2x * fr.e1y;
		n3 = fr.t1 - fr.w1;
		den = fr.dz * n3 + fr.dy * n2 + fr.dx * n1;
		if (!(fabs(den) > 1e-7)) {
			return 0;
		}
		t = n1 * ax;
		t = t + n2 * ay;
		t = t + n3 * az;
		t = t + (n1 + n2 + n3) * 0.0f;
		t = t / den;
		qx = ax - t * fr.dx;
		qy = ay - t * fr.dy;
		qz = az - t * fr.dz;
		r = (qx * fr.e1y - qy * fr.e1x) / (fr.e2x * fr.e1y - fr.e2y * fr.e1x);
		qx = qx + r * -fr.e2x;
		qy = qy + r * -fr.e2y;
		qz = qz + r * -fr.e2z;
		r2 = (qx / fr.e1x + qy / fr.e1y + qz / fr.e1z) * (1.0f / 3.0f);
		if (!(r2 >= 0.0f)) {
			return 0;
		}
		if (!(r2 <= 1.0f)) {
			return 0;
		}
		if (!(r >= 0.0f)) {
			return 0;
		}
		if (!(r <= 1.0f)) {
			return 0;
		}
		*outx = (fabs(fr.ctx.uv[fr.ib][0]) - fabs(fr.ctx.uv[fr.ia][0])) * (1.0f - r2) + fabs(fr.ctx.uv[fr.ia][0]);
		*outy =
			1.0 - ((fabs(fr.ctx.uv[fr.ic][1]) - fabs(fr.ctx.uv[fr.ia][1])) * (1.0f - r) + fabs(fr.ctx.uv[fr.ia][1]));
		return 1;
	}
	else {
		if (!(r2 >= 0.0f)) {
			return 0;
		}
		if (!(r2 <= 1.0f)) {
			return 0;
		}
		if (!(r >= 0.0f)) {
			return 0;
		}
		if (!(r <= 1.0f)) {
			return 0;
		}
		*outx = (fabs(fr.ctx.uv[fr.ib][0]) - fabs(fr.ctx.uv[fr.ia][0])) * r2 + fabs(fr.ctx.uv[fr.ia][0]);
		*outy = 1.0 - ((fabs(fr.ctx.uv[fr.ic][1]) - fabs(fr.ctx.uv[fr.ia][1])) * r + fabs(fr.ctx.uv[fr.ia][1]));
		return 1;
	}
	return 0;
}
/* Layout scaffolding: shifts the next source object to its reference
 * VA. 0x90 filler, not reconstruction. Layout filler only. */
#pragma data_seg(".text")
