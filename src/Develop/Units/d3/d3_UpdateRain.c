/* clang-format off */
#include "Develop/Units/d3/d3_object.h"
#include <stdio.h>

#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */

#if defined(REBREW_GOLD)
/* Native Gold camera and viewport views; particle and matrix layouts agree. */
#define d3_ViewportLeft (*(int*) 0xfc2930)
#define d3_ViewportTop (*(int*) 0xfc2934)
#define d3_ViewportRight (*(int*) 0xfc2938)
#define d3_ViewportBottom (*(int*) 0xfc293c)
#endif

/* SIZE 0x28 */
typedef struct {
	float x;     /* +0x00 */
	float y;     /* +0x04 */
	float z;     /* +0x08 */
	float len;   /* +0x0c */
	float wind;  /* +0x10 */
	float speed; /* +0x14 */
	float x0;    /* +0x18 */
	float y0;    /* +0x1c */
	float x1;    /* +0x20 */
	float y1;    /* +0x24 */
} RainDrop415710;

/* SIZE 0x5c */
typedef struct {
	int count;            /* +0x00 */
	char pad04[0x0c];     /* +0x04 */
	RainDrop415710* segs; /* +0x10 */
	char pad14[8];        /* +0x14 */
	float wind_x;         /* +0x1c */
	float wind_z;         /* +0x20 */
	char pad24[0x1c];     /* +0x24 */
	float x;              /* +0x40 */
	float y;              /* +0x44 */
	float z;              /* +0x48 */
	char pad4c[4];
	float px; /* +0x50 */
	float py; /* +0x54 */
	float pz; /* +0x58 */
} Rain415710;

typedef struct {
	float x;
	float y;
	float z;
	float w;
} Vec4_415710;

/* Advances the camera anchor, then integrates the wind drift of every rain
   record (stride 0x28: x, y, z, u, v, then the two projected end points) and
   rebuilds the screen positions. Out-of-range records are logged and reset. */
/* ADDRESS: GOLDTL 0x00415710 */
/* ADDRESS: GOLDDETL 0x00413b10 */
/* ADDRESS: GOLDDE 0x00413f30 */
void d3_UpdateRain(void* selfArg, float dt)
{
	float* m;
	RainDrop415710* s;
	RainDrop415710* d;
	Vec4_415710 in;
	Vec4_415710 b;
	float out[16];
	Vec4_415710 u;
	Vec4_415710 t;
	Vec4_415710 w;
	Vec4_415710 transform;
	int iw;
	int ih;
	float d0;
	float d1;
	float d2;
	float wind_x;
	float wind_z;
	float hw;
	float hh;
	float half;
	float cx;
	float cy;
	float num;
	float sv;
	float f;
	float f2;
	float x;
	float* drop_x;
	int i;
	char msg0[0x80];
	char msg1[0x80];
	char msg2[0x80];

	in.x = ((Rain415710*) selfArg)->x - *(float*) (d3_ActiveCamera + 0x84);
	in.y = ((Rain415710*) selfArg)->y - *(float*) (d3_ActiveCamera + 0x88);
	in.z = ((Rain415710*) selfArg)->z - *(float*) (d3_ActiveCamera + 0x8c);
	d3_BuildEulerRotationMatrix(&in.x, out);
	b.x = out[0] * 0.0f + out[4] * 0.0f + out[8] * 2.5f;
	b.y = out[1] * 0.0f + out[5] * 0.0f + out[9] * 2.5f;
	((Rain415710*) selfArg)->x = *(float*) (d3_ActiveCamera + 0x84);
	((Rain415710*) selfArg)->y = *(float*) (d3_ActiveCamera + 0x88);
	((Rain415710*) selfArg)->z = *(float*) (d3_ActiveCamera + 0x8c);
	d0 = ((Rain415710*) selfArg)->px - *(float*) (d3_ActiveCamera + 0x4c);
	d1 = ((Rain415710*) selfArg)->py - *(float*) (d3_ActiveCamera + 0x50);
	d2 = ((Rain415710*) selfArg)->pz - *(float*) (d3_ActiveCamera + 0x54);
	m = (float*) (d3_ActiveCamera + 0x18c);
	transform.x = d0 * m[0] + d1 * m[4] + d2 * m[8];
	transform.y = d0 * m[1] + d1 * m[5] + d2 * m[9];
	transform.z = d0 * m[2] + d1 * m[6] + d2 * m[10];
	transform.x *= 0.0025f;
	transform.y *= 0.0025f;
	transform.z *= 0.0025f;
	((Rain415710*) selfArg)->px = *(float*) (d3_ActiveCamera + 0x4c);
	((Rain415710*) selfArg)->py = *(float*) (d3_ActiveCamera + 0x50);
	((Rain415710*) selfArg)->pz = *(float*) (d3_ActiveCamera + 0x54);
	wind_x = ((Rain415710*) selfArg)->wind_x;
	wind_z = ((Rain415710*) selfArg)->wind_z;
	m = (float*) (d3_ActiveCamera + 0x18c);
	t.x = wind_x * m[0] + wind_z * m[8] + m[4] * 0.0f;
	t.y = wind_x * m[1] + wind_z * m[9] + m[5] * 0.0f;
	t.z = wind_x * m[2] + wind_z * m[10] + m[6] * 0.0f;
	u.x = (m[0] + m[8]) * 0.0f - m[4] * 0.75f;
	u.y = (m[1] + m[9]) * 0.0f - m[5] * 0.75f;
	u.z = (m[2] + m[10]) * 0.0f - m[6] * 0.75f;
	iw = (d3_ViewportRect[2] - d3_ViewportRect[0]) >> 1;
	ih = (d3_ViewportRect[3] - d3_ViewportRect[1]) >> 1;
	hw = (float) iw;
	hh = (float) ih;
	half = (hw > hh) ? hw : hh;
	cx = (float) d3_ViewportRect[0] + hw;
	cy = (float) d3_ViewportRect[1] + hh;
	s = ((Rain415710*) selfArg)->segs;
	drop_x = &s->x;
	for (i = 0; i < ((Rain415710*) selfArg)->count; drop_x += 10, i++) {
		d = (RainDrop415710*) drop_x;
		w.x = t.x * d->wind + u.x * d->speed;
		x = w.x * dt + *drop_x + transform.x + b.x;
		*drop_x = x;
		if (x < -1000.0 || x > 1000.0) {
			sprintf(msg1, "Drop %li: X is %f", (long) i, (double) x);
			sprintf(
				msg1,
				"    Rain->WindX: %f    Rain->WindZ: %f",
				(double) ((Rain415710*) selfArg)->wind_x,
				(double) ((Rain415710*) selfArg)->wind_z
			);
			*drop_x = 0;
		}
		while (*drop_x < -1.0) {
			*drop_x += 2.0;
		}
		while (*drop_x >= 1.0) {
			*drop_x -= 2.0;
		}
		w.y = t.y * d->wind + u.y * d->speed;
		d->y = (w.y * dt + transform.y + b.y) + d->y;
		if (d->y < -1000.0 || d->y > 1000.0) {
			sprintf(msg0, "Drop %li: Y is %f", (long) i, (double) d->y);
			sprintf(
				msg0,
				"    Rain->WindX: %f    Rain->WindZ: %f",
				(double) ((Rain415710*) selfArg)->wind_x,
				(double) ((Rain415710*) selfArg)->wind_z
			);
			d->y = 0;
		}
		while (d->y < -1.0) {
			d->y += 2.0;
		}
		while (d->y >= 1.0) {
			d->y -= 2.0;
		}
		w.z = t.z * d->wind + u.z * d->speed;
		d->z += w.z * dt + transform.z * 2.0f;
		if (d->z < -1000.0 || d->z > 1000.0) {
			sprintf(msg2, "Drop %li: Z is %f", (long) i, (double) d->z);
			sprintf(
				msg2,
				"    Rain->WindX: %f    Rain->WindZ: %f",
				(double) ((Rain415710*) selfArg)->wind_x,
				(double) ((Rain415710*) selfArg)->wind_z
			);
			d->z = 0;
		}
		while (d->z < -1.0) {
			d->z += 2.0;
		}
		while (d->z >= 1.0) {
			d->z -= 2.0;
		}
		num = ((float) ((Rain415710*) selfArg)->count * 0.5f + half * 0.33333334f) * 3.0f;
		f = num / (d->z * 2.0f + 3.0f);
		d->x0 = f * *drop_x + cx;
		d->y0 = cy - f * d->y;
		w.x = (w.x) * (d->len);
		w.y = (w.y) * (d->len);
		w.z = (w.z) * (d->len);
		sv = w.z + d->z;
		f2 = num / (sv * 2.0f + 3.0f);
		d->x1 = (w.x + *drop_x) * f2 + cx;
		d->y1 = cy - (w.y + d->y) * f2;
	}
}
