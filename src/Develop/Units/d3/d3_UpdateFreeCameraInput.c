#include "Develop/Units/d2.v1/d2_gui.h"
#include "Develop/Units/d3/d3_object.h"
#include <math.h>

extern float g_6628f0;
extern float g_6628f4;
extern float g_6628f8;
extern float g_6628fc;
extern double g_6628e8;

extern int g_1041d0c;
extern int g_14ce8d8;
extern int g_14ce8d0;
extern int g_14ce8ec;
extern int g_14ce8e4;
extern int g_14ce8d4;
extern int g_14ce8f0;
extern int g_14ce8f4;
extern int g_14ce8f8;
extern int g_14ce860;
extern int g_14ce864;
extern short g_14ce8c0;
extern short g_14ce8c2;
extern int io_PolledCursorState[];
extern char g_14cf71d;
extern char g_14cf72a;
extern char g_14cf70f;
extern char g_67ab48;
extern char g_67ab49;
extern int g_6772c4;
extern int g_6b85a8;
extern int g_6b85ac;
extern int g_6b8478;
extern int g_6b847c;
extern int g_6b8480;
extern char* g_6b8484;

void io_SetMouseCursorPos(int x, int y);
char d3_StepObjectBasisTransform(int obj, float* dir, float* pos, char* g, char* outA, char* outB);
void d3_SetNodePosition(int h, char* p);
void d3_SetObjectRotation(int h, char* p);
void UpdateSceneLighting(int a);

#define FREE_CAMERA_MIN(a, b) (((a) < (b)) ? (a) : (b))

/* ADDRESS: GOLDTL 0x00449130 */
char d3_UpdateFreeCameraInput(void)
{
	char position_or_input_changed;
	char rotation_changed;
	char alternate_axis_modifier;
	char shift_down;
	int mouse_delta_y;
	int mouse_delta_x;
	float horizontal_drag_delta;
	float vertical_orbit_delta;
	float vertical_drag_delta;
	float horizontal_orbit_delta;
	float horizontal_ratio;
	float vertical_ratio;
	float horizontal_drag_scale;
	float vertical_drag_scale;
	float motion[3];
	char new_rotation[12];
	float rotate[4];
	char new_position[16];

	position_or_input_changed = 0;
	rotation_changed = 0;
	if (g_1041d0c == 0) {
		return 0;
	}
	shift_down = g_14cf72a;
	motion[0] = 0.0f;
	motion[1] = 0.0f;
	motion[2] = 0.0f;
	rotate[0] = 0.0f;
	rotate[1] = 0.0f;
	rotate[2] = 0.0f;
	alternate_axis_modifier = g_14cf71d;
	vertical_drag_delta = 0.0f;
	horizontal_drag_delta = 0.0f;
	vertical_orbit_delta = 0.0f;
	horizontal_orbit_delta = 0.0f;
	if (g_14ce8d8 != 0) {
		g_6b85a8 = g_14ce8c0;
		g_6b85ac = g_14ce8c2;
	}
	else if (
		g_14ce8d0 != 0 && *(int*) (g_1041d0c + 0x218) != 0 &&
		*(int*) (g_1041d0c + 0x218) < 5 && g_1041d0c != g_6b8478 &&
		g_1041d0c != g_6b847c && g_1041d0c != g_6b8480
	) {
		if (g_6772c4 != 0) {
			g_6772c4 = 0;
			d2_ToggleMouseClipBounds(0);
		}
		if (g_67ab48 != 0) {
			rotation_changed = 1;
			mouse_delta_x = (int) ((short*) io_PolledCursorState)[0] - g_6b85a8;
		}
		else {
			mouse_delta_x = 0;
		}
		if (g_67ab49 != 0) {
			rotation_changed = 1;
			mouse_delta_y = (int) ((short*) io_PolledCursorState)[1] - g_6b85ac;
		}
		else {
			mouse_delta_y = 0;
		}
		g_6b85a8 = ((short*) io_PolledCursorState)[0];
		g_6b85ac = ((short*) io_PolledCursorState)[1];
		horizontal_orbit_delta = (float) mouse_delta_x / (unsigned int) g_14ce860 * g_6628fc;
		vertical_orbit_delta = (float) mouse_delta_y / (unsigned int) g_14ce864 * g_6628fc;
	}
	if (g_14ce8ec != 0) {
		g_6b85a8 = ((short*) io_PolledCursorState)[0];
		g_6b85ac = ((short*) io_PolledCursorState)[1];
	}
	else if (g_14ce8e4 != 0) {
		if (g_6772c4 != 0) {
			g_6772c4 = 0;
			d2_ToggleMouseClipBounds(0);
		}
		if (g_67ab48 != 0) {
			position_or_input_changed = 1;
			mouse_delta_x = (int) ((short*) io_PolledCursorState)[0] - g_6b85a8;
		}
		else {
			mouse_delta_x = 0;
		}
		if (g_67ab49 != 0) {
			position_or_input_changed = 1;
			mouse_delta_y = (int) ((short*) io_PolledCursorState)[1] - g_6b85ac;
		}
		else {
			mouse_delta_y = 0;
		}
		g_6b85a8 = ((short*) io_PolledCursorState)[0];
		g_6b85ac = ((short*) io_PolledCursorState)[1];
		horizontal_ratio = (float) mouse_delta_x / (float) (unsigned int) g_14ce860;
		vertical_ratio = (float) mouse_delta_y / (float) (unsigned int) g_14ce864;
		horizontal_drag_scale = FREE_CAMERA_MIN(
			g_6628f0,
			(fabs((double) mouse_delta_x) + g_6628e8) * g_6628f4 / (float) (unsigned int) g_14ce860
		);
		vertical_drag_scale = FREE_CAMERA_MIN(
			g_6628f0,
			(fabs((double) mouse_delta_y) + g_6628e8) * g_6628f4 / (float) (unsigned int) g_14ce864
		);
		horizontal_drag_delta = horizontal_drag_scale * horizontal_ratio * 256.0f;
		vertical_drag_delta = vertical_drag_scale * vertical_ratio * -256.0f;
	}
	if (g_14ce8e4 == 0 && g_14ce8d0 == 0 && g_6772c4 == 0) {
		g_6772c4 = 1;
		d2_ToggleMouseClipBounds(1);
		io_SetMouseCursorPos(g_14ce8c0, g_14ce8c2);
	}
	if (g_14ce8f4 != 0) {
		rotate[2] = rotate[2] + 100.0f;
		position_or_input_changed = 1;
	}
	else if (g_14ce8f8 != 0) {
		rotate[2] = rotate[2] - 100.0f;
		position_or_input_changed = 1;
	}
	if (g_14cf70f != 0) {
		position_or_input_changed = 1;
	}
	else if (position_or_input_changed == 0 && rotation_changed == 0) {
		goto check_lighting_and_hotkeys;
	}
	if (shift_down != 0 || alternate_axis_modifier != 0) {
		motion[2] = horizontal_orbit_delta;
	}
	else {
		motion[0] = vertical_orbit_delta;
		motion[1] = horizontal_orbit_delta;
	}
	if (shift_down != 0 || alternate_axis_modifier != 0) {
		rotate[2] = vertical_drag_delta;
	}
	else {
		rotate[0] = horizontal_drag_delta;
		rotate[1] = (float) ((unsigned char) g_14cf70f * 0x28) + vertical_drag_delta;
	}
	if (position_or_input_changed != 0 || rotation_changed != 0) {
		char transform_change_flags = d3_StepObjectBasisTransform(
			g_1041d0c,
			rotate,
			motion,
			g_6b8484,
			new_position,
			new_rotation
		);
		rotation_changed = ((unsigned char) transform_change_flags >> 1);
		position_or_input_changed = transform_change_flags & 1;
		if (position_or_input_changed != 0) {
			d3_SetNodePosition(g_1041d0c, new_position);
		}
		if (rotation_changed != 0) {
			d3_SetObjectRotation(g_1041d0c, new_rotation);
		}
	}
check_lighting_and_hotkeys:
	if (g_14ce8d4 != 0) {
		UpdateSceneLighting(0);
		position_or_input_changed = 1;
	}
	if (g_14ce8f0 != 0) {
		UpdateSceneLighting(0);
		position_or_input_changed = 1;
	}
	return (d3_HandleDebugCameraHotkeys() | position_or_input_changed) || rotation_changed;
}
