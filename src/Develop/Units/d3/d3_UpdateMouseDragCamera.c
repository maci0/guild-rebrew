#include <math.h>
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d3/d3_object.h"
/* Scene camera; inferred owner in d3_camera.h. */

extern double dbl_two_pi;
extern double dbl_2_5;
extern double dbl_neg_1_0;
extern float flt_0_0;
extern char g_14cf70f;
extern float flt_0_0025;

float* __stdcall D3DXMatrixTranspose(float*, const float*);
void __cdecl d3_SetObjectRotation(char*, float*);
void __cdecl d3_SetNodePosition(char*, float*);

/* ADDRESS: GOLDTL 0x0052b230 */
int __cdecl d3_UpdateMouseDragCamera(void)
{
	float m[16];
	float d[4];
	float b[4];
	float v[4];
	float sc;
	float y;
	short my;
	short mx;
	char* p;
	int i;
	int r;

	mx = *(short*) io_PolledCursorState;
	my = io_PolledCursorY;
	r = 0;
	i = io_MiddleButtonHeld;
	if (i != 0 && *(int*) 0x774740 == 0) {
		*(int*) 0x774738 = mx;
		*(int*) 0x774740 = 1;
		*(int*) 0x77473c = my;
	}
	if (io_LeftButtonHeld != 0 && d3_ActiveCamera != 0) {
		p = d3_ActiveCamera;
		if (i != 0) {
			if (g_14cf70f != 0) {
				d[0] = (float) ((int) my - *(int*) 0x77473c) * flt_0_0025 + *(float*) (p + 0x84);
				*(float*) 0x7e26f0 = d[0];
				*(float*) 0x7e26f4 = *(float*) (p + 0x88);
				*(float*) 0x7e26f8 = *(float*) (p + 0x8c);
				*(float*) 0x7e26f0 = fmod(*(float*) 0x7e26f0, 6.2831854820251465);
			} else {
				*(float*) 0x7e26f0 = *(float*) (p + 0x84);
				*(float*) 0x7e26f4 = *(float*) (p + 0x88) - (float) ((int) mx - *(int*) 0x774738) * flt_0_0025;
				*(float*) 0x7e26f8 = *(float*) (p + 0x8c);
				*(float*) 0x7e26f4 = fmod(*(float*) 0x7e26f4, 6.2831854820251465);
			}
			d3_SetObjectRotation(p, (float*) 0x7e26f0);
			p = d3_ActiveCamera;
			if (main_FrameLoopDepth == main_BaseFrameLoopDepth && (*(int*) &d2_VisitedBuilding == 0 || *(int*) &d2_InteriorBuilding != 0)) {
				*(int*) &d3_CameraTargetRotation = *(int*) (p + 0x84);
				*(int*) &d3_CameraTargetRotY = *(int*) (p + 0x88);
				*(int*) &d3_CameraTargetRotZ = *(int*) (p + 0x8c);
				*(int*) &d3_SavedCameraPos = *(int*) (p + 0x4c);
				*(int*) &d3_SavedCameraPosY = *(int*) (p + 0x50);
				*(int*) &d3_SavedCameraPosZ = *(int*) (p + 0x54);
			}
			*(int*) 0x774738 = *(short*) io_PolledCursorState;
			*(int*) 0x77473c = io_PolledCursorY;
			i = io_MiddleButtonHeld;
			r = 1;
		}
	}
	p = d3_ActiveCamera;
	if (i == 0) {
		if (*(int*) 0x774740 != 0) {
			*(int*) 0x774740 = 0;
			return 0;
		}
	}
	if (p == 0) {
		return r;
	}
	if (i == 0) {
		return r;
	}
	if (io_LeftButtonHeld != 0) {
		return r;
	}
	D3DXMatrixTranspose(m, (const float*) (p + 0x18c));
	d[0] = ((int) *(short*) io_PolledCursorState - *(int*) 0x774738);
	d[1] = d[0] * flt_0_0;
	d[2] = d[1];
	v[0] = m[8] * d[2] + m[4] * d[1] + m[0] * d[0];
	v[1] = m[9] * d[2] + m[5] * d[1] + m[1] * d[0];
	v[2] = m[10] * d[2] + m[6] * d[1] + m[2] * d[0];
	if (g_14cf70f != 0) {
		b[1] = ((double) (*(int*) 0x77473c - (int) io_PolledCursorY) * dbl_2_5);
		b[0] = ((double) b[1] * 0.0);
		b[2] = ((double) b[1] * 0.0);
		v[0] = v[0] + b[0];
		v[1] = v[1] + b[1];
		v[2] = v[2] + b[2];
		v[0] = v[0] + *(float*) (p + 0x4c);
		v[1] = v[1] + *(float*) (p + 0x50);
		v[2] = v[2] + *(float*) (p + 0x54);
	} else {
		y = ((double) ((int) io_PolledCursorY - *(int*) 0x77473c) * dbl_2_5);
		d[0] = ((double) y * 0.0);
		d[1] = ((double) y * 0.0);
		d[2] = ((double) y * dbl_neg_1_0);
		b[0] = m[8] * d[2] + m[4] * d[1] + m[0] * d[0];
		b[1] = m[9] * d[2] + m[5] * d[1] + m[1] * d[0];
		b[2] = m[10] * d[2] + m[6] * d[1] + m[2] * d[0];
		sc = sqrt(((b[2] * b[2] + b[1] * b[1]) + b[0] * b[0]));
		v[0] = b[0] + v[0];
		v[2] = b[2] + v[2];
		sc = sc / (float) sqrt((v[2] * v[2] + v[0] * v[0]));
		v[0] = v[0] * sc;
		v[1] = flt_0_0 * sc;
		v[2] = v[2] * sc;
		v[0] = v[0] + *(float*) (p + 0x4c);
		v[1] = v[1] + *(float*) (p + 0x50);
		v[2] = v[2] + *(float*) (p + 0x54);
		*(int*) &v[1] = *(int*) (p + 0x50);
	}
	r = CompareVector3WithinTolerance((float*) 0x773e04, v, 0.1f);
	if (r == 0) {
		d3_SetNodePosition(d3_ActiveCamera, v);
		if (main_FrameLoopDepth == main_BaseFrameLoopDepth && (*(int*) &d2_VisitedBuilding == 0 || *(int*) &d2_InteriorBuilding != 0)) {
			p = d3_ActiveCamera;
			*(int*) &d3_CameraTargetRotation = *(int*) (p + 0x84);
			*(int*) &d3_CameraTargetRotY = *(int*) (p + 0x88);
			*(int*) &d3_CameraTargetRotZ = *(int*) (p + 0x8c);
			*(int*) &d3_SavedCameraPos = *(int*) (p + 0x4c);
			*(int*) &d3_SavedCameraPosY = *(int*) (p + 0x50);
			*(int*) &d3_SavedCameraPosZ = *(int*) (p + 0x54);
		}
	}
	*(int*) 0x773e08 = *(int*) &v[1];
	*(int*) 0x773e0c = *(int*) &v[2];
	*(int*) 0x773e04 = *(int*) v;
	*(int*) 0x773e10 = *(int*) &v[3];
	*(int*) 0x774738 = *(short*) io_PolledCursorState;
	*(int*) 0x77473c = io_PolledCursorY;
	return 1;
}
