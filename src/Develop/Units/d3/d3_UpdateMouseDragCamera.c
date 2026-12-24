extern int d3_CameraDragLastX;
extern int d3_CameraDragLastY;
extern int d3_CameraDragActive;
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d3/d3_object.h"

#include <math.h>
extern float d3_MouseDragRotation[3];
/* Scene camera; inferred owner in d3_camera.h. */

extern char io_TabKeyDown;

typedef struct {
	float x;
	float y;
	float z;
	float w;
} DragVector4;

extern DragVector4 g_773e04;

float* __stdcall D3DXMatrixTranspose(float*, const float*);
void d3_SetObjectRotation(char*, float*);
void d3_SetNodePosition(char*, float*);

__inline static void v3add(DragVector4* o, DragVector4* a, DragVector4* c)
{
	o->x = a->x + c->x;
	o->y = a->y + c->y;
	o->z = a->z + c->z;
}

__inline static float v3len(DragVector4* a)
{
	return (float) sqrt(a->z * a->z + a->y * a->y + a->x * a->x);
}

/* ADDRESS: GOLDTL 0x0052b230 */
int d3_UpdateMouseDragCamera(void)
{
	float m[16];
	float d[4];
	float b[4];
	DragVector4 v;
	double sc;
	float y;
	float len;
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
				d[0] = (float) ((int) my - d3_CameraDragLastY) * 0.0025f + *(float*) (p + 0x84);
				*(float*) d3_MouseDragRotation = d[0];
				sc = (double) *(float*) (p + 0x88);
				*(float*) ((char*) d3_MouseDragRotation + 0x4) = (float) sc;
				sc = (double) *(float*) (p + 0x8c);
				*(float*) ((char*) d3_MouseDragRotation + 0x8) = (float) sc;
				*(float*) d3_MouseDragRotation = fmod(*(float*) d3_MouseDragRotation, 6.2831854820251465);
			}
			else {
				d[0] = (float) (double) *(float*) (p + 0x84);
				i = (int) mx - d3_CameraDragLastX;
				*(float*) d3_MouseDragRotation = d[0];
				*(float*) ((char*) d3_MouseDragRotation + 0x4) = *(float*) (p + 0x88) - (float) i * 0.0025f;
				sc = (double) *(float*) (p + 0x8c);
				*(float*) ((char*) d3_MouseDragRotation + 0x8) = (float) sc;
				*(float*) ((char*) d3_MouseDragRotation + 0x4) =
					fmod(*(float*) ((char*) d3_MouseDragRotation + 0x4), 6.2831854820251465);
			}
			d3_SetObjectRotation(p, (float*) d3_MouseDragRotation);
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
		sc = (double) ((int) *(short*) io_PolledCursorState - d3_CameraDragLastX);
		d[0] = (float) sc;
		d[1] = (float) sc * 0.0f;
		d[2] = (float) sc * 0.0f;
		v.x = m[8] * d[2] + m[4] * d[1] + m[0] * d[0];
		v.y = m[9] * d[2] + m[5] * d[1] + m[1] * d[0];
		v.z = m[10] * d[2] + m[6] * d[1] + m[2] * d[0];
		if (io_TabKeyDown != 0) {
			sc = ((double) (d3_CameraDragLastY - (int) io_PolledCursorY) * 2.5);
			b[0] = ((double) sc * 0.0);
			b[1] = (float) sc;
			b[2] = ((double) sc * 0.0);
			v3add(&v, (DragVector4*) b, &v);
			v.x = v.x + *(float*) (d3_ActiveCamera + 0x4c);
			v.y = v.y + *(float*) (d3_ActiveCamera + 0x50);
			v.z = v.z + *(float*) (d3_ActiveCamera + 0x54);
		}
		else {
			y = ((double) ((int) io_PolledCursorY - d3_CameraDragLastY) * 2.5);
			d[0] = ((double) y * 0.0);
			d[1] = ((double) y * 0.0);
			d[2] = ((double) y * -1.0);
			b[0] = m[0] * d[0] + m[4] * d[1] + m[8] * d[2];
			b[1] = m[1] * d[0] + m[5] * d[1] + m[9] * d[2];
			b[2] = m[2] * d[0] + m[6] * d[1] + m[10] * d[2];
			y = v3len((DragVector4*) b);
			v3add(&v, (DragVector4*) b, &v);
			v.y = 0.0f;
			len = (float) sqrt((v.z * v.z + v.x * v.x));
			v.x *= y / len;
			v.y *= y / len;
			v.z *= y / len;
			v.x = v.x + *(float*) (d3_ActiveCamera + 0x4c);
			v.y = v.y + *(float*) (d3_ActiveCamera + 0x50);
			v.z = v.z + *(float*) (d3_ActiveCamera + 0x54);
			v.y = *(float*) (d3_ActiveCamera + 0x50);
		}
		r = CompareVector3WithinTolerance((float*) &g_773e04, (float*) &v, 0.1f);
		if (r == 0) {
			d3_SetNodePosition(d3_ActiveCamera, (float*) &v);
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
		g_773e04 = v;
		d3_CameraDragLastX = *(short*) io_PolledCursorState;
		d3_CameraDragLastY = io_PolledCursorY;
		r = 1;
	}
	return r;
}
