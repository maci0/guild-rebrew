/* clang-format off */
#include "Develop/Units/d3/d3_object.h"
#include <math.h>
/* clang-format on */

/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */

extern void d3_VisitSceneObjects(int, int, int, void*, void*);
extern int d3_CollectObjectScreenCorners(int, int*);
#if defined(REBREW_GOLD)
int d3_CollectPolyScreenCorners(int, int*);
#define d3_CollectObjectScreenCorners d3_CollectPolyScreenCorners
#endif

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

/* ADDRESS: GOLDTL 0x00444860 */
/* ADDRESS: GOLDDETL 0x0043c5f0 */
/* ADDRESS: GOLD 0x00448e60 */
/* ADDRESS: GOLDDE 0x00448e60 */
unsigned char d3_PickObjectSurfaceUV(float x, float y, int obj, int index, float* outx, float* outy)
{
	float r;
	float t;
	float w;
	float e1[4];
	float e2[4];
	float q[4];
	float mn[2];
	int ic;
	int ib;
	int ia;
	float d[4];
	float a[4];
	float tv[4];
	pick_ctx ctx;
	float sum;
	float diff;
	float n1;
	float n2;
	float n3;
	float den;
	int i;
	int j;
	int id;
	float o[4];
	float k;
	float s;
	float u;
	float fx;
	float fy;
	double v;

	if (!index) {
		return 0;
	}
	ctx.obj = index;
	ctx.edge[0].x = ctx.edge[2].x = d3_ScreenWidth - 1;
	ctx.edge[1].x = ctx.edge[3].x = 0;
	ctx.edge[0].y = ctx.edge[1].y = d3_ScreenHeight - 1;
	ctx.edge[2].y = ctx.edge[3].y = 0;
	ctx.found = 0;
	d3_VisitSceneObjects(d3_ActiveScene, obj, 0x40, d3_CollectObjectScreenCorners, &ctx);
	if (!ctx.found) {
		return 0;
	}

	mn[0] = 1.0e10f;
	mn[1] = 1.0e10f;
	for (i = 0; i < 4; i++) {
		if (!(ctx.uv[i][0] > mn[0])) {
			u = ctx.uv[i][0];
			mn[0] = u;
		}
		mn[1] = (double) ctx.uv[i][1] > mn[1] ? mn[1] : ctx.uv[i][1];
	}
	for (i = 0; i < 4; i++) {
		for (j = 0; j < 2; j++) {
			ctx.uv[i][j] -= mn[j];
		}
		ctx.uv[i][1] = 1.0f - ctx.uv[i][1];
	}

	r = 1.0e10f;
	t = -1.0e10f;
	w = -1.0e10f;
	ia = ib = ic = -1;
	for (i = 0; i < 4; i++) {
		fy = fabs(ctx.uv[i][1]);
		fx = fabs(ctx.uv[i][0]);
		diff = fy - fx;
		if ((double) w < diff) {
			w = diff;
			ia = i;
		}
		sum = fx + fy;
		if ((double) t < sum) {
			t = sum;
			ib = i;
		}
		if ((double) r > sum) {
			r = sum;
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

	a[0] = ctx.pos[ia][0];
	a[1] = ctx.pos[ia][1];
	a[2] = ctx.pos[ia][2];
	e1[0] = a[0] - ctx.pos[ib][0];
	e1[1] = a[1] - ctx.pos[ib][1];
	e1[2] = a[2] - ctx.pos[ib][2];
	e2[0] = a[0] - ctx.pos[ic][0];
	e2[1] = a[1] - ctx.pos[ic][1];
	e2[2] = a[2] - ctx.pos[ic][2];
	n1 = e2[2] * e1[1] - e2[1] * e1[2];
	n2 = e2[0] * e1[2] - e2[2] * e1[0];
	w = e2[1] * e1[0];
	r = e2[0] * e1[1];
	n3 = w - r;
	o[0] = 0.0f;
	o[1] = 0.0f;
	o[2] = 0.0f;
	d[0] = x - d3_ViewportCenterX;
	d[1] = -(y - d3_ViewportCenterY);
	d[2] = d3_ProjectionDist;
	den = d[2] * n3 + d[1] * n2 + d[0] * n1;
	if (fabs(den) > 1e-7f) {
		k = ((n1 * a[0] + n2 * a[1] + n3 * a[2]) + (n1 * o[0] + n2 * o[1] + n3 * o[2])) / den;
		tv[0] = k * d[0];
		tv[1] = k * d[1];
		tv[2] = k * d[2];
		tv[0] = tv[0] + o[0];
		tv[1] = tv[1] + o[1];
		tv[2] = tv[2] + o[2];
		q[0] = a[0] - tv[0];
		q[1] = a[1] - tv[1];
		q[2] = a[2] - tv[2];
		r = (q[0] * e1[1] - q[1] * e1[0]) / (r - w);
		s = -r;
		q[0] = s * e2[0] + q[0];
		q[1] = s * e2[1] + q[1];
		q[2] = s * e2[2] + q[2];
		t = (q[0] / e1[0] + q[1] / e1[1] + q[2] / e1[2]) * (1.0f / 3.0f);
		if (t + r > 1.0) {
			a[0] = ctx.pos[id][0];
			a[1] = ctx.pos[id][1];
			a[2] = ctx.pos[id][2];
			e2[0] = a[0] - ctx.pos[ib][0];
			e2[1] = a[1] - ctx.pos[ib][1];
			e2[2] = a[2] - ctx.pos[ib][2];
			e1[0] = a[0] - ctx.pos[ic][0];
			e1[1] = a[1] - ctx.pos[ic][1];
			e1[2] = a[2] - ctx.pos[ic][2];
			n1 = e2[2] * e1[1] - e2[1] * e1[2];
			n2 = e2[0] * e1[2] - e2[2] * e1[0];
			w = e2[1] * e1[0];
			r = e2[0] * e1[1];
			n3 = w - r;
			den = d[2] * n3 + d[1] * n2 + d[0] * n1;
			if (fabs(den) > 1e-7f) {
				k = ((n1 * a[0] + n2 * a[1] + n3 * a[2]) + (n1 * o[0] + n2 * o[1] + n3 * o[2])) / den;
				tv[0] = k * d[0];
				tv[1] = k * d[1];
				tv[2] = k * d[2];
				tv[0] = tv[0] + o[0];
				tv[1] = tv[1] + o[1];
				tv[2] = tv[2] + o[2];
				q[0] = a[0] - tv[0];
				q[1] = a[1] - tv[1];
				q[2] = a[2] - tv[2];
				r = (q[0] * e1[1] - q[1] * e1[0]) / (r - w);
				s = -r;
				q[0] = s * e2[0] + q[0];
				q[1] = s * e2[1] + q[1];
				q[2] = s * e2[2] + q[2];
				t = (q[0] / e1[0] + q[1] / e1[1] + q[2] / e1[2]) * (1.0f / 3.0f);
				if (!(t >= 0.0f)) {
					return 0;
				}
				if (!(t <= 1.0f)) {
					return 0;
				}
				if (!(r >= 0.0f)) {
					return 0;
				}
				if (!(r <= 1.0f)) {
					return 0;
				}
				*outx = (fabs(ctx.uv[ib][0]) - fabs(ctx.uv[ia][0])) * (1.0f - t) + fabs(ctx.uv[ia][0]);
				*outy = 1.0 - ((fabs(ctx.uv[ic][1]) - fabs(ctx.uv[ia][1])) * (1.0f - r) + fabs(ctx.uv[ia][1]));
				return 1;
			}
		}
		else {
			if (t >= 0.0f && t <= 1.0f && r >= 0.0f && r <= 1.0f) {
				v = (fabs(ctx.uv[ib][0]) - fabs(ctx.uv[ia][0])) * t + fabs(ctx.uv[ia][0]);
				*outx = v;
				*outy = (float) (1.0 - ((fabs(ctx.uv[ic][1]) - fabs(ctx.uv[ia][1])) * r + fabs(ctx.uv[ia][1])));
				return 1;
			}
		}
	}
	return 0;
}
/* Layout scaffolding: shifts the next source object to its reference
 * VA. 0x90 filler, not reconstruction. Layout filler only. */
#pragma data_seg(".text")
