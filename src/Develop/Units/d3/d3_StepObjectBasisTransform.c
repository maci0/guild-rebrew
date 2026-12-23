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

/* Project one entity point through the active camera basis.  The view matrix
 * is built from the entity's own view object (or from the pass-through view
 * when the entity has none), the direction vector is rotated into that basis
 * and both out-points receive the tracker and the position marker. */
/* ADDRESS: GOLDTL 0x00448cc0 */
int d3_StepObjectBasisTransform(D3_OBJECT_VIEW_TL* self, float* dir, float* pos, void* view, float* outA, float* outB)
{
	float x;
	float t[3];
	float z;
	float len;
	unsigned char same;
	float ang;
	unsigned char valid;
	unsigned char written;
	float m[16];
	float y = flt_0_0;
	unsigned char flag;
	unsigned char axis_z = 2;
	float v[4];
	float p[16];
	float q[16];
	float r[16];

	v[0] = 0.0f;
	v[1] = 0.0f;
	v[2] = 0.0f;
	v[3] = 0.0f;
	same = (CompareVector3WithinTolerance(dir, v, 0.001f) == 0);
	written = 0;
	valid = (CompareVector3WithinTolerance(pos, v, 0.001f) == 0 && self->flags2.s32 != 0);
	flag = 0;
	if (self->eltern.s32 != 0) {
		d3_ComposeObserverMatrix(self->eltern.vp, ((self->flags0.u8 & 0x20) ? 0 : view), 1, p);
		D3DXMatrixTranspose(m, p);
	}
	else {
		D3DXMatrixTranspose(m, (float*) ((unsigned char*) view + 0x18c));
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
				t[0] = m[0] * d3_UnitAxisVectors[0] + m[4] * d3_UnitAxisVectors[1] + m[8] * d3_UnitAxisVectors[2];
				t[2] = m[2] * d3_UnitAxisVectors[0] + m[6] * d3_UnitAxisVectors[1] + m[10] * d3_UnitAxisVectors[2];
				t[1] = 0.0f;
				len = sqrt(t[0] * t[0] + t[2] * t[2]);
				if (len < 0.1f) {
					t[1] = dir[1];
					x = dir[0] * m[0] + (t[1] * m[4]) + (0.0f * m[8]);
					t[0] = dir[0];
					z = t[1] * m[6] + t[0] * m[2] + 0.0f * m[10];
				}
				else {
					ang = -d3_WrapYawDelta((float*) d3_UnitAxisVectors, t);
					t[2] = (dir[1]);
					t[0] = dir[0];
					x = (float) cos(ang) * t[0] + (float) sin(ang) * t[axis_z];
					z = (float) cos(ang) * t[2] - (float) sin(ang) * t[0];
				}
				written = 1;
				outA[0] = x + self->positionX.f32;
				outA[1] = self->positionY.f32;
				outA[2] = z + self->positionZ.f32;
				outA[1] = dir[2] + outA[1];
			}
			else {
				x = m[8] * dir[2];
				x += m[0] * dir[0];
				x += m[4] * dir[1];
				t[0] = x;
				y = m[9] * dir[2];
				y += m[1] * dir[0];
				y += m[5] * dir[1];
				t[1] = y;
				z = m[10] * dir[2];
				z += m[2] * dir[0];
				z += m[6] * dir[1];
				t[2] = z;
				written = 1;
				outA[0] = t[0] + self->positionX.f32;
				outA[1] = t[1] + self->positionY.f32;
				outA[2] = t[2] + self->positionZ.f32;
			}
		}
	}
	else {
		if (same) {
			x = m[8] * dir[2];
			x += m[0] * dir[0];
			x += m[4] * dir[1];
			t[0] = x;
			y = m[9] * dir[2];
			y += m[1] * dir[0];
			y += m[5] * dir[1];
			t[1] = y;
			z = m[10] * dir[2];
			z += m[2] * dir[0];
			z += m[6] * dir[1];
			t[2] = z;
			written = 1;
			outA[0] = t[0] + self->positionX.f32;
			outA[1] = t[1] + self->positionY.f32;
			outA[2] = t[2] + self->positionZ.f32;
		}
		if (valid) {
			d3_ComposeObserverMatrix(self, ((self->flags0.u8 & 0x20) ? 0 : view), 1, p);
			d3_BuildEulerRotationMatrix(pos, r);
			D3DXMatrixMultiply(q, p, r);
			if (!(self->flags0.u8 & 0x20)) {
				D3DXMatrixMultiply(p, q, m);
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
