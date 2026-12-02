#include <math.h>
#include "Develop/DieGildeAddOn/game/entity_record.h"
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
extern int g_14ce8e8;
extern int g_774774;
extern short io_ActiveCursorX;
extern short io_ActiveCursorY;
extern int g_6b5c80;
extern int d2_MouseTopBoundary;
extern int d2_MouseRightBoundary;
extern int d2_MouseBottomBoundary;
extern int g_6772c4;
extern int g_774754;
extern int g_773e38;
extern int g_774758;
extern int g_773df8;
extern int g_773e00;
extern int g_773df0;
extern int g_773e34;
extern int g_77464c;
extern int d3_ActiveCamera;
extern short io_PolledCursorState;
extern short io_PolledCursorY;
extern int g_14ce8d0;
extern int g_14ce900;
extern int g_14ce904;
extern int g_77475c;
extern int g_774760;
extern int g_774644;
extern int g_773e3c;
extern int g_7766b4;
extern float d3_CameraHeightFraction;
extern float g_774764;
extern float g_774694;
extern float g_774770;
extern float g_774768;
extern float g_77476c;
extern float g_6a2558;
extern float g_6a255c;
extern float g_6a2560;
extern float g_6a2564;
extern float d3_UnitAxisVectors[3];
extern float flt_0_0;
extern float g_662a3c;
extern float g_662a98;
extern float g_66430c;
extern double g_665df8;
extern double g_665e08;
extern double g_6629c8;
extern float g_665e00;
extern float g_665e04;
extern float g_665e10;
extern char* d3_ActiveScene;
extern char gm_EntitySlotTable[];
extern unsigned short gm_LocalPlayerSlot;
extern float g_773e14;
extern float g_773e18;
extern float g_773e1c;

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
	if (g_14ce8e8 != 0) {
		if (g_774774 == 0) {
			g_774754 = (int) io_ActiveCursorX;
			g_774758 = (int) io_ActiveCursorY;
			g_773e38 = (int) io_ActiveCursorX;
			g_773df8 = (int) io_ActiveCursorY;
			g_774774 = 1;
			g_6772c4 = 0;
			g_773e00 = d2_MouseRightBoundary;
			g_773df0 = d2_MouseBottomBoundary;
			g_773e34 = g_6b5c80;
			g_77464c = d2_MouseTopBoundary;
			d2_MouseRightBoundary = 0x7d00;
			d2_MouseBottomBoundary = 0x7d00;
			g_6b5c80 = -0x7d00;
			d2_MouseTopBoundary = -0x7d00;
		}
		if (g_14ce8d0 == 0) {
			goto L4;
		}
		if (g_77475c == 0) {
			g_77475c = 1;
			g_774764 = d3_CameraHeightFraction;
			g_774644 = (int) io_PolledCursorState;
			g_773e3c = (int) s902;
			g_774768 = g_774694;
			g_774770 = cam->pos.y - ((g_6a2560 - g_6a2558) * g_774764 + g_6a255c);
			d2_MouseBottomBoundary = g_773e3c - (int) ((1.0 - g_774768) * g_665e10);
			d2_MouseTopBoundary = g_773e3c - (int) (-g_774768 * g_665e10);
			g_77476c = cam->rot.y;
		}
	}
L2:
	if (g_14ce8d0 != 0 && g_14ce8e8 != 0) {
		goto main;
	}
L4:
	if (g_77475c != 0) {
		g_77475c = 0;
		g_773df8 = (int) s902;
		n = g_773df8 - g_773e3c;
		d2_MouseRightBoundary = 0x7d00;
		d2_MouseBottomBoundary = 0x7d00;
		g_774764 = g_774764 + n * 0.004;
		g_773e38 = (int) io_PolledCursorState;
		g_6b5c80 = -0x7d00;
		d2_MouseTopBoundary = -0x7d00;
	}
	if (g_14ce8e8 != 0) {
		goto main;
	}
	if (g_774774 != 0) {
		d2_MouseBottomBoundary = g_773df0;
		g_6b5c80 = g_773e34;
		d2_MouseRightBoundary = g_773e00;
		d2_MouseTopBoundary = g_77464c;
		g_6772c4 = 1;
		g_774774 = 0;
		io_SetMouseCursorPos(g_774754, g_774758);
		g_774754 = 0;
		g_774758 = 0;
		return 0;
	}

main:
	if (cam == 0) {
		goto tail;
	}
	if (g_14ce8e8 == 0) {
		goto afterFirst;
	}
	if (g_14ce8d0 == 0) {
		goto afterFirst;
	}
	if (g_77475c == 0) {
		goto afterFirst;
	}
	dt = g_14ce904 - g_14ce900;
	f = (float) dt * 5.0f;
	f = f + s902;
	f = f - g_773e3c;
	f = f * g_665e04;
	d3_CameraHeightFraction = g_774764 + f;
	pos.x = cam->pos.x;
	pos.y = cam->pos.y;
	pos.z = cam->pos.z;
	pos.y = (g_6a2560 - g_6a2558) * d3_CameraHeightFraction + g_774770;
	g_774694 = g_774768 + f;
	rot.x = cam->rot.x;
	rot.y = cam->rot.y;
	rot.z = cam->rot.z;
	rot.x = (g_6a2564 - g_6a255c) * g_774694 + g_6a255c;
	rot.y = g_77476c - ((int) io_PolledCursorState - g_774644) * g_665e00;
	if (CompareVector3WithinTolerance((float*) &cam->pos, (float*) &pos, 0.1f) == 0
	    || CompareVector3WithinTolerance((float*) &cam->rot, (float*) &rot, 0.001f) == 0) {
		d3_SetNodePosition((void*) d3_ActiveCamera, &pos);
		d3_SetObjectRotation((void*) d3_ActiveCamera, &rot);
		ent = gm_GetEntityTableEntry(((Entity *)&((ENTITY_RECORD_VIEW *)gm_EntitySlotTable)[gm_LocalPlayerSlot]));
		if (ent != 0) {
			*(float*) (ent + 0x88) = g_774694;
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
	if (g_77475c != 0) {
		goto predict;
	}
	dt = g_14ce904 - g_14ce900;
	if (dt == 0) {
		goto predict;
	}
	d3_CameraHeightFraction = d3_CameraHeightFraction + (float) dt * 0.1f;
	if (d3_CameraHeightFraction > 1.0) {
		d3_CameraHeightFraction = (float) 1.0;
	}
	if (d3_CameraHeightFraction < 0.0) {
		d3_CameraHeightFraction = (float) 0.0;
	}
	d3_SetCameraHeightFraction(d3_CameraHeightFraction);
	ent = gm_GetEntityTableEntry(((Entity *)&((ENTITY_RECORD_VIEW *)gm_EntitySlotTable)[gm_LocalPlayerSlot]));
	if (ent != 0) {
		*(float*) (ent + 0x88) = g_774694;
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
	if (g_14ce8e8 == 0) {
		goto tail;
	}
	if (g_14ce8d0 != 0) {
		goto tail;
	}
	D3DXMatrixTranspose(mat, cam->mat);
	q.y = 0.0f;
	t = (float) g_7766b4 * g_665df8;
	d.x = (float) ((int) io_PolledCursorState - g_773e38) * t;
	d.y = -((float) ((int) io_PolledCursorY - g_773df8)) * t;
	q.x = mat[8] * d3_UnitAxisVectors[2] + mat[4] * d3_UnitAxisVectors[1] + mat[0] * d3_UnitAxisVectors[0];
	q.z = mat[10] * d3_UnitAxisVectors[2] + mat[6] * d3_UnitAxisVectors[1] + mat[2] * d3_UnitAxisVectors[0];
	if ((float) sqrt((double) (q.x * q.x + q.z * q.z)) < 0.1f) {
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
	if (CompareVector3WithinTolerance(&g_773e14, (float*) &v, 0.1f) == 0) {
		if (*(int*) (d3_ActiveScene + 0xb0) != 0) {
			ent = *(char**) (d3_ActiveScene + 0xb0);
			t = *(float*) ent + *(float*) (ent + 0x10) * g_66430c;
			if (v.x < t) {
				v.x = t;
			}
			n = *(int*) (ent + 0x20) - 20;
			t = *(float*) ent + (float) n * *(float*) (ent + 0x10);
			if (v.x > t) {
				v.x = t;
			}
			t = *(float*) (ent + 8) + *(float*) (ent + 0x18) * g_66430c;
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
	g_773e14 = v.x;
	g_773e18 = v.y;
	g_773e1c = v.z;
	g_773e38 = (int) io_PolledCursorState;
	g_773df8 = (int) io_PolledCursorY;
	g_774760 = 1;
tail:
	ret = g_774760 - g_14ce900 + g_14ce904 + g_77475c;
	return ret;
}
