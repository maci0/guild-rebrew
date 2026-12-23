extern int d3_CameraDragLastX;
extern int d3_CameraDragLastY;
extern int d3_CameraDragActive;
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d3/d3_object.h"

#include <math.h>
/* Scene camera; inferred owner in d3_camera.h. */

extern double dbl_2_5;
extern double dbl_neg_1_0;
extern char io_TabKeyDown;
extern float flt_0_0025;

float* __stdcall D3DXMatrixTranspose(float*, const float*);
void d3_SetObjectRotation(char*, float*);
void d3_SetNodePosition(char*, float*);

/* ADDRESS: GOLDTL 0x0052b230 */
int d3_UpdateMouseDragCamera(void)
{
	float m[16];
	float b[4];
	float y;
	float v[4];
	double sc;
	float d[4];
	short my;
	short mx;
	char* p;
	int i;
	int r;

	r = 0;
	my = io_PolledCursorY;
	mx = *(short*) io_PolledCursorState;
	if (io_MiddleButtonHeld != 0 && d3_CameraDragActive == 0) {
		d3_CameraDragLastX = mx;
		d3_CameraDragActive = 1;
		d3_CameraDragLastY = my;
	}
	if (io_LeftButtonHeld != 0) {
		p = d3_ActiveCamera;
		if (p != 0 && io_MiddleButtonHeld != 0) {
			if (io_TabKeyDown != 0) {
				d[0] = (float) ((int) my - d3_CameraDragLastY) * flt_0_0025 + *(float*) (p + 0x84);
				*(float*) 0x7e26f0 = d[0];
				sc = (double) *(float*) (p + 0x88);
				*(float*) 0x7e26f4 = (float) sc;
				sc = (double) *(float*) (p + 0x8c);
				*(float*) 0x7e26f8 = (float) sc;
				*(float*) 0x7e26f0 = fmod(*(float*) 0x7e26f0, 6.2831854820251465);
			}
			else {
				sc = (double) *(float*) (p + 0x84);
				*(float*) 0x7e26f4 = *(float*) (p + 0x88) - (float) ((int) mx - d3_CameraDragLastX) * flt_0_0025;
				*(float*) 0x7e26f0 = (float) sc;
				sc = (double) *(float*) (p + 0x8c);
				*(float*) 0x7e26f8 = (float) sc;
				*(float*) 0x7e26f4 = fmod(*(float*) 0x7e26f4, 6.2831854820251465);
			}
			d3_SetObjectRotation(p, (float*) 0x7e26f0);
			p = d3_ActiveCamera;
			if (main_FrameLoopDepth == main_BaseFrameLoopDepth &&
				(*(int*) &d2_VisitedBuilding == 0 || *(int*) &d2_InteriorBuilding != 0)) {
				*(int*) &d3_CameraTargetRotation = *(int*) (p + 0x84);
				*(int*) &d3_CameraTargetRotY = *(int*) (p + 0x88);
				*(int*) &d3_CameraTargetRotZ = *(int*) (p + 0x8c);
				*(int*) &d3_SavedCameraPos = *(int*) (p + 0x4c);
				*(int*) &d3_SavedCameraPosY = *(int*) (p + 0x50);
				*(int*) &d3_SavedCameraPosZ = *(int*) (p + 0x54);
			}
			d3_CameraDragLastX = *(short*) io_PolledCursorState;
			d3_CameraDragLastY = io_PolledCursorY;
			r = 1;
		}
	}
	else {
		p = d3_ActiveCamera;
	}
	if (io_MiddleButtonHeld == 0 && d3_CameraDragActive != 0) {
		d3_CameraDragActive = 0;
		return 0;
	}
	if (p != 0 && io_MiddleButtonHeld != 0 && io_LeftButtonHeld == 0) {
		p += 0x18c;
		D3DXMatrixTranspose(m, (float*) p);
		d[0] = (float) ((int) *(short*) io_PolledCursorState - d3_CameraDragLastX);
		d[1] = d[0] * 0.0f;
		d[2] = d[0] * 0.0f;
		v[0] = m[8] * d[2] + m[4] * d[1] + m[0] * d[0];
		v[1] = m[9] * d[2] + m[5] * d[1] + m[1] * d[0];
		v[2] = m[10] * d[2] + m[6] * d[1] + m[2] * d[0];
		if (io_TabKeyDown != 0) {
			sc = ((double) (d3_CameraDragLastY - (int) io_PolledCursorY) * dbl_2_5);
			b[0] = ((double) sc * 0.0);
			b[1] = (float) sc;
			b[2] = ((double) sc * 0.0);
			v[0] = v[0] + b[0];
			v[1] = v[1] + b[1];
			v[2] = v[2] + b[2];
			v[0] = v[0] + *(float*) (d3_ActiveCamera + 0x4c);
			v[1] = v[1] + *(float*) (d3_ActiveCamera + 0x50);
			v[2] = v[2] + *(float*) (d3_ActiveCamera + 0x54);
		}
		else {
			y = ((double) ((int) io_PolledCursorY - d3_CameraDragLastY) * dbl_2_5);
			d[0] = ((double) y * 0.0);
			d[1] = ((double) y * 0.0);
			d[2] = ((double) y * dbl_neg_1_0);
			b[0] = m[0] * d[0] + m[4] * d[1] + m[8] * d[2];
			b[1] = m[1] * d[0] + m[5] * d[1] + m[9] * d[2];
			b[2] = m[2] * d[0] + m[6] * d[1] + m[10] * d[2];
			sc = sqrt(((b[2] * b[2] + b[1] * b[1]) + b[0] * b[0]));
			v[0] = b[0] + v[0];
			v[2] = b[2] + v[2];
			sc /= sqrt((v[2] * v[2] + v[0] * v[0]));
			v[0] *= (float) sc;
			v[1] = 0.0f * (float) sc;
			v[2] *= (float) sc;
			v[0] = v[0] + *(float*) (d3_ActiveCamera + 0x4c);
			v[1] = v[1] + *(float*) (d3_ActiveCamera + 0x50);
			v[2] = v[2] + *(float*) (d3_ActiveCamera + 0x54);
			*(int*) &v[1] = *(int*) (d3_ActiveCamera + 0x50);
		}
		r = CompareVector3WithinTolerance((float*) 0x773e04, v, 0.1f);
		if (r == 0) {
			d3_SetNodePosition(d3_ActiveCamera, v);
			if (main_FrameLoopDepth == main_BaseFrameLoopDepth &&
				(*(int*) &d2_VisitedBuilding == 0 || *(int*) &d2_InteriorBuilding != 0)) {
				p = d3_ActiveCamera;
				*(int*) &d3_CameraTargetRotation = *(int*) (p + 0x84);
				*(int*) &d3_CameraTargetRotY = *(int*) (p + 0x88);
				*(int*) &d3_CameraTargetRotZ = *(int*) (p + 0x8c);
				*(int*) &d3_SavedCameraPos = *(int*) (p + 0x4c);
				*(int*) &d3_SavedCameraPosY = *(int*) (p + 0x50);
				*(int*) &d3_SavedCameraPosZ = *(int*) (p + 0x54);
			}
		}
		i = *(int*) &v[1];
		r = *(int*) &v[2];
		*(int*) 0x773e08 = i;
		d3_CameraDragLastX = *(short*) io_PolledCursorState;
		*(int*) 0x773e04 = *(int*) v;
		d3_CameraDragLastX = *(short*) io_PolledCursorState;
		*(int*) 0x773e0c = r;
		d3_CameraDragLastY = io_PolledCursorY;
		*(int*) 0x773e10 = *(int*) &v[3];
		*(int*) 0x773e0c = r;
		r = 1;
	}
	return r;
}
