#include "Develop/Units/d3/d3_camera.h"

float* __stdcall D3DXMatrixTranspose(float* out, const float* in);

/* Camera position plus a step of -amount along the view axis. */
/* ADDRESS: GOLDTL 0x004131e0 */

void d3_CalcCameraViewOffset(float* out, float amount)
{
	float eye[4];
	float dir[4];
	float step[4];
	float m[16];
	char* base;

	base = d3_ActiveCamera;
	eye[0] = *(float*) (base + 0x4c);
	eye[1] = *(float*) (base + 0x50);
	eye[2] = *(float*) (base + 0x54);
	D3DXMatrixTranspose(m, (float*) (base + 0x18c));
	amount = -amount;
	dir[0] = 0.0f;
	dir[1] = 0.0f;
	dir[2] = 1.0f;
	dir[0] *= amount;
	dir[1] *= amount;
	dir[2] *= amount;
	step[0] = m[0] * dir[0] + m[4] * dir[1] + m[8] * dir[2];
	step[1] = m[1] * dir[0] + m[5] * dir[1] + m[9] * dir[2];
	step[2] = m[2] * dir[0] + m[6] * dir[1] + m[10] * dir[2];
	out[0] = step[0] + eye[0];
	out[1] = step[1] + eye[1];
	out[2] = step[2] + eye[2];
}
