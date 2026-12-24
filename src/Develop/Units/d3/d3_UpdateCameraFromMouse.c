#include "Develop/DieGildeAddOn/game/entity_record.h"
#include "Develop/Units/d2.v1/d2_gui.h"

#include <math.h>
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
typedef struct D3_CAMERA_VIEW {
	char pad0[0x4c];
	Vec3 position;
	char pad58[0x84 - 0x58];
	Vec3 rotation;
	char pad90[0x18c - 0x90];
	float transformMatrix[16];
} D3_CAMERA_VIEW;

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
extern int d3_CamDragRestoreCursorX;
extern int d3_CamDragLastMouseX;
extern int d3_CamDragRestoreCursorY;
extern int d3_CamDragLastMouseY;
extern int d3_CamDragSavedMouseRight;
extern int d3_CamDragSavedMouseBottom;
extern int d3_CamDragSavedMouseLeft;
extern int d3_CamDragSavedMouseTop;
extern char* d3_ActiveCamera;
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
extern float flt_20_0;
static const double dbl_2_div_33 = 2.0 / 33.0;
static const float flt_0_0035 = 0.0035f;
static const float flt_0_0015 = 0.0015f;
static const float flt_neg_2000_div_3 = -2000.0f / 3.0f;
extern int d3_ActiveScene;
extern unsigned short gm_LocalPlayerSlot;
extern float d3_CamLastTrackedPosX;
extern float d3_CamLastTrackedPosY;
extern float d3_CamLastTrackedPosZ;

void io_SetMouseCursorPos(int, int);
int CompareVector3WithinTolerance(float*, float*, float);
void d3_SetNodePosition(void*, void*);
void d3_SetObjectRotation(void*, void*);
char* gm_GetEntityTableEntry(void*);
void d3_SetCameraHeightFraction(float);
#if defined(REBREW_GOLD)
void d3_TransposeMatrix4x4(int* src, int* dst);
#define TRANSPOSE_MATRIX(out, in) d3_TransposeMatrix4x4((int*) (in), (int*) (out))
#else
float* __stdcall D3DXMatrixTranspose(float*, const float*);
#define TRANSPOSE_MATRIX D3DXMatrixTranspose
#endif
float d3_WrapYawDelta(float*, float*);

/* ADDRESS: GOLDTL 0x0052c060 */
/* ADDRESS: GOLDDETL 0x00514d80 */
/* ADDRESS: GOLDDE 0x00526cf0 */
int d3_UpdateCameraFromMouse(void)
{
	short s902;
	Vec4 v;
	Vec4 q;
	Vec4 d;
	Vec3 rotation;
	Vec4 pos;
	float ang;
	int dt;
	float t2;
	int ret;
	float f;
	float t;
	int n;
	float transformMatrix[16];
	char* ent;
	D3_CAMERA_VIEW* cam;
	int x;
	int y;
	double sc;

	if (d3_CameraAnimating != 0) {
		return 0;
	}
	s902 = io_PolledCursorY;
	cam = (D3_CAMERA_VIEW*) d3_ActiveCamera;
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
		if (io_LeftButtonHeld != 0 && d3_CamOrbitDragActive == 0) {
			d3_CamOrbitDragActive = 1;
			d3_CamOrbitAnchorX = io_PolledCursorState;
			d3_CamOrbitAnchorY = s902;
			*(int*) &d3_CamOrbitStartHeightFrac = *(int*) &d3_CameraHeightFraction;
			d3_CamOrbitBaseY =
				cam->position.y -
				((d3_CameraMaxHeight - d3_CameraMinHeight) * d3_CamOrbitStartHeightFrac + d3_CameraMinPitch);
			*(int*) &d3_CamOrbitStartPitchFrac = *(int*) &d3_CameraPitchFraction;
			d2_MouseBottomBoundary =
				d3_CamOrbitAnchorY - (int) ((1.0 - d3_CamOrbitStartPitchFrac) * flt_neg_2000_div_3);
			d2_MouseTopBoundary = d3_CamOrbitAnchorY - (int) ((0.0 - d3_CamOrbitStartPitchFrac) * flt_neg_2000_div_3);
			d3_CamOrbitStartYaw = cam->rotation.y;
		}
	}
	if (io_LeftButtonHeld == 0 || io_MiddleButtonHeld == 0) {
		if (d3_CamOrbitDragActive != 0) {
			d3_CamOrbitDragActive = 0;
			d3_CamOrbitStartHeightFrac = d3_CamOrbitStartHeightFrac + (s902 - d3_CamOrbitAnchorY) * 0.004;
			d3_CamDragLastMouseX = io_PolledCursorState;
			d3_CamDragLastMouseY = s902;
			d2_MouseRightBoundary = 0x7d00;
			d2_MouseBottomBoundary = 0x7d00;
			io_MouseLeftBound = -0x7d00;
			d2_MouseTopBoundary = -0x7d00;
		}
		if (io_MiddleButtonHeld == 0 && d3_CamPanDragActive != 0) {
			d2_MouseRightBoundary = d3_CamDragSavedMouseRight;
			d2_MouseBottomBoundary = d3_CamDragSavedMouseBottom;
			io_MouseLeftBound = d3_CamDragSavedMouseLeft;
			d2_MouseTopBoundary = d3_CamDragSavedMouseTop;
			CursorOsBypass = 1;
			d3_CamPanDragActive = 0;
			io_SetMouseCursorPos(d3_CamDragRestoreCursorX, d3_CamDragRestoreCursorY);
			d3_CamDragRestoreCursorX = 0;
			d3_CamDragRestoreCursorY = 0;
			d3_CamOrbitDragActive = 0;
			return 0;
		}
	}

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
	n = d3_CamOrbitAnchorX;
	dt = io_MouseWheelDown - io_MouseWheelUp;
	f = (float) dt * 5.0f;
	f = f + s902;
	f = f - d3_CamOrbitAnchorY;
	f = f * flt_0_0015;
	t = d3_CamOrbitStartHeightFrac + f;
	d3_CameraHeightFraction = t;
	pos.x = cam->position.x;
	pos.y = cam->position.y;
	pos.z = cam->position.z;
	pos.y = (d3_CameraMaxHeight - d3_CameraMinHeight) * t + d3_CamOrbitBaseY;
	t2 = d3_CamOrbitStartPitchFrac + f;
	d3_CameraPitchFraction = t2;
	rotation.x = cam->rotation.x;
	rotation.y = cam->rotation.y;
	rotation.z = cam->rotation.z;
	t = (d3_CameraMaxPitch - d3_CameraMinPitch) * t2 + d3_CameraMinPitch;
	rotation.x = t;
	rotation.y = d3_CamOrbitStartYaw - ((int) io_PolledCursorState - n) * flt_0_0035;
	if (CompareVector3WithinTolerance((float*) &cam->position, (float*) &pos, 0.1f) == 0 ||
		CompareVector3WithinTolerance(
			(float*) &((D3_CAMERA_VIEW*) d3_ActiveCamera)->rotation,
			(float*) &rotation,
			0.001f
		) == 0) {
		d3_SetNodePosition((void*) d3_ActiveCamera, &pos);
		d3_SetObjectRotation((void*) d3_ActiveCamera, &rotation);
		ent = gm_GetEntityTableEntry((ENTITY_RECORD_VIEW*) &gm_EntitySlotTable + gm_LocalPlayerSlot);
		if (ent != 0) {
			*(float*) (ent + 0x88) = d3_CameraPitchFraction;
			*(int*) (ent + 0x8c) = *(int*) &((D3_CAMERA_VIEW*) d3_ActiveCamera)->position.x;
			*(int*) (ent + 0x90) = *(int*) &((D3_CAMERA_VIEW*) d3_ActiveCamera)->position.y;
			*(int*) (ent + 0x94) = *(int*) &((D3_CAMERA_VIEW*) d3_ActiveCamera)->position.z;
			*(int*) (ent + 0x9c) = *(int*) &((D3_CAMERA_VIEW*) d3_ActiveCamera)->rotation.x;
			*(int*) (ent + 0xa0) = *(int*) &((D3_CAMERA_VIEW*) d3_ActiveCamera)->rotation.y;
			*(int*) (ent + 0xa4) = *(int*) &((D3_CAMERA_VIEW*) d3_ActiveCamera)->rotation.z;
		}
	}
afterFirst:
	cam = (D3_CAMERA_VIEW*) d3_ActiveCamera;
	if (cam == 0) {
		goto tail;
	}
	if (d3_CamOrbitDragActive != 0) {
		goto predict;
	}
	dt = io_MouseWheelDown - io_MouseWheelUp;
	if (io_MouseWheelDown - io_MouseWheelUp == 0) {
		goto predict;
	}
	sc = d3_CameraHeightFraction = d3_CameraHeightFraction + (float) dt * 0.1f;
	sc = ((f = sc) > 1.0) ? 1.0 : sc;
	sc = ((f = sc) < 0.0) ? 0.0 : sc;
	d3_SetCameraHeightFraction(sc);
	ent = gm_GetEntityTableEntry((ENTITY_RECORD_VIEW*) &gm_EntitySlotTable + gm_LocalPlayerSlot);
	if (ent != 0) {
		*(float*) (ent + 0x88) = d3_CameraPitchFraction;
		*(int*) (ent + 0x8c) = *(int*) &((D3_CAMERA_VIEW*) d3_ActiveCamera)->position.x;
		*(int*) (ent + 0x90) = *(int*) &((D3_CAMERA_VIEW*) d3_ActiveCamera)->position.y;
		*(int*) (ent + 0x94) = *(int*) &((D3_CAMERA_VIEW*) d3_ActiveCamera)->position.z;
		*(int*) (ent + 0x9c) = *(int*) &((D3_CAMERA_VIEW*) d3_ActiveCamera)->rotation.x;
		*(int*) (ent + 0xa0) = *(int*) &((D3_CAMERA_VIEW*) d3_ActiveCamera)->rotation.y;
		*(int*) (ent + 0xa4) = *(int*) &((D3_CAMERA_VIEW*) d3_ActiveCamera)->rotation.z;
	}
	cam = (D3_CAMERA_VIEW*) d3_ActiveCamera;
predict:
	if (cam == 0) {
		goto tail;
	}
	if (io_MiddleButtonHeld == 0) {
		goto tail;
	}
	if (io_LeftButtonHeld != 0) {
		goto tail;
	}
	TRANSPOSE_MATRIX(transformMatrix, cam->transformMatrix);
	sc = (float) io_OptScrollSpeed * dbl_2_div_33;
	d.x = (float) ((int) io_PolledCursorState - d3_CamDragLastMouseX) * sc;
	d.y = (-((float) ((int) io_PolledCursorY - d3_CamDragLastMouseY))) * sc;
	q.x = d3_UnitAxisVectors[0] * transformMatrix[0] + d3_UnitAxisVectors[1] * transformMatrix[4] +
		  d3_UnitAxisVectors[2] * transformMatrix[8];
	q.z = d3_UnitAxisVectors[0] * transformMatrix[2] + d3_UnitAxisVectors[1] * transformMatrix[6] +
		  d3_UnitAxisVectors[2] * transformMatrix[10];
	q.y = 0.0f;
	if ((float) sqrt((q.x * q.x + q.z * q.z)) < 0.1f) {
		v.x = d.x;
		v.y = d.y;
		v.z = 0.0f;
		q.x = transformMatrix[0] * v.x + transformMatrix[4] * v.y + transformMatrix[8] * v.z;
		q.z = transformMatrix[2] * v.x + transformMatrix[6] * v.y + transformMatrix[10] * v.z;
	}
	else {
		ang = -d3_WrapYawDelta(d3_UnitAxisVectors, &q.x);
		v.x = d.x;
		v.y = 0.0f;
		v.z = d.y;
		q.x = d.x * cos(ang) + d.y * sin(ang);
		q.z = d.y * cos(ang) - d.x * sin(ang);
	}
	q.y = 0.0f;
	v.x = ((D3_CAMERA_VIEW*) d3_ActiveCamera)->position.x + q.x;
	v.y = ((D3_CAMERA_VIEW*) d3_ActiveCamera)->position.y;
	v.z = ((D3_CAMERA_VIEW*) d3_ActiveCamera)->position.z + q.z;
	if (CompareVector3WithinTolerance(&d3_CamLastTrackedPosX, (float*) &v, 0.1f) == 0) {
		ent = *(char**) ((char*) d3_ActiveScene + 0xb0);
		if (ent != 0) {
			t = *(float*) ent + *(float*) (ent + 0x10) * 20.0f;
			if (v.x < t) {
				v.x = t;
			}
			else {
				n = *(int*) (ent + 0x20) - 20;
				t = *(float*) ent + (float) n * *(float*) (ent + 0x10);
				if (v.x > t) {
					v.x = t;
				}
			}
			t = *(float*) (ent + 8) + *(float*) (ent + 0x18) * 20.0f;
			n = *(int*) (ent + 0x20) - 20;
			t2 = *(float*) (ent + 8) + (float) n * *(float*) (ent + 0x18);
			if (!(v.z > t2)) {
				v.z = t2;
			}
			if (!(v.z < t)) {
				v.z = t;
			}
		}
		d3_SetNodePosition((void*) d3_ActiveCamera, &v);
		ent = gm_GetEntityTableEntry((ENTITY_RECORD_VIEW*) &gm_EntitySlotTable + gm_LocalPlayerSlot);
		if (ent != 0) {
			*(int*) (ent + 0x8c) = *(int*) &((D3_CAMERA_VIEW*) d3_ActiveCamera)->position.x;
			*(int*) (ent + 0x90) = *(int*) &((D3_CAMERA_VIEW*) d3_ActiveCamera)->position.y;
			*(int*) (ent + 0x94) = *(int*) &((D3_CAMERA_VIEW*) d3_ActiveCamera)->position.z;
			*(int*) (ent + 0x9c) = *(int*) &((D3_CAMERA_VIEW*) d3_ActiveCamera)->rotation.x;
			*(int*) (ent + 0xa0) = *(int*) &((D3_CAMERA_VIEW*) d3_ActiveCamera)->rotation.y;
			*(int*) (ent + 0xa4) = *(int*) &((D3_CAMERA_VIEW*) d3_ActiveCamera)->rotation.z;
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
