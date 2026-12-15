#include "Develop/Units/d3/d3_object.h"
float* __stdcall D3DXMatrixMultiplyDispatch(float*, const float*, const float*);


/* Samples a model's current animation blend: interpolated position and the
 * combined rotation angles. */
/* ADDRESS: GOLDTL 0x004151d0 */
int d3_SampleAnimationBlend(char* obj, float* pos, float* rot)
{
	int* blend;
	float rot0[3];
	float rot1[3];
	float pos0[4];
	float pos1[4];
	float m1[16];
	float m0[16];
	float m[16];

	if (*(char**) (obj + 0x1ec) == 0 || *(int*) (*(char**) (obj + 0x1ec) + 0x484) == 0) {
		pos[0] = 0.0f;
		pos[1] = 0.0f;
		pos[2] = 0.0f;
		rot[0] = 0.0f;
		rot[1] = 0.0f;
		rot[2] = 0.0f;
		return 1;
	}
	blend = (int*) (*(char**) (obj + 0x1ec) + 0x41c);
	d3_ReadAnimFramePose(obj, blend, blend[0], pos0, rot0);
	d3_ReadAnimFramePose(obj, blend, blend[1], pos1, rot1);
	d3_LerpVec3(pos0, pos1,
	    (float) blend[2] / *(int*) (*(char**) (blend[0x1a] + 0x15c) + blend[0] * 0xc0 + 4), pos);
	d3_BuildEulerRotationMatrix(rot0, m0);
	d3_BuildEulerRotationMatrix(rot1, m1);
	D3DXMatrixMultiplyDispatch(m, m0, m1);
	d3_MatrixToEulerAngles(m, rot);
	return 1;
}
/* Layout scaffolding: shifts the next source object to its reference
 * VA. 0x90 filler, not reconstruction. Layout filler only. */
#pragma data_seg(".text")

