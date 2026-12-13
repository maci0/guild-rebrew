#include "Develop/Units/d3/d3_object.h"
#include <math.h>

extern int d3_ScreenWidth;
extern int d3_ScreenHeight;
#include "Develop/DieGildeAddOn/game/game_data.h"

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
/* ADDRESS: GOLDDE 0x0043c5f0 */
unsigned char d3_PickObjectSurfaceUV(float x, float y, int obj, int index, float* outx, float* outy)
{
	pick_frame fr;
	float ax;
	float ay;
	float az;
	float m1;
	float m2;
	float s;
	int sw;
	float n1;
	float n2;
	float n3;
	float den;
	float t;
	float r;
	float r2;
	float qz;
	float qx;
	float qy;
	int i;
	int j;
	int id;
	float fx;
	float fy;
	float mn[2];
	int ia;
	int ib;
	int ic;
	float ww1;
	float ww2;
	float tt1;
	float ddx;
	float ddy;
	float ddz;

	if (!index) {
		return 0;
	}
	fr.ctx.obj = index;
	sw = d3_ScreenWidth - 1;
	fr.ctx.edge[0].x = sw;
	fr.ctx.edge[2].x = sw;
	fr.ctx.edge[0].y = d3_ScreenHeight - 1;
	fr.ctx.edge[1].y = d3_ScreenHeight - 1;
	fr.ctx.edge[1].x = 0;
	fr.ctx.edge[3].x = 0;
	fr.ctx.edge[2].y = 0;
	fr.ctx.edge[3].y = 0;
	fr.ctx.found = 0;
	d3_VisitSceneObjects(d3_ActiveScene, obj, 0x40, (void*) d3_CollectObjectScreenCorners, &fr.ctx);
	if (!fr.ctx.found) {
		return 0;
	}

	mn[0] = mn[1] = 1.0e10f;
	for (i = 0; i < 4; i++) {
		if (mn[0] > fr.ctx.uv[i][0]) {
			mn[0] = fr.ctx.uv[i][0];
		}
		if (mn[1] > fr.ctx.uv[i][1]) {
			mn[1] = fr.ctx.uv[i][1];
		}
	}
	for (i = 0; i < 4; i++) {
		for (j = 0; j < 2; j++) {
			fr.ctx.uv[i][j] -= mn[j];
		}
		fr.ctx.uv[i][1] = 1.0f - fr.ctx.uv[i][1];
	}

	ia = ib = ic = -1;
	ww1 = 1.0e10f;
	ww2 = -1.0e10f;
	tt1 = -1.0e10f;
	for (i = 0; i < 4; i++) {
		fy = fabs(fr.ctx.uv[i][1]);
		fx = fabs(fr.ctx.uv[i][0]);

		if (fy - fx > tt1) {
			tt1 = fy - fx;
			ia = i;
		}
		if (fx + fy > ww2) {
			ww2 = fx + fy;
			ib = i;
		}
		if (fx + fy < ww1) {
			ww1 = fx + fy;
			ic = i;
		}
	}
	if (ia == -1 || ib == -1 || ic == -1) {
		return 0;
	}
	if (ia == ib || ia == ic || ib == ic) {
		return 0;
	}
	for (id = 0; id == ib || id == ia || id == ic; id++)
		;

	ax = fr.ctx.pos[ia][0];
	ay = fr.ctx.pos[ia][1];
	az = fr.ctx.pos[ia][2];
	fr.e1x = ax - fr.ctx.pos[ib][0];
	fr.e1y = ay - fr.ctx.pos[ib][1];
	fr.e1z = az - fr.ctx.pos[ib][2];
	fr.e2x = ax - fr.ctx.pos[ic][0];
	fr.e2y = ay - fr.ctx.pos[ic][1];
	fr.e2z = az - fr.ctx.pos[ic][2];
	n1 = fr.e2z * fr.e1y - fr.e2y * fr.e1z;
	n2 = fr.e2x * fr.e1z - fr.e2z * fr.e1x;
	tt1 = fr.e2y * fr.e1x;
	ww1 = fr.e2x * fr.e1y;
	n3 = tt1 - ww1;
	ddx = x - d3_ViewportCenterX;
	ddy = -(y - d3_ViewportCenterY);
	ddz = d3_ProjectionDist;
	den = ddz * n3 + ddy * n2 + ddx * n1;
	if (!((float) fabs(den) > 1e-7)) {
		return 0;
	}
	s = n3 * az + n2 * ay + n1 * ax;
	ww2 = (s + (n3 + n2 + n1) * 0.0f) / den;
	qx = ax - ww2 * ddx;
	qy = ay - ww2 * ddy;
	qz = az - ww2 * ddz;
	ww1 = (qx * fr.e1y - qy * fr.e1x) / (ww1 - tt1);
	qx = qx + -ww1 * fr.e2x;
	qy = qy + -ww1 * fr.e2y;
	qz = qz + -ww1 * fr.e2z;
	ww2 = (qz / fr.e1z + qy / fr.e1y + qx / fr.e1x) * (1.0f / 3.0f);
	if (ww2 + ww1 > 1.0) {
		ax = fr.ctx.pos[id][0];
		ay = fr.ctx.pos[id][1];
		az = fr.ctx.pos[id][2];
		fr.e1x = ax - fr.ctx.pos[ib][0];
		fr.e1y = ay - fr.ctx.pos[ib][1];
		fr.e1z = az - fr.ctx.pos[ib][2];
		fr.e2x = ax - fr.ctx.pos[ic][0];
		fr.e2y = ay - fr.ctx.pos[ic][1];
		fr.e2z = az - fr.ctx.pos[ic][2];
		n1 = fr.e2z * fr.e1y - fr.e2y * fr.e1z;
		n2 = fr.e2x * fr.e1z - fr.e2z * fr.e1x;
		tt1 = fr.e2y * fr.e1x;
		ww1 = fr.e2x * fr.e1y;
		n3 = tt1 - ww1;
		den = ddz * n3 + ddy * n2 + ddx * n1;
		if (!((float) fabs(den) > 1e-7)) {
			return 0;
		}
		s = n3 * az + n2 * ay + n1 * ax;
		ww2 = (s + (n3 + n2 + n1) * 0.0f) / den;
		qx = ax - ww2 * ddx;
		qy = ay - ww2 * ddy;
		qz = az - ww2 * ddz;
		ww1 = (qx * fr.e1y - qy * fr.e1x) / (ww1 - tt1);
		qx = qx + -ww1 * fr.e2x;
		qy = qy + -ww1 * fr.e2y;
		qz = qz + -ww1 * fr.e2z;
		ww2 = (qz / fr.e1z + qy / fr.e1y + qx / fr.e1x) * (1.0f / 3.0f);
		if (!(ww2 >= 0.0f)) {
			return 0;
		}
		if (!(ww2 <= 1.0f)) {
			return 0;
		}
		if (!(ww1 >= 0.0f)) {
			return 0;
		}
		if (!(ww1 <= 1.0f)) {
			return 0;
		}
		*outx = ((float) fabs(fr.ctx.uv[ib][0]) - (float) fabs(fr.ctx.uv[ia][0])) * (1.0f - ww2) +
				(float) fabs(fr.ctx.uv[ia][0]);
		*outy = 1.0 - (((float) fabs(fr.ctx.uv[ic][1]) - (float) fabs(fr.ctx.uv[ia][1])) * (1.0f - ww1) +
					   (float) fabs(fr.ctx.uv[ia][1]));
		return 1;
	}
	else {
		if (!(ww2 >= 0.0f)) {
			return 0;
		}
		if (!(ww2 <= 1.0f)) {
			return 0;
		}
		if (!(ww1 >= 0.0f)) {
			return 0;
		}
		if (!(ww1 <= 1.0f)) {
			return 0;
		}
		*outx =
			((float) fabs(fr.ctx.uv[ib][0]) - (float) fabs(fr.ctx.uv[ia][0])) * ww2 + (float) fabs(fr.ctx.uv[ia][0]);
		*outy = 1.0 - (((float) fabs(fr.ctx.uv[ic][1]) - (float) fabs(fr.ctx.uv[ia][1])) * ww1 +
					   (float) fabs(fr.ctx.uv[ia][1]));
		return 1;
	}
	return 0;
}
/* Layout scaffolding: shifts the next source object to its reference
 * VA. 0x90 filler, not reconstruction. Generated by the text lead pass. */
#pragma data_seg(".text")
