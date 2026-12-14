#include <math.h>
#include "Develop/Units/d3/d3_camera.h"

/* The effect node's world matrix sits at 0x18c; the three terms of each
   rotated component pick one matrix column out of it. */
#include "Develop/Units/d2.v1/d2_cannon_state.h"
#include "Develop/Units/d3/d3_object.h"
struct node98 {
	char pad0[0x18c];
	float m[16];
};

extern float d3_UnitAxisVectors[3];
extern float flt_half_pi;

extern void d3_SetObjectRotation(void*, float*);
extern void d3_SetNodePosition(void*, float*);
extern void __stdcall D3DXMatrixTranspose(float*, float*);
extern int d2_GetControlValue(int);

#if defined(REBREW_GOLDDE) /* German twins GOLDDE 0x56d710: paired native operands (D18) */
#define ADDR_665F28 0x618e00
#else
#define ADDR_665F28 0x665f28
#endif
/* ADDRESS: GOLDTL 0x00587a50 */
/* ADDRESS: GOLDDE 0x0056d710 */
void d3_UpdateCannonAimCamera(D2_CANNON_STATE* o)
{
	float f;
	float d1;
	float z;
	int iv;
	float iv_scale;
	float u;
	float v[8];
	float a[3];
	float m[16];
	void* c;
	void** p;
	int i;

	a[1] = o->f_14.f32;
	a[2] = 0.0f;
	a[0] = 0.0f;
	d3_SetObjectRotation(o->f_98, a);

	v[4] = o->f_10.f32;
	v[6] = 0.0f;
	v[5] = 0.0f;
	p = (void**) (((char*) o) + 0x8c);
	i = 3;
	do {
		d3_SetObjectRotation(*p, v + 4);
		p++;
		i--;
	} while (i);
	i = 0;
	v[4] = 0.0f;
	v[5] = 0.0f;
	v[6] = 0.0f;
	*(int*) &v[7] = i;

	c = d3_GetDefaultParticleColor();
	D3DXMatrixTranspose(m, ((struct node98*) o->f_98)->m);
	f = d3_WrapYawDelta((int) d3_UnitAxisVectors, (int) c) - flt_half_pi;
	*(int*) &v[2] = i;
	*(int*) &v[4] = i;
	v[3] = f - o->f_14.f32;
	d3_SetObjectRotation(o->f_9c, v + 2);

	if (o->f_7c == i) {
		d3_UpdateCannonAimMatrices((char*) o);
	}

	v[0] = *(float*) 0x662d48 * ((struct node98*) o->f_98)->m[8] +
		   *(float*) 0x662d44 * ((struct node98*) o->f_98)->m[4] +
		   d3_UnitAxisVectors[0] * ((struct node98*) o->f_98)->m[0];
	v[1] = *(float*) 0x662d48 * ((struct node98*) o->f_98)->m[9] +
		   *(float*) 0x662d44 * ((struct node98*) o->f_98)->m[5] +
		   d3_UnitAxisVectors[0] * ((struct node98*) o->f_98)->m[1];
	v[2] = *(float*) 0x662d48 * ((struct node98*) o->f_98)->m[10] +
		   *(float*) 0x662d44 * ((struct node98*) o->f_98)->m[6] +
		   d3_UnitAxisVectors[0] * ((struct node98*) o->f_98)->m[2];
	d3_NormalizeVector(v);

	f = v[0] * 30.0f;
	z = v[2] * 30.0f;
	d1 = v[1] * 30.0f;
	v[0] = o->f_10.f32;
	v[1] = o->f_14.f32;
	v[2] = o->f_18.f32;
	v[4] = o->f_0 - f;
	v[6] = o->f_8 - z;
	v[5] = o->f_4 - d1 + 20.0f;

	d1 = (v[0] - *(float*) 0x665f1c) / (*(float*) 0x665f20 - *(float*) 0x665f1c);
	f = (v[0] - *(float*) 0x665f18) / (*(float*) 0x665f20 - *(float*) 0x665f18);
	iv = d2_GetControlValue(o->f_b4);
	iv_scale = (float) iv * 0.01f;
	v[5] = ((0.5f - 0.25f * iv_scale) * f * o->f_20 + d1) * 30.0f + v[5];
	u = 1.0f - o->f_20;
	u = (float) sqrt(u) * 0.3f + u * 0.7f;
	u = u + iv_scale * o->f_20 * 0.5f;
	v[0] = (*(float*) 0x665f24 - *(float*) 0x665f1c) * u * f + *(float*) 0x665f1c;
	z = o->f_2c;
	u = iv_scale * f * 0.5f + 1.0f;
	u = (u * *(float*) 0x665f54 * f + 50.0f) * o->f_20;

	v[5] = u * o->f_28 + v[5];
	v[4] = v[4] + u * o->f_24;
	v[6] = v[6] + u * z;
	d3_SetNodePosition(d3_ActiveCamera, v + 4);
	d3_SetObjectRotation(d3_ActiveCamera, v);

	if (o->f_7c == i) {
		d3_UpdateCannonAimMatrices((char*) o);
		if (o->f_7c == i) {
			goto tail;
		}
	}
	if (o->f_78.u32 + 0x54 <= o->f_6c.u32) {
		o->f_7c = i;
		o->f_78.s32 = i;
		d3_SetNodePosition(o->f_9c, (float*) ADDR_665F28);
	}
	else {
		if (o->f_78.u32 + 4 > o->f_6c.u32) {
			f = (float) (__int64) (o->f_6c.u32 - o->f_78.u32) * 0.25f;
		}
		else {
			u = 1.0f - (float) (__int64) (o->f_6c.u32 - o->f_78.u32 - 4) * 0.0125f;
			f = u * u;
		}
		v[0] = o->f_24;
		v[2] = o->f_2c;
		v[1] = 0.0f;
		d3_NormalizeVector(v);
		u = 1.0f;
		if (o->f_10.f32 > 0.0f) {
			u = 1.0f - o->f_10.f32 / *(float*) 0x665f20;
		}
		u = u * f * 50.0f;
		v[0] = u * v[0];
		v[1] = u * v[1];
		v[2] = u * v[2];
		v[0] = o->f_0 - v[0];
		v[1] = o->f_4 - v[1];
		v[2] = o->f_8 - v[2];
		d3_SetNodePosition(o->f_98, v);
		v[4] = u * d3_UnitAxisVectors[0];
		v[5] = u * *(float*) 0x662d44;
		v[6] = u * *(float*) 0x662d48;
		v[4] = v[4] + *(float*) ADDR_665F28;
		v[5] = v[5] + *(float*) (ADDR_665F28 + 4);
		v[6] = v[6] + *(float*) (ADDR_665F28 + 8);
		d3_SetNodePosition(o->f_9c, v + 4);
		return;
	}
tail:
	d3_SetNodePosition(o->f_98, (float*) o);
}
