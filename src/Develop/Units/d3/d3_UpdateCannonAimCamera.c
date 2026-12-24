#include "Develop/Units/d3/d3_camera.h"

#include <math.h>

/* The effect node's world matrix sits at 0x18c; the three terms of each
   rotated component pick one matrix column out of it. */
#include "Develop/Units/d2.v1/d2_cannon_state.h"
#include "Develop/Units/d3/d3_object.h"
struct D3_CANNON_CAMERA_NODE {
	char pad0[0x18c];
	float worldMatrix[16];
};

extern float d3_UnitAxisVectors[3];
static const float flt_half_pi = 1.5707964f;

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

#if defined(REBREW_GOLDDETL) /* German twins GOLDDETL 0x56d710: paired native operands (D18) */
#else
#define ADDR_665F28 0x665f28
#endif
static const float flt_neg_twelfth_pi = -0.2617994f;
static const float flt_quarter_pi = 0.7853982f;
extern const float d2_CannonBarrelBasePos[3];
/* Limits of the barrel pitch, in radians. */
static const float d3_CannonPitchMin = -0.61086524f;
static const float d3_CannonPitchMax = 0.78539819f;
static const float d3_CannonPitchRest = 0.0f;

__inline static void vec_scale(float* d, const float* a, float s)
{
	d[0] = s * a[0];
	d[1] = s * a[1];
	d[2] = s * a[2];
}

__inline static void vec_add(float* d, const float* b)
{
	d[0] += b[0];
	d[1] += b[1];
	d[2] += b[2];
}

/* ADDRESS: GOLDTL 0x00587a50 */
/* ADDRESS: GOLDDETL 0x0056d710 */
/* ADDRESS: GOLDDE 0x0057f0e0 */
void d3_UpdateCannonAimCamera(D2_CANNON_STATE* o)
{
	float delta[4];
	float pos[4];
	float f;
	float d1;
	float iv_scale;
	float u;
	int i;
	const float* base = d2_CannonBarrelBasePos;

	{
		float rot[4];
		void** p;

		rot[1] = o->f_14.f32;
		rot[2] = 0.0f;
		rot[0] = 0.0f;
		d3_SetObjectRotation(o->f_98, rot);

		rot[0] = o->f_10.f32;
		rot[2] = 0.0f;
		rot[1] = 0.0f;
		p = (void**) &o->f_8c;
		i = 3;
		do {
			d3_SetObjectRotation(*p, rot);
			p++;
			i--;
		} while (i);
	}

	{
		float rot[4] = {0.0f, 0.0f, 0.0f};
		float m[16];
		void* c;

		c = d3_GetDefaultParticleColor();
		TRANSPOSE_MATRIX(m, ((struct D3_CANNON_CAMERA_NODE*) o->f_98)->worldMatrix);
		rot[1] = d3_WrapYawDelta((int) d3_UnitAxisVectors, (int) c) - flt_half_pi - o->f_14.f32;
		rot[0] = rot[2] = 0.0f;
		d3_SetObjectRotation(o->f_9c, rot);
	}

	if (o->f_7c == 0) {
		d3_UpdateCannonAimMatrices((char*) o);
	}

	{
		float v[4];

		pos[0] = ((struct D3_CANNON_CAMERA_NODE*) o->f_98)->worldMatrix[0] * d3_UnitAxisVectors[0] +
				 ((struct D3_CANNON_CAMERA_NODE*) o->f_98)->worldMatrix[4] * d3_UnitAxisVectors[1] +
				 ((struct D3_CANNON_CAMERA_NODE*) o->f_98)->worldMatrix[8] * d3_UnitAxisVectors[2];
		pos[1] = ((struct D3_CANNON_CAMERA_NODE*) o->f_98)->worldMatrix[1] * d3_UnitAxisVectors[0] +
				 ((struct D3_CANNON_CAMERA_NODE*) o->f_98)->worldMatrix[5] * d3_UnitAxisVectors[1] +
				 ((struct D3_CANNON_CAMERA_NODE*) o->f_98)->worldMatrix[9] * d3_UnitAxisVectors[2];
		pos[2] = ((struct D3_CANNON_CAMERA_NODE*) o->f_98)->worldMatrix[2] * d3_UnitAxisVectors[0] +
				 ((struct D3_CANNON_CAMERA_NODE*) o->f_98)->worldMatrix[6] * d3_UnitAxisVectors[1] +
				 ((struct D3_CANNON_CAMERA_NODE*) o->f_98)->worldMatrix[10] * d3_UnitAxisVectors[2];
		d3_NormalizeVector(pos);

		v[0] = pos[0] * 30.0f;
		v[1] = pos[1] * 30.0f;
		v[2] = pos[2] * 30.0f;
		pos[0] = o->f_10.f32;
		pos[1] = o->f_14.f32;
		pos[2] = o->f_18.f32;
		v[0] = o->f_0 - v[0];
		v[1] = o->f_4 - v[1];
		v[2] = o->f_8 - v[2];
		v[1] = v[1] + 20.0f;

		d1 = (pos[0] - d3_CannonPitchMin) / (d3_CannonPitchMax - d3_CannonPitchMin);
		f = (pos[0] - flt_neg_twelfth_pi) / (flt_quarter_pi - flt_neg_twelfth_pi);
		iv_scale = (float) d2_GetControlValue(o->f_b4) * 0.01f;
		u = (0.5f - 0.25f * iv_scale) * f;
		v[1] = (u * o->f_20 + d1) * 30.0f + v[1];
		u = 1.0f - o->f_20;
		u = (float) sqrt(u) * 0.3f + u * 0.7f;
		u = u + iv_scale * o->f_20 * 0.5f;
		pos[0] = u * (d3_CannonPitchRest - d3_CannonPitchMin) * f + d3_CannonPitchMin;

		delta[0] = o->f_24;
		delta[1] = o->f_28;
		delta[2] = o->f_2c;
		vec_scale(delta, delta, (f * ((iv_scale * f * 0.5f + 1.0f) * 1450.0f) + 50.0f) * o->f_20);
		v[0] = delta[0] + v[0];
		v[1] = delta[1] + v[1];
		v[2] = delta[2] + v[2];
		d3_SetNodePosition(d3_ActiveCamera, v);
		d3_SetObjectRotation(d3_ActiveCamera, pos);
	}

	if (o->f_7c == 0) {
		d3_UpdateCannonAimMatrices((char*) o);
	}
	if (o->f_7c != 0) {
		if (o->f_78.u32 + 0x54 <= o->f_6c.u32) {
			o->f_78.s32 = o->f_7c = 0;
			d3_SetNodePosition(o->f_9c, (float*) base);
		}
		else {
			float w[4];

			if (o->f_78.u32 + 4 > o->f_6c.u32) {
				f = (float) (o->f_6c.u32 - o->f_78.u32) * 0.25f;
			}
			else {
				u = 1.0f - (float) (o->f_6c.u32 - o->f_78.u32 - 4) * 0.0125f;
				f = u * u;
			}
			pos[0] = o->f_24;
			pos[2] = o->f_2c;
			pos[1] = 0.0f;
			d3_NormalizeVector(pos);
			u = 1.0f;
			if (o->f_10.f32 > 0.0f) {
				u = 1.0f - o->f_10.f32 / d3_CannonPitchMax;
			}
			pos[0] = (float) (u * f * 50.0f) * pos[0];
			pos[1] = (float) (u * f * 50.0f) * pos[1];
			pos[2] = (float) (u * f * 50.0f) * pos[2];
			pos[0] = o->f_0 - pos[0];
			pos[1] = o->f_4 - pos[1];
			pos[2] = o->f_8 - pos[2];
			d3_SetNodePosition(o->f_98, pos);
			w[0] = d3_UnitAxisVectors[0];
			w[1] = d3_UnitAxisVectors[1];
			w[2] = d3_UnitAxisVectors[2];
			w[0] = (float) (u * f * 50.0f) * w[0];
			w[1] = (float) (u * f * 50.0f) * w[1];
			w[2] = (float) (u * f * 50.0f) * w[2];
			vec_add(w, base);
			d3_SetNodePosition(o->f_9c, w);
			return;
		}
	}
	d3_SetNodePosition(o->f_98, (float*) o);
}
