#include <math.h>

typedef unsigned char u8;

extern int d3_DebugSelectedNode;
extern int d3_DebugLightAxisMode;
#include "Develop/DieGildeAddOn/game/game_data.h"
static const float DebugScaleBias = 1.0f;
static const float DebugScaleMax = 3.0f;
static const float DebugScaleStep = 30.0f;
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

int d3_SelectDebugLightAxis(int a);
int d3_StepObjectBasisTransform(int self, float* dir, float* view, int pos, float* outA, float* outB);
void d3_SetNodePosition(int h, float* p);
void d3_SetObjectRotation(int h, float* p);
void UpdateSceneLighting(int a);
int d3_HandleDebugCameraHotkeys(void);

extern char io_KeyDownTable[]; /* key-down table, indexed by DirectInput scan code */
extern char d3_QuadViewEnabled;
#define DEBUG_INPUT_MIN(a, b) (((a) < (b)) ? (a) : (b))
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
char d3_HandleDebugObjectInput(void)
{
	char dirty;
	char changed;
	int handle;
	int dy;
	int dx;
	float r;
	float f10;
	float f04;
	float f14;
	float fx;
	float fy;
	float scale_x;
	float scale_y;
	short mx;
	short my;
	unsigned int w;
	unsigned int ht;
	float p28[3];
	float a18[3];
	float p34[4];
	float p44[4];

	dirty = 0;
	changed = 0;
	if (d3_DebugSelectedNode == 0) {
		return 0;
	}
	handle = d3_SelectDebugLightAxis(d3_DebugLightAxisMode);
	my = io_ActiveCursorY;
	mx = io_ActiveCursorX;
	ht = d3_ScreenHeight;
	w = d3_ScreenWidth;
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
			d3_DebugObjLeftDragActive = 1;
			d3_DebugObjLastMouseX = io_ActiveCursorX;
			d3_DebugObjLastMouseY = io_ActiveCursorY;
		}
		else if (
			*(int*) (d3_DebugSelectedNode + 0x218) != 0 && d3_DebugSelectedNode != d3_TopViewCamera &&
			d3_DebugSelectedNode != d3_FrontViewCamera && d3_DebugSelectedNode != d3_SideViewCamera
		) {
			if (d3_DebugMouseAxisXEnabled != 0) {
				changed = 1;
				dx = (int) io_ActiveCursorX - d3_DebugObjLastMouseX;
			}
			else {
				dx = 0;
			}
			if (d3_DebugMouseAxisYEnabled != 0) {
				changed = 1;
				dy = (int) io_ActiveCursorY - d3_DebugObjLastMouseY;
			}
			else {
				dy = 0;
			}
			d3_DebugObjLastMouseX = io_ActiveCursorX;
			d3_DebugObjLastMouseY = io_ActiveCursorY;
			f14 = (float) dx / (unsigned int) d3_ScreenWidth * 3.1415927f;
			f10 = (float) dy / (unsigned int) d3_ScreenHeight * 3.1415927f;
		}
	}
	if (io_RightButtonHeld != 0) {
		if (d3_DebugObjRightDragActive == 0) {
			d3_DebugObjRightDragActive = 1;
			d3_DebugObjLastMouseX = io_ActiveCursorX;
			d3_DebugObjLastMouseY = io_ActiveCursorY;
		}
		else {
			if (d3_DebugMouseAxisXEnabled != 0) {
				dx = (int) io_ActiveCursorX - d3_DebugObjLastMouseX;
				dirty = 1;
			}
			else {
				dx = 0;
			}
			if (d3_DebugMouseAxisYEnabled != 0) {
				dy = (int) io_ActiveCursorY - d3_DebugObjLastMouseY;
				dirty = 1;
			}
			else {
				dy = 0;
			}
			d3_DebugObjLastMouseX = io_ActiveCursorX;
			d3_DebugObjLastMouseY = io_ActiveCursorY; /* R */
			fx = (float) dx / (float) (unsigned int) d3_ScreenWidth;
			fy = (float) dy / (float) (unsigned int) d3_ScreenHeight;
			scale_x = DEBUG_INPUT_MIN(
				DebugScaleMax,
				(fabs(dx) + DebugScaleBias) * DebugScaleStep / (float) (unsigned int) d3_ScreenWidth
			);
			scale_y = DEBUG_INPUT_MIN(
				DebugScaleMax,
				(fabs(dy) + DebugScaleBias) * DebugScaleStep / (float) (unsigned int) d3_ScreenHeight
			);
			r = scale_x * fx * 256.0f;
			f04 = scale_y * fy * -256.0f;
		}
	}
	if (dirty != 0 || changed != 0) {
		if (d3_DebugSelectedNode == d3_MegaCamera) {
			if (io_ShiftKeyDown == 0 && io_LeftControlKeyDown == 0) { /* M1 */
				p28[0] = f10;
				p28[1] = f14;
				goto both;
			}
			p28[2] = f14;
			if (io_ShiftKeyDown != 0 || io_KeyDownTable[0x1d] != 0) {
				p34[2] = f04;
			}
			else {
			both:
				p34[0] = r;
				p34[1] = f04;
			}
		}
		/* NOLINTNEXTLINE(bugprone-branch-clone): identical branches reproduce the native code */
		else if (d3_QuadViewEnabled != 0) {
			if (io_ShiftKeyDown != 0) {
				p28[1] = f14;
			}
			else if (io_LeftControlKeyDown != 0) {
				p28[0] = f14;
			}
			else {
				p28[2] = f14;
			}
			if (io_ShiftKeyDown != 0 || io_LeftControlKeyDown != 0) { /* Q */
				p34[2] = f04;
			}
			else {
				p34[0] = r;
				p34[1] = f04;
			}
		}
		else {
			if (io_ShiftKeyDown != 0) {
				p28[1] = f14;
			}
			else if (io_LeftControlKeyDown != 0) {
				p28[0] = f14;
			}
			else {
				p28[2] = f14;
			}
			if (io_ShiftKeyDown != 0 || io_LeftControlKeyDown != 0) { /* N */
				p34[2] = f04;
			}
			else {
				p34[0] = r;
				p34[1] = f04;
			}
		}
		dirty = d3_StepObjectBasisTransform(d3_DebugSelectedNode, p34, p28, handle, p44, a18);
		changed = (u8) dirty >> 1;
		dirty &= 1;
		if (dirty != 0) {
			d3_SetNodePosition(d3_DebugSelectedNode, p44);
		}
		if (changed != 0 && d3_DebugSelectedNode != d3_TopViewCamera && d3_DebugSelectedNode != d3_FrontViewCamera &&
			d3_DebugSelectedNode != d3_SideViewCamera) {
			d3_SetObjectRotation(d3_DebugSelectedNode, a18);
		}
	}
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
	return (u8) (d3_HandleDebugCameraHotkeys() | dirty) || changed;
}
