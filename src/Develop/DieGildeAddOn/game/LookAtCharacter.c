#include "Develop/DieGildeAddOn/game/ch_script.h"

extern char* evt_CurrentScript;
float d3_ComputeYawToTarget(int h, char* pos);
void d3_WrapEulerAnglesPi(float* out, char* base, float* a, float* b);
char* ch_CreateAction(char* e, int kind, ...);
void evt_LogScriptError(char* g, int h, const char* msg);

/* ADDRESS: GOLDDE 0x0040cad0 */
int LookAtCharacter(char** a, char** b)
{
	float yaw_radians;
	float turn_angles[3];
	float wrapped_rotation[3];
	float wrapped_turn[3];
	char* actor;

	if (*a == 0 || *b == 0) {
		evt_LogScriptError(evt_CurrentScript, *(int*) (evt_CurrentScript + 0x118), "invalid object");
		return 1;
	}
	yaw_radians = d3_ComputeYawToTarget(*(int*) (*a + 0x34), *(char**) (*b + 0x34) + 0x4c);
	turn_angles[0] = 0.0f;
	turn_angles[1] = yaw_radians;
	turn_angles[2] = 0.0f;
	d3_WrapEulerAnglesPi(turn_angles, *(char**) (*a + 0x34) + 0x84, wrapped_turn, wrapped_rotation);
	actor = *a;
	turn_angles[0] += *(float*) (*(char**) (actor + 0x34) + 0x84);
	turn_angles[1] += *(float*) (*(char**) (actor + 0x34) + 0x88);
	turn_angles[2] += *(float*) (*(char**) (actor + 0x34) + 0x8c);
	ch_CreateAction(actor, 7, (int) (yaw_radians * 57.2957763671875f), 0);
	return 0;
}
