#include <math.h>
#include "Develop/Units/d3/d3_camera.h"

/* The effect node's world matrix sits at 0x18c; the three terms of each
   rotated component pick one matrix column out of it. */
#include "Develop/Units/d2.v1/d2_cannon_state.h"
struct node98 {
	char pad0[0x18c];
	float m[16];
};

extern float d3_UnitAxisVectors[3];
extern float g_662b08;

extern void __cdecl d3_SetObjectRotation(void*, float*);
extern void __cdecl d3_SetNodePosition(void*, float*);
extern void __cdecl d3_NormalizeVector(float*);
extern float __cdecl d3_WrapYawDelta(int, int);
extern void* __cdecl d3_GetDefaultParticleColor(void);
extern void __stdcall D3DXMatrixTranspose(float*, float*);
extern int __cdecl d2_GetControlValue(int);
extern void __cdecl d3_UpdateCannonAimMatrices(char*);

/* ADDRESS: GOLDTL 0x00587a50 */
/* ADDRESS: GOLDDE 0x0056d710 */
void __cdecl d3_UpdateCannonAimCamera(D2_CANNON_STATE* o)
{
	float f;
	float d1;
	float z;
	int iv;
	double iv_scale;
	float u;
	float s;
	float v[8];
	float a[3];
	float m[16];
	void* c;
	int i;

	a[1] = o->f_14.f32;
	a[2] = 0.0f;
	a[0] = 0.0f;
	d3_SetObjectRotation(o->f_98.vp, a);

	v[4] = o->f_10.f32;
	v[5] = 0.0f;
	v[6] = 0.0f;
	for (i = 0; i < 3; i++) {
		d3_SetObjectRotation(*(void**) (((char *) o) + 0x8c + i * 4), v + 4);
	}

	v[4] = 0.0f;
	v[5] = 0.0f;
	v[6] = 0.0f;
	v[7] = 0.0f;

	c = d3_GetDefaultParticleColor();
	D3DXMatrixTranspose(m, ((struct node98*) o->f_98.vp)->m);
	v[2] = 0.0f;
	v[4] = 0.0f;
	v[3] = d3_WrapYawDelta((int) d3_UnitAxisVectors, (int) c) - g_662b08 -
	       o->f_14.f32;
	d3_SetObjectRotation(o->f_9c.vp, v + 2);

	if (o->f_7c == 0) {
		d3_UpdateCannonAimMatrices((char *) o);
	}

	v[0] = d3_UnitAxisVectors[0] * ((struct node98*) o->f_98.vp)->m[0] +
	       (d3_UnitAxisVectors[1] * ((struct node98*) o->f_98.vp)->m[4] +
	        d3_UnitAxisVectors[2] * ((struct node98*) o->f_98.vp)->m[8]);
	v[1] = d3_UnitAxisVectors[0] * ((struct node98*) o->f_98.vp)->m[1] +
	       (d3_UnitAxisVectors[1] * ((struct node98*) o->f_98.vp)->m[5] +
	        d3_UnitAxisVectors[2] * ((struct node98*) o->f_98.vp)->m[9]);
	v[2] = d3_UnitAxisVectors[0] * ((struct node98*) o->f_98.vp)->m[2] +
	       (d3_UnitAxisVectors[1] * ((struct node98*) o->f_98.vp)->m[6] +
	        d3_UnitAxisVectors[2] * ((struct node98*) o->f_98.vp)->m[10]);
	d3_NormalizeVector(v);

	v[4] = o->f_0 - v[0] * 30.0f;
	v[5] = o->f_4 - v[1] * 30.0f + 20.0f;
	v[6] = o->f_8 - (float) (v[2] * 30.0f);
	v[0] = o->f_10.f32;
	v[1] = o->f_14.f32;
	v[2] = o->f_18.f32;

	d1 = (v[0] - -0.61086524f) / ((double) 0.7853982f - (double) -0.61086524f);
	f = (v[0] - -0.2617994f) / ((double) 0.7853982f - (double) -0.2617994f);
	iv = d2_GetControlValue(o->f_b4);
	iv_scale = (float) iv * 0.01f;
	s = (0.5f - 0.25f * iv_scale) * f * o->f_20 + d1;
	s = s * 30.0f + v[5];
	u = 1.0f - o->f_20;
	u = 0.3f * sqrt(u) + 0.7f * u;
	u = u + iv_scale * o->f_20 * 0.5f;
	v[0] = u * 0.61086524f * f + -0.61086524f;
	z = o->f_2c;
	u = iv_scale * f * 0.5f + 1.0f;
	u = (u * 1450.0f * f + 50.0f) * o->f_20;

	v[5] = u * o->f_28 + s;
	v[4] = v[4] + u * o->f_24;
	v[6] = v[6] + u * z;
	d3_SetNodePosition(d3_ActiveCamera, v + 4);
	d3_SetObjectRotation(d3_ActiveCamera, v);

	if (o->f_7c == 0) {
		d3_UpdateCannonAimMatrices((char *) o);
		if (o->f_7c == 0) {
			goto tail;
		}
	}
	if (o->f_78.u32 + 0x54 > o->f_6c.u32) {
		if (o->f_78.u32 + 4 > o->f_6c.u32) {
			f = (float) (unsigned int) (o->f_6c.u32 -
						    o->f_78.u32) *
			    0.25f;
		} else {
			u = 1.0f - (float) (unsigned int) (o->f_6c.u32 -
							   o->f_78.u32 - 4) *
					0.0125f;
			f = u * u;
		}
		v[1] = 0.0f;
		v[0] = o->f_24;
		v[2] = o->f_2c;
		d3_NormalizeVector(v);
		u = 1.0f;
		if (o->f_10.f32 > 0.0f) {
			u = 1.0f - o->f_10.f32 / 0.7853982f;
		}
		u = u * f * 50.0f;
		v[0] = o->f_0 - u * v[0];
		v[1] = o->f_4 - u * v[1];
		v[2] = o->f_8 - u * v[2];
		d3_SetNodePosition(o->f_98.vp, v);
		v[4] = -70.0f + u * d3_UnitAxisVectors[0];
		v[5] = -50.0f + u * d3_UnitAxisVectors[1];
		v[6] = 120.0f + u * d3_UnitAxisVectors[2];
		d3_SetNodePosition(o->f_9c.vp, v + 4);
		return;
	}
	o->f_7c = 0;
	o->f_78.s32 = 0;
	d3_SetNodePosition(o->f_9c.vp, (float*) 0x665f28);
tail:
	d3_SetNodePosition(o->f_98.vp, (float*) o);
}
