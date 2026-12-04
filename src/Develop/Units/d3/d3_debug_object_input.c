#include <math.h>

typedef unsigned char u8;

extern int d3_DebugSelectedNode;
extern int d3_DebugLightAxisMode;
#include "Develop/DieGildeAddOn/game/game_data.h"
extern int d3_ScreenWidth;
extern int d3_ScreenHeight;
extern char io_ShiftKeyDown;
extern char g_14cf71d;
extern char d3_DebugMouseAxisXEnabled;
extern char d3_DebugMouseAxisYEnabled;
extern char d3_QuadViewEnabled;
extern int d3_DebugObjLastMouseX;
extern int d3_DebugObjLastMouseY;
extern int d3_DebugObjLeftDragActive;
extern int d3_DebugObjRightDragActive;
extern int d3_TopViewCamera;
extern int d3_FrontViewCamera;
extern int d3_SideViewCamera;
extern int d3_MegaCamera;
extern float flt_0_0;

int __cdecl d3_SelectDebugLightAxis(int a);
int __cdecl d3_StepObjectBasisTransform(int self, float* dir, float* view, int pos,
	float* outA, float* outB);
void __cdecl d3_SetNodePosition(int h, float* p);
void __cdecl d3_SetObjectRotation(int h, float* p);
void __cdecl UpdateSceneLighting(int a);
int __cdecl d3_HandleDebugCameraHotkeys(void);

/* ADDRESS: GOLDTL 0x00449600 */
int __cdecl d3_SelectDebugLightAxis(int a1)
{
	switch (a1) {
	case 1:
		return d3_TopViewCamera;
	case 2:
		return d3_FrontViewCamera;
	case 3:
		return d3_SideViewCamera;
	}
	return d3_MegaCamera;
}

/* ADDRESS: GOLDTL 0x00449630 */
int __cdecl d3_HandleDebugObjectInput(void)
{
	char changed;
	char dirty;
	float f04;
	int dx;
	int dy;
	float f10;
	float f14;
	float a18[3];
	float ang;
	int handle;
	float p28[3];
	float p34[3];
	float p44[4];
	int h;
	short mx;
	short my;
	unsigned int w;
	unsigned int ht;
	float r;
	float s;
	u8 ok;

	h = d3_DebugSelectedNode;
	dirty = 0;
	changed = 0;
	if (h == 0)
		return 0;
	handle = d3_SelectDebugLightAxis(d3_DebugLightAxisMode);
	ang = flt_0_0;
	mx = io_ActiveCursorX;
	ht = d3_ScreenHeight;
	w = d3_ScreenWidth;
	my = io_ActiveCursorY;
	p28[0] = 0.0f;
	p28[1] = 0.0f;
	p28[2] = 0.0f;
	p34[0] = 0.0f;
	p34[1] = 0.0f;
	p34[2] = 0.0f;
	f04 = 0.0f;
	f10 = 0.0f;
	f14 = 0.0f;
	if (io_LeftButtonHeld != 0) {
		if (d3_DebugObjLeftDragActive == 0) {
			d3_DebugObjLastMouseX = mx;
			d3_DebugObjLeftDragActive = 1;
			d3_DebugObjLastMouseY = my;
		}
		else if (*(int*) (h + 0x218) != 0 && h != d3_TopViewCamera
			&& h != d3_FrontViewCamera && h != d3_SideViewCamera) {
			if (d3_DebugMouseAxisXEnabled != 0) {
				changed = 1;
				dx = (int) mx - d3_DebugObjLastMouseX;
			}
			else
				dx = 0;
			if (d3_DebugMouseAxisYEnabled != 0) {
				changed = 1;
				dy = (int) my - d3_DebugObjLastMouseY;
			}
			else
				dy = 0;
			d3_DebugObjLastMouseX = mx;
			d3_DebugObjLastMouseY = my;
			ang = (float) dx / (float) w * flt_pi;
			f14 = (float) dy / (float) ht * flt_pi;
			h = d3_DebugSelectedNode;
		}
	}
	if (io_RightButtonHeld != 0) {
		if (d3_DebugObjRightDragActive == 0) {
			d3_DebugObjRightDragActive = 1;
			d3_DebugObjLastMouseX = mx;
			d3_DebugObjLastMouseY = my;
			goto check;
		}
		if (d3_DebugMouseAxisXEnabled != 0) {
			dx = (int) mx - d3_DebugObjLastMouseX;
			dirty = 1;
		}
		else
			dx = 0;
		if (d3_DebugMouseAxisYEnabled != 0) {
			dy = (int) my - d3_DebugObjLastMouseY;
			dirty = 1;
		}
		else
			dy = 0;
		f04 = dx / (double) w;
		d3_DebugObjLastMouseY = my;
		d3_DebugObjLastMouseX = mx;
		f10 = ht;
		a18[0] = (double) dy / f10;
		r = ((float) fabs((float) dx) + 1.0f) * 30.0f / (double) w;
		if (3.0f < r)
			r = 3.0f;
		s = ((float) fabs((float) dy) + 1.0f) * 30.0f / (float) ht;
		if (3.0f < s)
			s = 3.0f;
		f10 = r * f04 * 256.0f;
		f04 = s * a18[0] * -256.0f;
		if (dirty != 0)
			goto body;
	}
check:
	if (changed == 0)
		goto out;
body:
	if (h == d3_MegaCamera) {
		if (io_ShiftKeyDown == 0 && g_14cf71d == 0) {
			p28[1] = ang;
			p28[0] = f14;
			goto both;
		}
		p28[2] = ang;
		if (io_ShiftKeyDown == 0 && g_14cf71d == 0)
			goto both;
		p34[2] = f04;
		goto call;
	}
	if (io_ShiftKeyDown != 0) {
		p28[1] = ang;
		p34[2] = f04;
		goto call;
	}
	if (g_14cf71d != 0) {
		p28[0] = ang;
		p34[2] = f04;
		goto call;
	}
	p28[2] = ang;
both:
	p34[0] = f10;
	p34[1] = f04;
call:
	ok = d3_StepObjectBasisTransform(h, p34, p28, handle, p44, a18);
	dirty = (ok & 1);
	changed = (ok >> 1);
	if (dirty != 0)
		d3_SetNodePosition(d3_DebugSelectedNode, p44);
	if (changed != 0 && d3_DebugSelectedNode != d3_TopViewCamera
		&& d3_DebugSelectedNode != d3_FrontViewCamera && d3_DebugSelectedNode != d3_SideViewCamera)
		d3_SetObjectRotation(d3_DebugSelectedNode, a18);
out:
	if (d3_DebugObjLeftDragActive != 0 && io_LeftButtonClicked != 0) {
		d3_DebugObjLeftDragActive = 0;
		UpdateSceneLighting(1);
		dirty = 1;
	}
	if (d3_DebugObjRightDragActive != 0 && io_RightButtonReleased != 0) {
		d3_DebugObjRightDragActive = 0;
		UpdateSceneLighting(1);
		dirty = 1;
	}
	ok = d3_HandleDebugCameraHotkeys();
	if ((ok | dirty) == 0 && changed == 0)
		return 0;
	return 1;
}
