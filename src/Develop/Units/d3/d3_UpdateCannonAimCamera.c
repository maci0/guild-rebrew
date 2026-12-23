#include "Develop/Units/d3/d3_camera.h"

#include <math.h>

/* The effect node's world matrix sits at 0x18c; the three terms of each
   rotated component pick one matrix column out of it. */
#include "Develop/Units/d2.v1/d2_cannon_state.h"
#include "Develop/Units/d3/d3_object.h"
extern const float d2_CannonBarrelBasePos[3];
struct D3_CANNON_CAMERA_NODE {
	char pad0[0x18c];
	float worldMatrix[16];
};

extern float d3_UnitAxisVectors[3];

extern void d3_SetObjectRotation(void*, float*);
extern void d3_SetNodePosition(void*, float*);
#if defined(REBREW_GOLD)
void d3_TransposeMatrix4x4(int* src, int* dst);
#define TRANSPOSE_MATRIX(out, in) d3_TransposeMatrix4x4((int*) (in), (int*) (out))
#else
extern void __stdcall D3DXMatrixTranspose(float*, float*);
#define TRANSPOSE_MATRIX D3DXMatrixTranspose
#endif
extern int d2_GetControlValue(int);

#if defined(REBREW_GOLDDETL)
#define BARREL_BASE_POS_VA 0x618e00
#elif defined(REBREW_GOLD)
#define BARREL_BASE_POS_VA ((int) d2_CannonBarrelBasePos)
#else
#define BARREL_BASE_POS_VA ((int) d2_CannonBarrelBasePos)
#endif
static const float flt_quarter_pi = 0.7853982f;
static const float camera_min_pitch = -0.61086524f;
static const float cannon_max_pitch = 0.7853982f;
static const float camera_max_pitch = 0.0f;
static const float camera_distance = 1450.0f;
/* ADDRESS: GOLDTL 0x00587a50 */
/* ADDRESS: GOLDDETL 0x0056d710 */
/* ADDRESS: GOLDDE 0x0057f0e0 */
void d3_UpdateCannonAimCamera(D2_CANNON_STATE* o)
{
	float f;
	float d1;
	float z;
	float iv_scale;
	float u;
	float v[8];
	float m[16];
	float a[3];
	void** p;
	int i;

	a[1] = o->f_14.f32;
	a[2] = 0.0f;
	a[0] = 0.0f;
	d3_SetObjectRotation(o->f_98, a);

	v[4] = o->f_10.f32;
	v[5] = 0.0f;
	v[6] = 0.0f;
	p = (void**) (((char*) o) + 0x8c);
	i = 3;
	do {
		d3_SetObjectRotation(*p, v + 4);
		p++;
		i--;
	} while (i);
	v[6] = 0.0f;
	v[4] = 0.0f;
	v[5] = 0.0f;
	*(int*) &v[7] = i;

	p = (void**) d3_GetDefaultParticleColor();
	TRANSPOSE_MATRIX(m, ((struct D3_CANNON_CAMERA_NODE*) o->f_98)->worldMatrix);
	f = d3_WrapYawDelta((int) d3_UnitAxisVectors, (int) p) - 1.5707964f;
	*(int*) &v[2] = i;
	*(int*) &v[4] = i;
	v[3] = f - o->f_14.f32;
	d3_SetObjectRotation(o->f_9c, v + 2);

	if (o->f_7c == i) {
		d3_UpdateCannonAimMatrices((char*) o);
	}

	v[0] = ((struct D3_CANNON_CAMERA_NODE*) o->f_98)->worldMatrix[0] * d3_UnitAxisVectors[0] +
		   ((struct D3_CANNON_CAMERA_NODE*) o->f_98)->worldMatrix[4] * d3_UnitAxisVectors[1] +
		   ((struct D3_CANNON_CAMERA_NODE*) o->f_98)->worldMatrix[8] * d3_UnitAxisVectors[2];
	v[1] = ((struct D3_CANNON_CAMERA_NODE*) o->f_98)->worldMatrix[1] * d3_UnitAxisVectors[0] +
		   ((struct D3_CANNON_CAMERA_NODE*) o->f_98)->worldMatrix[5] * d3_UnitAxisVectors[1] +
		   ((struct D3_CANNON_CAMERA_NODE*) o->f_98)->worldMatrix[9] * d3_UnitAxisVectors[2];
	v[2] = ((struct D3_CANNON_CAMERA_NODE*) o->f_98)->worldMatrix[2] * d3_UnitAxisVectors[0] +
		   ((struct D3_CANNON_CAMERA_NODE*) o->f_98)->worldMatrix[6] * d3_UnitAxisVectors[1] +
		   ((struct D3_CANNON_CAMERA_NODE*) o->f_98)->worldMatrix[10] * d3_UnitAxisVectors[2];
	d3_NormalizeVector(v);

	f = v[0] * 30.0f;
	d1 = v[1] * 30.0f;
	z = v[2] * 30.0f;
	v[0] = o->f_10.f32;
	v[1] = o->f_14.f32;
	v[2] = o->f_18.f32;
	v[4] = o->f_0 - f;
	v[5] = o->f_4 - d1;
	v[6] = o->f_8 - z;
	v[5] = v[5] + 20.0f;

	f = (v[0] - camera_min_pitch) / (cannon_max_pitch - camera_min_pitch);
	d1 = (v[0] - -0.2617994f) / (flt_quarter_pi - -0.2617994f);
	iv_scale = (float) d2_GetControlValue(o->f_b4) * 0.01f;
	v[5] = ((0.5f - 0.25f * iv_scale) * d1 * o->f_20 + f) * 30.0f + v[5];
	z = o->f_2c;
	u = 1.0f - o->f_20;
	u = (float) sqrt(u) * 0.3f + u * 0.7f;
	u = u + iv_scale * o->f_20 * 0.5f;
	v[0] = (camera_max_pitch - camera_min_pitch) * u * d1 + camera_min_pitch;
	u = iv_scale * d1 * 0.5f + 1.0f;
	u = (u * camera_distance * d1 + 50.0f) * o->f_20;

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
		d3_SetNodePosition(o->f_9c, (float*) BARREL_BASE_POS_VA);
	}
	else {
		if (o->f_78.u32 + 4 > o->f_6c.u32) {
			f = (float) (__int64) (o->f_6c.u32 - o->f_78.u32) * 0.25f;
		}
		else {
			i = o->f_6c.u32 - o->f_78.u32 - 4;
			u = 1.0f - (float) (__int64) i * 0.0125f;
			f = u * u;
		}
		v[0] = o->f_24;
		v[2] = o->f_2c;
		v[1] = 0.0f;
		d3_NormalizeVector(v);
		u = 1.0f;
		if (o->f_10.f32 > 0.0f) {
			u = 1.0f - o->f_10.f32 / cannon_max_pitch;
		}
		u = u * f * 50.0f;
		v[0] = u * v[0];
		v[1] = u * v[1];
		v[2] = u * v[2];
		v[0] = o->f_0 - v[0];
		v[1] = o->f_4 - v[1];
		v[2] = o->f_8 - v[2];
		d3_SetNodePosition(o->f_98, v);
		v[4] = d3_UnitAxisVectors[0] * u + *(float*) BARREL_BASE_POS_VA;
		v[5] = d3_UnitAxisVectors[1] * u + *(float*) (BARREL_BASE_POS_VA + 4);
		v[6] = d3_UnitAxisVectors[2] * u + *(float*) (BARREL_BASE_POS_VA + 8);
		d3_SetNodePosition(o->f_9c, v + 4);
		return;
	}
tail:
	p = o->f_98;
	d3_SetNodePosition(p, (float*) o);
}
