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
extern char io_LeftControlKeyDown;
extern char io_TabKeyDown;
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
char d3_StepObjectBasisTransform(int obj, float* dir, float* pos, char* g, char* outA, char* outB);
void d3_SetNodePosition(int h, char* p);
void d3_SetObjectRotation(int h, char* p);
void UpdateSceneLighting(int a);

/* ADDRESS: GOLDTL 0x00449130 */
int d3_UpdateFreeCameraInput(void)
{
	char position_or_input_changed;
	char rotation_changed;
	char alternate_axis_modifier;
	char shift_down;
	int mouse_delta_x;
	int mouse_delta_y;
	float horizontal_orbit_delta;
	float vertical_drag_delta;
	float vertical_orbit_delta;
	float horizontal_drag_delta;
	double horizontal_drag_scale;
	double vertical_drag_scale;
	float motion[3];
	char new_rotation[16];
	float rotate[3];
	char new_position[16];

	position_or_input_changed = 0;
	rotation_changed = 0;
	if (d3_DebugSelectedNode == 0) {
		return 0;
	}
	shift_down = io_ShiftKeyDown;
	motion[0] = 0.0f;
	motion[1] = 0.0f;
	motion[2] = 0.0f;
	rotate[0] = 0.0f;
	rotate[1] = 0.0f;
	rotate[2] = 0.0f;
	alternate_axis_modifier = io_LeftControlKeyDown;
	vertical_drag_delta = 0.0f;
	horizontal_drag_delta = 0.0f;
	vertical_orbit_delta = 0.0f;
	horizontal_orbit_delta = 0.0f;
	if (io_LeftButtonPressed != 0) {
		d3_FreeCamLastMouseX = io_ActiveCursorX;
		d3_FreeCamLastMouseY = io_ActiveCursorY;
	}
	else if (
		io_LeftButtonHeld != 0 && *(int*) (d3_DebugSelectedNode + 0x218) != 0 &&
		*(int*) (d3_DebugSelectedNode + 0x218) < 5 && d3_DebugSelectedNode != d3_TopViewCamera &&
		d3_DebugSelectedNode != d3_FrontViewCamera && d3_DebugSelectedNode != d3_SideViewCamera
	) {
		if (CursorOsBypass != 0) {
			CursorOsBypass = 0;
			d2_ToggleMouseClipBounds(0);
		}
		if (d3_DebugMouseAxisXEnabled != 0) {
			rotation_changed = 1;
			mouse_delta_x = (int) io_PolledCursorState - d3_FreeCamLastMouseX;
		}
		else {
			mouse_delta_x = 0;
		}
		if (d3_DebugMouseAxisYEnabled != 0) {
			rotation_changed = 1;
			mouse_delta_y = (int) io_PolledCursorY - d3_FreeCamLastMouseY;
		}
		else {
			mouse_delta_y = 0;
		}
		d3_FreeCamLastMouseX = io_PolledCursorState;
		d3_FreeCamLastMouseY = io_PolledCursorY;
		vertical_orbit_delta = (float) mouse_delta_y / (unsigned int) d3_ScreenHeight * flt_pi;
		horizontal_orbit_delta = (float) mouse_delta_x / (unsigned int) d3_ScreenWidth * flt_pi;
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
			position_or_input_changed = 1;
			mouse_delta_x = (int) io_PolledCursorState - d3_FreeCamLastMouseX;
		}
		else {
			mouse_delta_x = 0;
		}
		if (d3_DebugMouseAxisYEnabled != 0) {
			position_or_input_changed = 1;
			mouse_delta_y = (int) io_PolledCursorY - d3_FreeCamLastMouseY;
		}
		else {
			mouse_delta_y = 0;
		}
		d3_FreeCamLastMouseX = io_PolledCursorState;
		d3_FreeCamLastMouseY = io_PolledCursorY;
		horizontal_drag_delta = (float) ((double) mouse_delta_x / (double) (unsigned int) d3_ScreenWidth);
		vertical_drag_delta = (float) mouse_delta_y / (float) d3_ScreenHeight;
		horizontal_drag_scale =
			(double) (unsigned int) d3_ScreenWidth / ((fabs((double) mouse_delta_x) + dbl_1_0_alt) * flt_30_0);
		horizontal_drag_scale = flt_3_0 < horizontal_drag_scale ? flt_3_0 : horizontal_drag_scale;
		vertical_drag_scale = ((fabs((double) mouse_delta_y) + dbl_1_0_alt) * flt_30_0 / (float) d3_ScreenHeight);
		vertical_drag_scale = flt_3_0 < vertical_drag_scale ? flt_3_0 : vertical_drag_scale;
		horizontal_drag_delta = horizontal_drag_delta * (float) horizontal_drag_scale * 256.0f;
		vertical_drag_delta = vertical_drag_delta * (float) vertical_drag_scale * -256.0f;
	}
	if (io_RightButtonHeld == 0 && io_LeftButtonHeld == 0 && CursorOsBypass == 0) {
		CursorOsBypass = 1;
		d2_ToggleMouseClipBounds(1);
		io_SetMouseCursorPos(io_ActiveCursorX, io_ActiveCursorY);
	}
	if (io_MouseWheelDown != 0) {
		rotate[2] = flt_100_0 + rotate[2];
		position_or_input_changed = 1;
	}
	else if (io_MouseWheelUp != 0) {
		rotate[2] = rotate[2] - flt_100_0;
		position_or_input_changed = 1;
	}
	if (io_TabKeyDown != 0) {
		position_or_input_changed = 1;
	}
	else if (position_or_input_changed == 0 && rotation_changed == 0) {
		goto check_lighting_and_hotkeys;
	}
	if (shift_down != 0 || alternate_axis_modifier != 0) {
		motion[2] = horizontal_orbit_delta;
	}
	else {
		motion[1] = horizontal_orbit_delta;
		motion[0] = vertical_orbit_delta;
	}
	if (shift_down != 0 || alternate_axis_modifier != 0) {
		rotate[2] = vertical_drag_delta;
	}
	else {
		rotate[0] = horizontal_drag_delta;
		rotate[1] = (float) ((unsigned char) io_TabKeyDown * 0x28) + vertical_drag_delta;
	}
	if (position_or_input_changed != 0 || rotation_changed != 0) {
		char transform_change_flags = d3_StepObjectBasisTransform(
			d3_DebugSelectedNode,
			rotate,
			motion,
			d3_ActiveCamera,
			new_position,
			new_rotation
		);
		rotation_changed = ((unsigned char) transform_change_flags >> 1);
		position_or_input_changed = transform_change_flags & 1;
		if (position_or_input_changed != 0) {
			d3_SetNodePosition(d3_DebugSelectedNode, new_position);
		}
		if (rotation_changed != 0) {
			d3_SetObjectRotation(d3_DebugSelectedNode, new_rotation);
		}
	}
check_lighting_and_hotkeys:
	if (io_LeftButtonClicked != 0) {
		UpdateSceneLighting(0);
		position_or_input_changed = 1;
	}
	if (io_RightButtonReleased != 0) {
		UpdateSceneLighting(0);
		position_or_input_changed = 1;
	}
	if ((d3_HandleDebugCameraHotkeys() | position_or_input_changed) == 0 && rotation_changed == 0) {
		return 0;
	}
	return 1;
}
