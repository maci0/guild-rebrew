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
extern float flt_1;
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
void d3_UpdateSnowFlakes(Ctx_416540* self, float dt)
{
	float dt_local = dt;
	float in[4];
	float dv0;
	float dv1 = 0.0f;
	float dv2;
	float su;
	float sv;
	float x0;
	int iw;
	int ih;
	float out[16];
	float* r;
	float transformX;
	float transformY;
	float transformZ;
	float t0;
	float t1;
	float t2;
	float u0;
	float u1;
	float b0;
	float b1;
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
	b0 = (out[6] + out[2]) * 0.0f + out[8] * 1.9f;
	self->x = *(float*) (d3_ActiveCamera + 0x84);
	self->y = *(float*) (d3_ActiveCamera + 0x88);
	self->z = *(float*) (d3_ActiveCamera + 0x8c);
	b1 = (out[5] + out[1]) * 0.0f + out[9] * 1.9f;
	dv0 = self->px - *(float*) (d3_ActiveCamera + 0x4c);
	dv1 = self->py - *(float*) (d3_ActiveCamera + 0x50);
	dv2 = self->pz - *(float*) (d3_ActiveCamera + 0x54);
	transformX = dv2 * (*(float*) (d3_ActiveCamera + 0x18c + 8 * 4)) +
				 dv1 * (*(float*) (d3_ActiveCamera + 0x18c + 4 * 4)) +
				 dv0 * (*(float*) (d3_ActiveCamera + 0x18c + 0 * 4));
	transformY = dv2 * (*(float*) (d3_ActiveCamera + 0x18c + 9 * 4)) +
				 dv1 * (*(float*) (d3_ActiveCamera + 0x18c + 5 * 4)) +
				 dv0 * (*(float*) (d3_ActiveCamera + 0x18c + 1 * 4));
	transformZ = dv2 * (*(float*) (d3_ActiveCamera + 0x18c + 10 * 4)) +
				 dv1 * (*(float*) (d3_ActiveCamera + 0x18c + 6 * 4)) +
				 dv0 * (*(float*) (d3_ActiveCamera + 0x18c + 2 * 4));
	self->px = *(float*) (d3_ActiveCamera + 0x4c);
	self->py = *(float*) (d3_ActiveCamera + 0x50);
	self->pz = *(float*) (d3_ActiveCamera + 0x54);
	transformX *= 0.0025f;
	transformY *= 0.0025f;
	transformZ *= 0.0025f;
	su = self->u;
	sv = self->v;
	iw = ((d3_ViewportRight - d3_ViewportLeft) >> 1);
	ih = ((d3_ViewportBottom - d3_ViewportTop) >> 1);
	t0 = su * (*(float*) (d3_ActiveCamera + 0x18c + 0 * 4)) + sv * (*(float*) (d3_ActiveCamera + 0x18c + 8 * 4)) +
		 (*(float*) (d3_ActiveCamera + 0x18c + 4 * 4)) * 0.0f;
	t1 = su * (*(float*) (d3_ActiveCamera + 0x18c + 1 * 4)) + sv * (*(float*) (d3_ActiveCamera + 0x18c + 9 * 4)) +
		 (*(float*) (d3_ActiveCamera + 0x18c + 5 * 4)) * 0.0f;
	t2 = su * (*(float*) (d3_ActiveCamera + 0x18c + 2 * 4)) + sv * (*(float*) (d3_ActiveCamera + 0x18c + 10 * 4)) +
		 (*(float*) (d3_ActiveCamera + 0x18c + 6 * 4)) * 0.0f;
	u0 = ((*(float*) (d3_ActiveCamera + 0x18c + 0 * 4)) + (*(float*) (d3_ActiveCamera + 0x18c + 8 * 4))) * 0.0f -
		 (*(float*) (d3_ActiveCamera + 0x18c + 4 * 4)) * flt_1_0;
	u1 = ((*(float*) (d3_ActiveCamera + 0x18c + 1 * 4)) + (*(float*) (d3_ActiveCamera + 0x18c + 9 * 4))) * 0.0f -
		 (*(float*) (d3_ActiveCamera + 0x18c + 5 * 4)) * flt_1_0;
	sv = ((*(float*) (d3_ActiveCamera + 0x18c + 2 * 4)) + (*(float*) (d3_ActiveCamera + 0x18c + 10 * 4))) * 0.0f -
		 (*(float*) (d3_ActiveCamera + 0x18c + 6 * 4)) * flt_1_0;
	hw = (float) iw;
	hh = (float) ih;
	half = (hw > hh) ? hw : hh;
	cx = (float) d3_ViewportLeft + hw;
	cy = (float) d3_ViewportTop + hh;
	i = 0;
	r = self->list;
	while (i < self->count) {
		x0 = (u0 * r[5] + t0 * r[4]) * dt_local + r[0] + transformX + b0;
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
		r[1] = (u1 * r[5] + t1 * r[4]) * dt_local + r[1] + transformY + b1;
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
		r[2] = (sv * r[5] + t2 * r[4]) * dt_local + (transformZ + transformZ) + r[2];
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
