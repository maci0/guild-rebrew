#include "Develop/Units/d2.v1/d2_gui.h"
#include "Develop/Units/d3/d3_object.h"
extern float flt_100_0;
extern float flt_30_0;
extern float flt_pi;
extern float flt_3_0;
#include <math.h>
extern double dbl_1_0_alt;

extern int d3_DebugSelectedNode;
extern int io_LeftButtonPressed;
extern int io_LeftButtonHeld;
extern int io_RightButtonPressed;
extern int io_RightButtonHeld;
extern int io_LeftButtonClicked;
extern int io_RightButtonReleased;
extern int io_MouseWheelDown;
extern int io_MouseWheelUp;
extern int d3_ScreenWidth;
extern int d3_ScreenHeight;
extern short io_ActiveCursorX;
extern short io_PolledCursorState;
extern char io_ShiftKeyDown;
extern char g_14cf71d;
extern char g_14cf70f;
extern char d3_DebugMouseAxisXEnabled;
extern char d3_DebugMouseAxisYEnabled;
extern int CursorOsBypass;
extern int d3_FreeCamLastMouseX;
extern int d3_FreeCamLastMouseY;
extern int d3_TopViewCamera;
extern int d3_FrontViewCamera;
extern int d3_SideViewCamera;
extern char* d3_ActiveCamera;

void io_SetMouseCursorPos(int x, int y);
char d3_StepObjectBasisTransform(int obj, float* a1, float* a2, char* g, char* a5,
	char* a6);
void d3_SetNodePosition(int h, char* p);
void d3_SetObjectRotation(int h, char* p);
void UpdateSceneLighting(int a);

/* ADDRESS: GOLDTL 0x00449130 */
int d3_UpdateFreeCameraInput(void)
{
	char v14;
	char v15;
	char v1;
	char v2;
	int dx;
	int dy;
	float v18;
	float v19;
	float v20;
	float v21;
	double scale0;
	double scale1;
	float motion[3];
	char v7[12];
	float rotate[3];
	char v8[16];

	v14 = 0;
	v15 = 0;
	if (d3_DebugSelectedNode == 0) {
		return 0;
	}
	v2 = io_ShiftKeyDown;
	motion[0] = 0.0f;
	motion[1] = 0.0f;
	motion[2] = 0.0f;
	rotate[0] = 0.0f;
	rotate[1] = 0.0f;
	rotate[2] = 0.0f;
	v1 = g_14cf71d;
	v19 = 0.0f;
	v21 = 0.0f;
	v20 = 0.0f;
	v18 = 0.0f;
	if (io_LeftButtonPressed != 0) {
		d3_FreeCamLastMouseX = io_ActiveCursorX;
		d3_FreeCamLastMouseY = io_ActiveCursorY;
	}
	else if (io_LeftButtonHeld != 0 && *(int*) (d3_DebugSelectedNode + 0x218) != 0 &&
			 *(int*) (d3_DebugSelectedNode + 0x218) < 5 && d3_DebugSelectedNode != d3_TopViewCamera &&
			 d3_DebugSelectedNode != d3_FrontViewCamera && d3_DebugSelectedNode != d3_SideViewCamera) {
		if (CursorOsBypass != 0) {
			CursorOsBypass = 0;
			d2_ToggleMouseClipBounds(0);
		}
		if (d3_DebugMouseAxisXEnabled != 0) {
			v15 = 1;
			dx = (int) io_PolledCursorState - d3_FreeCamLastMouseX;
		}
		else {
			dx = 0;
		}
		if (d3_DebugMouseAxisYEnabled != 0) {
			v15 = 1;
			dy = (int) io_PolledCursorY - d3_FreeCamLastMouseY;
		}
		else {
			dy = 0;
		}
		d3_FreeCamLastMouseX = io_PolledCursorState;
		d3_FreeCamLastMouseY = io_PolledCursorY;
		v18 = (float) dx / d3_ScreenWidth * flt_pi;
		v20 = (float) dy / d3_ScreenHeight * flt_pi;
	}
	if (io_RightButtonPressed != 0) {
		d3_FreeCamLastMouseX = io_PolledCursorState;
		d3_FreeCamLastMouseY = io_PolledCursorY;
	}
	else if (io_RightButtonHeld != 0) {
		if (CursorOsBypass != 0) {
			CursorOsBypass = 0;
			d2_ToggleMouseClipBounds(0);
		}
		if (d3_DebugMouseAxisXEnabled != 0) {
			v14 = 1;
			dx = (int) io_PolledCursorState - d3_FreeCamLastMouseX;
		}
		else {
			dx = 0;
		}
		if (d3_DebugMouseAxisYEnabled != 0) {
			v14 = 1;
			dy = (int) io_PolledCursorY - d3_FreeCamLastMouseY;
		}
		else {
			dy = 0;
		}
		d3_FreeCamLastMouseY = io_PolledCursorY;
		d3_FreeCamLastMouseX = io_PolledCursorState;
		v21 = (float) ((double) dx / (double) (unsigned int) d3_ScreenWidth);
		v19 = (float) ((double) dy / (double) (unsigned int) d3_ScreenHeight);
		scale0 = (double) (unsigned int) d3_ScreenWidth / ((fabs((double) dx) + dbl_1_0_alt) * flt_30_0);
		if (flt_3_0 < scale0) {
			scale0 = flt_3_0;
		}
		scale1 = ((fabs((double) dy) + dbl_1_0_alt) * flt_30_0 / (float) (unsigned int) d3_ScreenHeight);
		if (flt_3_0 < scale1) {
			scale1 = flt_3_0;
		}
		v21 = v21 * scale0 * 256.0f;
		v19 = v19 * scale1 * -256.0f;
	}
	if (io_RightButtonHeld == 0 && io_LeftButtonHeld == 0 && CursorOsBypass == 0) {
		CursorOsBypass = 1;
		d2_ToggleMouseClipBounds(1);
		io_SetMouseCursorPos(io_ActiveCursorX, io_ActiveCursorY);
	}
	if (io_MouseWheelDown != 0) {
		rotate[2] = rotate[2] + flt_100_0;
		v14 = 1;
	}
	else if (io_MouseWheelUp != 0) {
		rotate[2] = rotate[2] - flt_100_0;
		v14 = 1;
	}
	if (g_14cf70f != 0) {
		v14 = 1;
	}
	else if (v14 == 0 && v15 == 0) {
		goto label_4495a3;
	}
	if (v2 != 0 || v1 != 0) {
		motion[2] = v18;
	}
	else {
		motion[1] = v18;
		motion[0] = v20;
	}
	if (v2 != 0 || v1 != 0) {
		rotate[2] = v19;
	}
	else {
		rotate[0] = v21;
		rotate[1] = (float) ((unsigned char) g_14cf70f * 0x28) + v19;
	}
	if (v14 != 0 || v15 != 0) {
		char v3 = d3_StepObjectBasisTransform(d3_DebugSelectedNode, rotate, motion, d3_ActiveCamera, v8, v7);
		v15 = ((unsigned char) v3 >> 1);
		v14 = v3 & 1;
		if (v14 != 0) {
			d3_SetNodePosition(d3_DebugSelectedNode, v8);
		}
		if (v15 != 0) {
			d3_SetObjectRotation(d3_DebugSelectedNode, v7);
		}
	}
label_4495a3:
	if (io_LeftButtonClicked != 0) {
		UpdateSceneLighting(0);
		v14 = 1;
	}
	if (io_RightButtonReleased != 0) {
		UpdateSceneLighting(0);
		v14 = 1;
	}
	if ((d3_HandleDebugCameraHotkeys() | v14) == 0 && v15 == 0) {
		return 0;
	}
	return 1;
}
