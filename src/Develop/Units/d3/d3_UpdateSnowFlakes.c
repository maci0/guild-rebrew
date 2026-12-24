/* clang-format off */
#include "Develop/Units/d3/d3_object.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */

#if defined(REBREW_GOLD)
/* Native Gold camera, viewport and unit-float loads. */
#define d3_ViewportLeft (*(int*) d3_ViewportRect)
#define d3_ViewportTop (*(int*) ((char*) d3_ViewportRect + 0x4))
#define d3_ViewportRight (*(int*) ((char*) d3_ViewportRect + 0x8))
#define d3_ViewportBottom (*(int*) ((char*) d3_ViewportRect + 0xc))
static const float flt_1 = 1.0f;
#define flt_1_0 flt_1
#endif

typedef struct {
	int count;        /* +0x00 */
	char pad04[0x34]; /* +0x04 */
	float* list;      /* +0x38 */
	char pad3c[8];    /* +0x3c */
	float u;          /* +0x44 */
	float v;          /* +0x48 */
	char pad4c[0x24]; /* +0x4c */
	float x;          /* +0x70 */
	float y;          /* +0x74 */
	float z;          /* +0x78 */
	char pad7c[4];    /* +0x7c */
	float px;         /* +0x80 */
	float py;         /* +0x84 */
	float pz;         /* +0x88 */
} Ctx_416540;

/* Rotates the camera position into the view matrix, then rebuilds the screen
 * position and the two extrusion points of every record (stride 0x28) in the
 * emitter's track list. */
/* ADDRESS: GOLDTL 0x00416540 */
/* ADDRESS: GOLDDETL 0x00414940 */
/* ADDRESS: GOLDDE 0x00414ea0 */
/* ADDRESS: GOLD 0x00414ea0 */
void d3_UpdateSnowFlakes(void* selfArg, float dt)
{
	Ctx_416540* self = (Ctx_416540*) selfArg;
	float in[4];
	float dv0;
	float dv1;
	float dv2;
	float v[4];
	float x0;
	int iw;
	int ih;
	float out[16];
	char* cam2;
	float* r;
	float move[4];
	float t[4];
	float u[4];
	float b[4];
	float hw;
	float hh;
	float half;
	float cx;
	float cy;
	float s;
	float w;
	float s7;
	int i;

	in[0] = self->x - *(float*) (d3_ActiveCamera + 0x84);
	in[1] = self->y - *(float*) (d3_ActiveCamera + 0x88);
	in[2] = self->z - *(float*) (d3_ActiveCamera + 0x8c);
	d3_BuildEulerRotationMatrix(in, out);
	v[0] = 0.0f;
	v[1] = 0.0f;
	v[2] = 1.9f;
	b[0] = v[0] * out[0] + v[1] * out[4] + v[2] * out[8];
	self->x = *(float*) (d3_ActiveCamera + 0x84);
	self->y = *(float*) (d3_ActiveCamera + 0x88);
	self->z = *(float*) (d3_ActiveCamera + 0x8c);
	b[1] = v[0] * out[1] + v[1] * out[5] + v[2] * out[9];
	dv0 = self->px - *(float*) (d3_ActiveCamera + 0x4c);
	dv1 = self->py - *(float*) (d3_ActiveCamera + 0x50);
	dv2 = self->pz - *(float*) (d3_ActiveCamera + 0x54);
	move[0] = *(float*) (d3_ActiveCamera + 0x1ac) * dv2 + *(float*) (d3_ActiveCamera + 0x19c) * dv1 +
			  *(float*) (d3_ActiveCamera + 0x18c) * dv0;
	move[1] = *(float*) (d3_ActiveCamera + 0x1b0) * dv2 + *(float*) (d3_ActiveCamera + 0x1a0) * dv1 +
			  *(float*) (d3_ActiveCamera + 0x190) * dv0;
	move[2] = *(float*) (d3_ActiveCamera + 0x1b4) * dv2 + *(float*) (d3_ActiveCamera + 0x1a4) * dv1 +
			  *(float*) (d3_ActiveCamera + 0x194) * dv0;
	s = 0.0025f;
	move[0] *= s;
	move[1] *= s;
	move[2] *= s;
	*(int*) &self->px = *(int*) (d3_ActiveCamera + 0x4c);
	*(int*) &self->py = *(int*) (d3_ActiveCamera + 0x50);
	*(int*) &self->pz = *(int*) (d3_ActiveCamera + 0x54);
	cam2 = d3_ActiveCamera;
#define d3_ActiveCamera cam2
	dv0 = self->u;
	dv1 = self->v;
	v[0] = dv0;
	v[1] = 0.0f;
	v[2] = dv1;
	iw = ((d3_ViewportRight - d3_ViewportLeft) >> 1);
	ih = ((d3_ViewportBottom - d3_ViewportTop) >> 1);
	t[0] = v[0] * *(float*) (d3_ActiveCamera + 0x18c) + v[1] * *(float*) (d3_ActiveCamera + 0x19c) +
		   v[2] * *(float*) (d3_ActiveCamera + 0x1ac);
	t[1] = v[0] * *(float*) (d3_ActiveCamera + 0x190) + v[1] * *(float*) (d3_ActiveCamera + 0x1a0) +
		   v[2] * *(float*) (d3_ActiveCamera + 0x1b0);
	t[2] = v[0] * *(float*) (d3_ActiveCamera + 0x194) + v[1] * *(float*) (d3_ActiveCamera + 0x1a4) +
		   v[2] * *(float*) (d3_ActiveCamera + 0x1b4);
	v[0] = 0.0f;
	v[1] = -1.0f;
	v[2] = 0.0f;
	u[0] = v[0] * *(float*) (d3_ActiveCamera + 0x18c) + v[1] * *(float*) (d3_ActiveCamera + 0x19c) +
		   v[2] * *(float*) (d3_ActiveCamera + 0x1ac);
	u[1] = v[0] * *(float*) (d3_ActiveCamera + 0x190) + v[1] * *(float*) (d3_ActiveCamera + 0x1a0) +
		   v[2] * *(float*) (d3_ActiveCamera + 0x1b0);
	u[2] = v[0] * *(float*) (d3_ActiveCamera + 0x194) + v[1] * *(float*) (d3_ActiveCamera + 0x1a4) +
		   v[2] * *(float*) (d3_ActiveCamera + 0x1b4);
#undef d3_ActiveCamera
	hw = (float) iw;
	hh = (float) ih;
	half = (hw > hh) ? hw : hh;
	cx = (float) d3_ViewportLeft + hw;
	cy = (float) d3_ViewportTop + hh;
	i = 0;
	r = self->list;
	while (i < self->count) {
		x0 = (u[0] * r[5] + t[0] * r[4]) * dt + r[0] + move[0] + b[0];
		r[0] = x0;
		if (x0 < (-1.0)) {
			do {
				r[0] += 2.0;
			} while (r[0] < (-1.0));
		}
		if (r[0] >= 1.0) {
			do {
				r[0] -= 2.0;
			} while (r[0] >= 1.0);
		}
		x0 = (u[1] * r[5] + t[1] * r[4]) * dt + r[1] + move[1] + b[1];
		r[1] = x0;
		if (r[1] < (-1.0)) {
			do {
				r[1] += 2.0;
			} while (r[1] < (-1.0));
		}
		if (r[1] >= 1.0) {
			do {
				r[1] -= 2.0;
			} while (r[1] >= 1.0);
		}
		x0 = (u[2] * r[5] + t[2] * r[4]) * dt + (move[2] + move[2]);
		x0 += r[2];
		r[2] = x0;
		if (r[2] < (-1.0f)) {
			do {
				r[2] += 2.0f;
			} while (r[2] < (-1.0f));
		}
		if (r[2] >= 1.0f) {
			do {
				r[2] -= 2.0f;
			} while (r[2] >= 1.0f);
		}
		s = (half * 3.0f) / (r[2] + r[2] + 3.0f);
		r[6] = s * r[0] + cx;
		s7 = cy - s * r[1];
		r[7] = s7;
		w = (1.0f - r[2]) * 13.5f + 1.0f;
		w *= r[3];
		r[8] = r[6] + w;
		r[9] = w + s7;
		r += 10;
		i++;
	}
}
