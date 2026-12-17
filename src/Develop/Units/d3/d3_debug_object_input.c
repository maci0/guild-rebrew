#include <math.h>

typedef unsigned char u8;

extern int d3_DebugSelectedNode;
extern int d3_DebugLightAxisMode;
#include "Develop/DieGildeAddOn/game/game_data.h"
extern int d3_ScreenWidth;
extern int d3_ScreenHeight;
extern char io_ShiftKeyDown;
extern char io_LeftControlKeyDown;
extern char d3_DebugMouseAxisXEnabled;
extern char d3_DebugMouseAxisYEnabled;
extern int d3_DebugObjLastMouseX;
extern int d3_DebugObjLastMouseY;
extern int d3_DebugObjLeftDragActive;
extern int d3_DebugObjRightDragActive;
extern int d3_TopViewCamera;
extern int d3_FrontViewCamera;
extern int d3_SideViewCamera;
extern int d3_MegaCamera;
extern float flt_0_0;

int d3_SelectDebugLightAxis(int a);
int d3_StepObjectBasisTransform(int self, float* dir, float* view, int pos, float* outA, float* outB);
void d3_SetNodePosition(int h, float* p);
void d3_SetObjectRotation(int h, float* p);
void UpdateSceneLighting(int a);
int d3_HandleDebugCameraHotkeys(void);

/* ADDRESS: GOLDTL 0x00449600 */
int d3_SelectDebugLightAxis(int a1)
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
int d3_HandleDebugObjectInput(void)
{
	unsigned int w;
	unsigned int ht;
	int h;
	float p44[4];
	float p34[3];
	float p28[3];
	int handle;
	float a18[3];
	float f10;
	float r;
	int dy;
	int dx;
	float f04;
	short mx;
	short my;
	float f14;
	float scale_x;
	float scale_y;
	u8 ok;
	char changed;
	unsigned char dirty;

	h = d3_DebugSelectedNode;
	dirty = 0;
	changed = dirty;
	if (h == 0) {
		return 0;
	}
	handle = d3_SelectDebugLightAxis(d3_DebugLightAxisMode);
	my = io_ActiveCursorY;
	mx = io_ActiveCursorX;
	w = d3_ScreenWidth;
	ht = d3_ScreenHeight;
	p28[0] = 0.0f;
	p28[1] = 0.0f;
	p28[2] = 0.0f;
	p34[0] = 0.0f;
	p34[1] = 0.0f;
	p34[2] = 0.0f;
	f04 = 0.0f;
	r = 0.0f;
	f10 = 0.0f;
	f14 = 0.0f;
	if (io_LeftButtonHeld != 0) {
		if (d3_DebugObjLeftDragActive == 0) {
			d3_DebugObjLastMouseX = mx;
			d3_DebugObjLeftDragActive = 1;
			d3_DebugObjLastMouseY = my;
		}
		else if (
			*(int*) (h + 0x218) != 0 && h != d3_TopViewCamera && h != d3_FrontViewCamera && h != d3_SideViewCamera
		) {
			if (d3_DebugMouseAxisXEnabled != 0) {
				h = d3_DebugObjLastMouseX;
				changed = 1;
				dx = (int) mx - h;
			}
			else {
				dx = 0;
			}
			if (d3_DebugMouseAxisYEnabled != 0) {
				h = d3_DebugObjLastMouseY;
				changed = 1;
				dy = (int) my - h;
			}
			else {
				dy = 0;
			}
			f14 = (float) dx / (float) w;
			d3_DebugObjLastMouseX = mx;
			d3_DebugObjLastMouseY = my;
			h = d3_DebugSelectedNode;
			f14 = f14 * flt_pi;
			f10 = (float) dy / (float) ht * flt_pi;
		}
	}
	if (io_RightButtonHeld != 0) {
		if (d3_DebugObjRightDragActive == 0) {
			d3_DebugObjRightDragActive = 1;
			d3_DebugObjLastMouseX = mx;
			d3_DebugObjLastMouseY = my;
		}
		else {
			if (d3_DebugMouseAxisXEnabled != 0) {
				dx = d3_DebugObjLastMouseX;
				dx = (int) mx - dx;
				dirty = 1;
			}
			else {
				dx = 0;
			}
			if (d3_DebugMouseAxisYEnabled != 0) {
				dy = d3_DebugObjLastMouseY;
				dy = (int) my - dy;
				dirty = 1;
			}
			else {
				dy = 0;
			}
			f04 = (float) dx / (float) w;
			d3_DebugObjLastMouseY = my;
			d3_DebugObjLastMouseX = mx;
			a18[0] = (float) dy / (float) ht;
			scale_x = ((float) fabs(dx) + 1.0f) * 30.0f / (float) w;
			if (3.0f < scale_x) {
				scale_x = 3.0f;
			}
			scale_y = ((float) fabs(dy) + 1.0f) * 30.0f / (float) ht;
			if (3.0f < scale_y) {
				scale_y = 3.0f;
			}
			r = scale_x * f04 * 256.0f;
			f04 = scale_y * a18[0] * -256.0f;
		}
	}
	if (dirty != 0) {
		goto transform;
	}
check:
	if (changed == 0) {
		goto out;
	}
transform:
	if (h == d3_MegaCamera) {
		if (io_ShiftKeyDown == 0 && io_LeftControlKeyDown == 0) {
			p28[1] = f14;
			p28[0] = f10;
			goto both;
		}
		p28[2] = f14;
		if (io_ShiftKeyDown != 0 || io_LeftControlKeyDown != 0) {
			p34[2] = f04;
			goto call;
		}
		goto both;
	}
	if (io_ShiftKeyDown != 0) {
		p28[1] = f14;
		p34[2] = f04;
		goto call;
	}
	if (io_LeftControlKeyDown != 0) {
		p28[0] = f14;
		p34[2] = f04;
		goto call;
	}
	p28[2] = f14;
both:
	p34[0] = r;
	p34[1] = f04;
	goto call;
call:
	ok = d3_StepObjectBasisTransform(h, p34, p28, handle, p44, a18);
	dirty = (ok & 1);
	changed = (ok >> 1);
	if (dirty != 0) {
		d3_SetNodePosition(d3_DebugSelectedNode, p44);
	}
	if (changed != 0 && d3_DebugSelectedNode != d3_TopViewCamera && d3_DebugSelectedNode != d3_FrontViewCamera &&
		d3_DebugSelectedNode != d3_SideViewCamera) {
		d3_SetObjectRotation(d3_DebugSelectedNode, a18);
	}
	goto out;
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
	if ((ok | dirty) == 0 && changed == 0) {
		return 0;
	}
	return 1;
}
