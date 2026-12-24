#include "Develop/Units/d3/d3_object_view_tl.h"

#include <math.h>
extern int CompareVector3WithinTolerance(float*, float*, float);
extern void d3_ComposeObserverMatrix(void*, void*, int, float*);
extern float* __stdcall D3DXMatrixTranspose(float*, const float*);
extern float d3_WrapYawDelta(float*, float*);
extern void d3_BuildEulerRotationMatrix(float*, float*);
extern float* __stdcall D3DXMatrixMultiply(float*, const float*, const float*);
extern void d3_MatrixToEulerAngles(float*, float*);
extern char d3_QuadViewEnabled;
#include "Develop/DieGildeAddOn/game/game_data.h"
extern char* d3_MegaCamera;
extern const float d3_UnitAxisVectors[3];

typedef struct STEP_VEC4 {
	float x;
	float y;
	float z;
	float w;
} STEP_VEC4;

/* Project one entity point through the active camera basis.  The view matrix
 * is built from the entity's own view object (or from the pass-through view
 * when the entity has none), the direction vector is rotated into that basis
 * and both out-points receive the tracker and the position marker. */
/* ADDRESS: GOLDTL 0x00448cc0 */
char d3_StepObjectBasisTransform(void* selfArg, float* dir, float* pos, void* view, float* outA, float* outB)
{
	D3_OBJECT_VIEW_TL* self = (D3_OBJECT_VIEW_TL*) selfArg;
	STEP_VEC4 t;
	STEP_VEC4 v;
	float m[4][4];
	float p[16];
	float q[16];
	float r[16];
	float x;
	float y;
	float z;
	float len;
	float s;
	float c;
	float ang;
	unsigned char same;
	unsigned char valid;
	unsigned char written;
	unsigned char flag;

	v.x = 0.0f;
	v.y = 0.0f;
	v.z = 0.0f;
	v.w = 0.0f;
	same = (CompareVector3WithinTolerance(dir, &v.x, 0.001f) == 0);
	written = 0;
	valid = (CompareVector3WithinTolerance(pos, &v.x, 0.001f) == 0 && self->flags2.s32 != 0);
	flag = 0;
	if (self->eltern.s32 != 0) {
		d3_ComposeObserverMatrix(self->eltern.vp, ((self->flags0.u8 & 0x20) ? 0 : view), 1, p);
		D3DXMatrixTranspose(m[0], p);
	}
	else {
		D3DXMatrixTranspose(m[0], (float*) ((unsigned char*) view + 0x18c));
	}
	if (self->flags2.s32 == 3) {
		if (valid) {
			outB[0] = self->rotationX.f32 + pos[0];
			outB[1] = self->rotationY.f32 + pos[1];
			outB[2] = self->rotationZ.f32 + pos[2];
			flag = 1;
		}
		if (same) {
			if (((unsigned char*) self) == *(unsigned char**) &d3_MegaCamera && d3_QuadViewEnabled == 0) {
				t.x =
					m[0][0] * d3_UnitAxisVectors[0] + m[1][0] * d3_UnitAxisVectors[1] + m[2][0] * d3_UnitAxisVectors[2];
				z = m[2][2];
				t.z = m[0][2] * d3_UnitAxisVectors[0] + m[1][2] * d3_UnitAxisVectors[1] + z * d3_UnitAxisVectors[2];
				t.y = 0.0f;
				len = sqrt(t.x * t.x + t.z * t.z);
				if (len < 0.1f) {
					y = dir[1];
					t.x = dir[0];
					t.y = y;
					x = t.x * m[0][0] + t.y * m[1][0] + 0.0f * m[2][0];
					c = t.x;
					z = t.y * m[1][2];
					z += c * m[0][2];
					z += 0.0f * m[2][2];
				}
				else {
					ang = -d3_WrapYawDelta((float*) d3_UnitAxisVectors, &t.x);
					y = dir[1];
					t.x = dir[0];
					t.z = y;
					s = (float) sin(ang);
					c = (float) cos(ang);
					x = c * t.x;
					x += s * t.z;
					z = c * t.z - s * t.x;
				}
				outA[0] = x + self->positionX.f32;
				outA[1] = self->positionY.f32;
				outA[2] = z + self->positionZ.f32;
				t.x = 0.0f;
				t.y = dir[2];
				t.z = 0.0f;
				outA[0] = t.x + outA[0];
				outA[1] = t.y + outA[1];
				outA[2] = t.z + outA[2];
			}
			else {
				x = m[2][0] * dir[2];
				x += m[0][0] * dir[0];
				x += m[1][0] * dir[1];
				t.x = x;
				y = m[2][1] * dir[2];
				y += m[0][1] * dir[0];
				y += m[1][1] * dir[1];
				t.y = y;
				z = m[2][2] * dir[2];
				z += m[0][2] * dir[0];
				z += m[1][2] * dir[1];
				t.z = z;
				outA[0] = t.x + self->positionX.f32;
				outA[1] = t.y + self->positionY.f32;
				outA[2] = t.z + self->positionZ.f32;
			}
			written = 1;
		}
	}
	else {
		if (same) {
			x = m[2][0] * dir[2];
			x += m[0][0] * dir[0];
			x += m[1][0] * dir[1];
			t.x = x;
			y = m[2][1] * dir[2];
			y += m[0][1] * dir[0];
			y += m[1][1] * dir[1];
			t.y = y;
			z = m[2][2] * dir[2];
			z += m[0][2] * dir[0];
			z += m[1][2] * dir[1];
			t.z = z;
			written = 1;
			outA[0] = t.x + self->positionX.f32;
			outA[1] = t.y + self->positionY.f32;
			outA[2] = t.z + self->positionZ.f32;
		}
		if (valid) {
			d3_ComposeObserverMatrix(self, ((self->flags0.u8 & 0x20) ? 0 : view), 1, p);
			d3_BuildEulerRotationMatrix(pos, r);
			D3DXMatrixMultiply(q, p, r);
			if (!(self->flags0.u8 & 0x20)) {
				D3DXMatrixMultiply(p, q, m[0]);
				d3_MatrixToEulerAngles(p, outB);
			}
			else {
				d3_MatrixToEulerAngles(q, outB);
			}
			flag = 1;
		}
	}
	return (flag << 1) | written;
}
/* Layout scaffolding: shifts the next source object to its reference
 * VA. 0x90 filler, not reconstruction. Layout filler only. */
#pragma data_seg(".text")
