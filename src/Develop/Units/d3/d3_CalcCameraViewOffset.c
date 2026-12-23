#include "Develop/Units/d3/d3_camera.h"
extern float flt_0_0;

float* __stdcall D3DXMatrixTranspose(float* out, const float* in);

/* 0x24 bytes between the camera vector and the matrix keep the matrix
 * at [esp+0x30] inside a 0x70-byte frame. */
/* SIZE 0x64 */
struct D3_CAMERA_TRANSPOSE_BLK {
	char hole[0x24];
	float m[16];
};

/* Camera position plus the view matrix at +0x18c applied to
 * (scale, scale, -amount), with scale = -amount * the float at 0x6628a8. */
/* ADDRESS: GOLDTL 0x004131e0 */

void d3_CalcCameraViewOffset(float* out, float amount)
{
	unsigned char eye_offset = 4;
	float cam[3];
	struct D3_CAMERA_TRANSPOSE_BLK blk;
	float neg;
	float scale;
	float a, x;
	char* base;

	base = d3_ActiveCamera;
	cam[0] = *(float*) (base + 0x4c);
	cam[1] = *(float*) (base + 0x50);
	cam[2] = *(float*) (base + 0x54);
	D3DXMatrixTranspose(blk.m, (float*) (base + 0x18c));
	neg = -amount;
	scale = neg * flt_0_0;
	*(volatile float*) (blk.hole + 4) = scale;
	a = blk.m[8] * neg;
	a = a + blk.m[4] * scale;
	a = a + blk.m[0] * *(float*) (blk.hole + 4);
	*(volatile float*) (blk.hole + 0x14) = a;
	a = blk.m[9] * neg;
	a = a + blk.m[5] * scale;
	a = a + blk.m[1] * *(float*) (blk.hole + 4);
	*(volatile float*) (blk.hole + 0x18) = a;
	x = blk.m[2] * *(volatile float*) (blk.hole + eye_offset) + (blk.m[10] * neg + blk.m[6] * scale);
	out[0] = *(volatile float*) (blk.hole + 0x14) + cam[0];
	out[1] = *(volatile float*) (blk.hole + 0x18) + cam[1];
	out[2] = x + cam[2];
}
