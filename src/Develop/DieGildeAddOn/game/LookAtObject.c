#include "Develop/DieGildeAddOn/game/ch_script.h"

extern char* evt_CurrentScript;
extern float flt_rad_to_deg;
void d3_TransformPoint(char* src, char* pos, float* out);
float d3_ComputeYawToTarget(int h, float* pos);
char* ch_CreateAction(char* e, int kind, ...);
void evt_LogScriptError(char* g, int h, const char* msg);

/* ADDRESS: GOLDDETL 0x0040cbc0 */
/* ADDRESS: GOLDDE 0x0040ce90 */
int LookAtObject(char** character, char** target_object)
{
	float target_position[4];
	float yaw_degrees;

	if (*character == 0 || *target_object == 0) {
		evt_LogScriptError(
			evt_CurrentScript,
			*(int*) (evt_CurrentScript + 0x118),
			"LookAtObject(): invalid dest- or targetobject"
		);
		return 1;
	}
	d3_TransformPoint(*target_object, *target_object + 0x4c, target_position);
	yaw_degrees = d3_ComputeYawToTarget(*(int*) (*character + 0x34), target_position) * flt_rad_to_deg;
	ch_CreateAction(*character, 7, (int) yaw_degrees, 0);
	return 0;
}
