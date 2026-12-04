#include <math.h>
#include "Develop/DieGildeAddOn/game/entity_record.h"
#include "Develop/Units/d2.v1/d2_gui.h"
/* SIZE 0xc */
typedef struct {
	float x;
	float y;
	float z;
} Vec3;

/* SIZE 0x10 */
typedef struct {
	float x;
	float y;
	float z;
	float w;
} Vec4;

/* SIZE 0x90 */
typedef struct View {
	char pad0[0x4c];
	Vec3 pos;
	char pad58[0x84 - 0x58];
	Vec3 rot;
	char pad90[0x18c - 0x90];
	float mat[16];
} View;

/* SIZE 0x21c */
typedef struct {
	char pad0[0x21c];
} Entity;

extern int d3_CameraAnimating;
extern int io_MiddleButtonHeld;
extern int d3_CamPanDragActive;
extern short io_ActiveCursorX;
extern short io_ActiveCursorY;
extern int io_MouseLeftBound;
extern int CursorOsBypass;
extern int d3_CamDragRestoreCursorX;
extern int d3_CamDragLastMouseX;
extern int d3_CamDragRestoreCursorY;
extern int d3_CamDragLastMouseY;
extern int d3_CamDragSavedMouseRight;
extern int d3_CamDragSavedMouseBottom;
extern int d3_CamDragSavedMouseLeft;
extern int d3_CamDragSavedMouseTop;
extern int d3_ActiveCamera;
extern short io_PolledCursorState;
extern short io_PolledCursorY;
extern int io_LeftButtonHeld;
extern int io_MouseWheelUp;
extern int io_MouseWheelDown;
extern int d3_CamOrbitDragActive;
extern int d3_CamMovedThisFrame;
extern int d3_CamOrbitAnchorX;
extern int d3_CamOrbitAnchorY;
extern int io_OptScrollSpeed;
extern float d3_CameraHeightFraction;
extern float d3_CamOrbitStartHeightFrac;
extern float d3_CameraPitchFraction;
extern float d3_CamOrbitBaseY;
extern float d3_CamOrbitStartPitchFrac;
extern float d3_CamOrbitStartYaw;
extern float d3_CameraMinHeight;
extern float d3_CameraMinPitch;
extern float d3_CameraMaxHeight;
extern float d3_CameraMaxPitch;
extern float d3_UnitAxisVectors[3];
extern float flt_0_0;
extern float flt_0_1;
extern float flt_5_0;
extern float flt_20_0;
extern double dbl_2_div_33;
extern double dbl_0_004;
extern double dbl_1_0_alt;
extern float flt_0_0035;
extern float flt_0_0015;
extern float flt_neg_2000_div_3;
extern char* d3_ActiveScene;
extern unsigned short gm_LocalPlayerSlot;
extern float d3_CamLastTrackedPosX;
extern float d3_CamLastTrackedPosY;
extern float d3_CamLastTrackedPosZ;

void __cdecl io_SetMouseCursorPos(int, int);
int __cdecl CompareVector3WithinTolerance(float*, float*, float);
void __cdecl d3_SetNodePosition(void*, void*);
void __cdecl d3_SetObjectRotation(void*, void*);
char* __cdecl gm_GetEntityTableEntry(void*);
void __cdecl d3_SetCameraHeightFraction(float);
float* __stdcall D3DXMatrixTranspose(float*, const float*);
float __cdecl d3_WrapYawDelta(float*, float*);

/* ADDRESS: GOLDTL 0x0052c060 */
/* ADDRESS: GOLDDE 0x00514d80 */
int __cdecl d3_UpdateCameraFromMouse(void)
{
	Vec4 v;
	Vec4 q;
	Vec4 d;
	Vec3 rot;
	Vec4 pos;
	float mat[16];
	int dt;
	int n;
	int ret;
	float f;
	float ang;
	float t;
	float t2;
	short s902;
	char* ent;
	View* cam;

	if (d3_CameraAnimating != 0) {
		return 0;
	}
	cam = (View*) d3_ActiveCamera;
	s902 = io_PolledCursorY;
	if (io_MiddleButtonHeld != 0) {
		if (d3_CamPanDragActive == 0) {
			d3_CamDragRestoreCursorX = io_ActiveCursorX;
			d3_CamDragRestoreCursorY = io_ActiveCursorY;
			d3_CamDragLastMouseX = io_ActiveCursorX;
			d3_CamDragLastMouseY = io_ActiveCursorY;
			d3_CamPanDragActive = 1;
			CursorOsBypass = 0;
			d3_CamDragSavedMouseRight = d2_MouseRightBoundary;
			d3_CamDragSavedMouseBottom = d2_MouseBottomBoundary;
			d3_CamDragSavedMouseLeft = io_MouseLeftBound;
			d3_CamDragSavedMouseTop = d2_MouseTopBoundary;
			d2_MouseRightBoundary = 0x7d00;
			d2_MouseBottomBoundary = 0x7d00;
			io_MouseLeftBound = -0x7d00;
			d2_MouseTopBoundary = -0x7d00;
		}
		if (io_LeftButtonHeld == 0) {
			goto L4;
		}
		if (d3_CamOrbitDragActive == 0) {
			d3_CamOrbitDragActive = 1;
			d3_CamOrbitStartHeightFrac = d3_CameraHeightFraction;
			d3_CamOrbitAnchorX = io_PolledCursorState;
			d3_CamOrbitAnchorY = s902;
			d3_CamOrbitStartPitchFrac = d3_CameraPitchFraction;
			d3_CamOrbitBaseY = cam->pos.y - ((d3_CameraMaxHeight - d3_CameraMinHeight) * d3_CamOrbitStartHeightFrac + d3_CameraMinPitch);
			d2_MouseBottomBoundary = d3_CamOrbitAnchorY - (int) ((1.0 - d3_CamOrbitStartPitchFrac) * flt_neg_2000_div_3);
			d2_MouseTopBoundary = d3_CamOrbitAnchorY - (int) (-d3_CamOrbitStartPitchFrac * flt_neg_2000_div_3);
			d3_CamOrbitStartYaw = cam->rot.y;
		}
	}
L2:
	if (io_LeftButtonHeld != 0 && io_MiddleButtonHeld != 0) {
		goto main;
	}
L4:
	if (d3_CamOrbitDragActive != 0) {
		d3_CamOrbitDragActive = 0;
		d3_CamDragLastMouseY = s902;
		n = d3_CamDragLastMouseY - d3_CamOrbitAnchorY;
		d2_MouseRightBoundary = 0x7d00;
		d2_MouseBottomBoundary = 0x7d00;
		d3_CamOrbitStartHeightFrac = d3_CamOrbitStartHeightFrac + n * 0.004;
		d3_CamDragLastMouseX = io_PolledCursorState;
		io_MouseLeftBound = -0x7d00;
		d2_MouseTopBoundary = -0x7d00;
	}
	if (io_MiddleButtonHeld != 0) {
		goto main;
	}
	if (d3_CamPanDragActive != 0) {
		d2_MouseBottomBoundary = d3_CamDragSavedMouseBottom;
		io_MouseLeftBound = d3_CamDragSavedMouseLeft;
		d2_MouseRightBoundary = d3_CamDragSavedMouseRight;
		d2_MouseTopBoundary = d3_CamDragSavedMouseTop;
		CursorOsBypass = 1;
		d3_CamPanDragActive = 0;
		io_SetMouseCursorPos(d3_CamDragRestoreCursorX, d3_CamDragRestoreCursorY);
		d3_CamDragRestoreCursorX = 0;
		d3_CamDragRestoreCursorY = 0;
		return 0;
	}

main:
	if (cam == 0) {
		goto tail;
	}
	if (io_MiddleButtonHeld == 0) {
		goto afterFirst;
	}
	if (io_LeftButtonHeld == 0) {
		goto afterFirst;
	}
	if (d3_CamOrbitDragActive == 0) {
		goto afterFirst;
	}
	dt = io_MouseWheelDown - io_MouseWheelUp;
	f = (float) dt * 5.0f;
	f = f + s902;
	f = f - d3_CamOrbitAnchorY;
	f = f * flt_0_0015;
	d3_CameraHeightFraction = d3_CamOrbitStartHeightFrac + f;
	pos.x = cam->pos.x;
	pos.y = cam->pos.y;
	pos.z = cam->pos.z;
	pos.y = (d3_CameraMaxHeight - d3_CameraMinHeight) * d3_CameraHeightFraction + d3_CamOrbitBaseY;
	d3_CameraPitchFraction = d3_CamOrbitStartPitchFrac + f;
	rot.x = cam->rot.x;
	rot.y = cam->rot.y;
	rot.z = cam->rot.z;
	rot.x = (d3_CameraMaxPitch - d3_CameraMinPitch) * d3_CameraPitchFraction + d3_CameraMinPitch;
	rot.y = d3_CamOrbitStartYaw - ((int) io_PolledCursorState - d3_CamOrbitAnchorX) * flt_0_0035;
	if (CompareVector3WithinTolerance((float*) &cam->pos, (float*) &pos, 0.1f) == 0
	    || CompareVector3WithinTolerance((float*) &cam->rot, (float*) &rot, 0.001f) == 0) {
		d3_SetNodePosition((void*) d3_ActiveCamera, &pos);
		d3_SetObjectRotation((void*) d3_ActiveCamera, &rot);
		ent = gm_GetEntityTableEntry(((Entity *)&((ENTITY_RECORD_VIEW *)gm_EntitySlotTable)[gm_LocalPlayerSlot]));
		if (ent != 0) {
			*(float*) (ent + 0x88) = d3_CameraPitchFraction;
			*(int*) (ent + 0x8c) = *(int*) &((View*) d3_ActiveCamera)->pos.x;
			*(int*) (ent + 0x90) = *(int*) &((View*) d3_ActiveCamera)->pos.y;
			*(int*) (ent + 0x94) = *(int*) &((View*) d3_ActiveCamera)->pos.z;
			*(int*) (ent + 0x9c) = *(int*) &((View*) d3_ActiveCamera)->rot.x;
			*(int*) (ent + 0xa0) = *(int*) &((View*) d3_ActiveCamera)->rot.y;
			*(int*) (ent + 0xa4) = *(int*) &((View*) d3_ActiveCamera)->rot.z;
		}
	}
afterFirst:
	cam = (View*) d3_ActiveCamera;
	if (cam == 0) {
		goto tail;
	}
	if (d3_CamOrbitDragActive != 0) {
		goto predict;
	}
	dt = io_MouseWheelDown - io_MouseWheelUp;
	if (dt == 0) {
		goto predict;
	}
	d3_CameraHeightFraction = d3_CameraHeightFraction + (float) dt * 0.1f;
	if (d3_CameraHeightFraction > 1.0) {
		d3_CameraHeightFraction = 1.0;
	}
	if (d3_CameraHeightFraction < 0.0) {
		d3_CameraHeightFraction = 0.0;
	}
	d3_SetCameraHeightFraction(d3_CameraHeightFraction);
	ent = gm_GetEntityTableEntry(((Entity *)&((ENTITY_RECORD_VIEW *)gm_EntitySlotTable)[gm_LocalPlayerSlot]));
	if (ent != 0) {
		*(float*) (ent + 0x88) = d3_CameraPitchFraction;
		*(int*) (ent + 0x8c) = *(int*) &((View*) d3_ActiveCamera)->pos.x;
		*(int*) (ent + 0x90) = *(int*) &((View*) d3_ActiveCamera)->pos.y;
		*(int*) (ent + 0x94) = *(int*) &((View*) d3_ActiveCamera)->pos.z;
		*(int*) (ent + 0x9c) = *(int*) &((View*) d3_ActiveCamera)->rot.x;
		*(int*) (ent + 0xa0) = *(int*) &((View*) d3_ActiveCamera)->rot.y;
		*(int*) (ent + 0xa4) = *(int*) &((View*) d3_ActiveCamera)->rot.z;
	}
predict:
	cam = (View*) d3_ActiveCamera;
	if (cam == 0) {
		goto tail;
	}
	if (io_MiddleButtonHeld == 0) {
		goto tail;
	}
	if (io_LeftButtonHeld != 0) {
		goto tail;
	}
	D3DXMatrixTranspose(mat, cam->mat);
	q.y = 0.0f;
	t = (float) io_OptScrollSpeed * dbl_2_div_33;
	d.x = (float) ((int) io_PolledCursorState - d3_CamDragLastMouseX) * t;
	d.y = -((float) ((int) io_PolledCursorY - d3_CamDragLastMouseY)) * t;
	q.x = mat[8] * d3_UnitAxisVectors[2] + mat[4] * d3_UnitAxisVectors[1] + mat[0] * d3_UnitAxisVectors[0];
	q.z = mat[10] * d3_UnitAxisVectors[2] + mat[6] * d3_UnitAxisVectors[1] + mat[2] * d3_UnitAxisVectors[0];
	if ((float) sqrt((q.x * q.x + q.z * q.z)) < 0.1f) {
		v.y = d.y;
		v.z = 0.0f;
		q.x = mat[0] * d.x + mat[4] * d.y + mat[8] * 0.0f;
		q.z = mat[2] * d.x + mat[6] * d.y + mat[10] * 0.0f;
	} else {
		ang = -d3_WrapYawDelta(d3_UnitAxisVectors, &q.x);
		v.y = 0.0f;
		v.z = d.y;
		q.x = d.x * (float) cos(ang) + d.y * (float) sin(ang);
		q.z = d.y * (float) cos(ang) - d.x * (float) sin(ang);
	}
	v.x = d.x;
	cam = (View*) d3_ActiveCamera;
	v.x = cam->pos.x + q.x;
	v.y = cam->pos.y;
	v.z = cam->pos.z + q.z;
	if (CompareVector3WithinTolerance(&d3_CamLastTrackedPosX, (float*) &v, 0.1f) == 0) {
		if (*(int*) (d3_ActiveScene + 0xb0) != 0) {
			ent = *(char**) (d3_ActiveScene + 0xb0);
			t = *(float*) ent + *(float*) (ent + 0x10) * flt_20_0;
			if (v.x < t) {
				v.x = t;
			}
			n = *(int*) (ent + 0x20) - 20;
			t = *(float*) ent + (float) n * *(float*) (ent + 0x10);
			if (v.x > t) {
				v.x = t;
			}
			t = *(float*) (ent + 8) + *(float*) (ent + 0x18) * flt_20_0;
			n = *(int*) (ent + 0x20) - 20;
			t2 = *(float*) (ent + 8) + (float) n * *(float*) (ent + 0x18);
			if (v.z <= t2) {
				v.z = t2;
			}
			if (v.z >= t) {
				v.z = t;
			}
		}
		d3_SetNodePosition((void*) d3_ActiveCamera, &v);
		ent = gm_GetEntityTableEntry(((Entity *)&((ENTITY_RECORD_VIEW *)gm_EntitySlotTable)[gm_LocalPlayerSlot]));
		if (ent != 0) {
			*(int*) (ent + 0x8c) = *(int*) &((View*) d3_ActiveCamera)->pos.x;
			*(int*) (ent + 0x90) = *(int*) &((View*) d3_ActiveCamera)->pos.y;
			*(int*) (ent + 0x94) = *(int*) &((View*) d3_ActiveCamera)->pos.z;
			*(int*) (ent + 0x9c) = *(int*) &((View*) d3_ActiveCamera)->rot.x;
			*(int*) (ent + 0xa0) = *(int*) &((View*) d3_ActiveCamera)->rot.y;
			*(int*) (ent + 0xa4) = *(int*) &((View*) d3_ActiveCamera)->rot.z;
		}
	}
	d3_CamLastTrackedPosX = v.x;
	d3_CamLastTrackedPosY = v.y;
	d3_CamLastTrackedPosZ = v.z;
	d3_CamDragLastMouseX = io_PolledCursorState;
	d3_CamDragLastMouseY = io_PolledCursorY;
	d3_CamMovedThisFrame = 1;
tail:
	ret = d3_CamMovedThisFrame - io_MouseWheelUp + io_MouseWheelDown + d3_CamOrbitDragActive;
	return ret;
}
