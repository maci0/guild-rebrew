#include "Develop/DieGildeAddOn/game/ch_motion.h"
#include "Develop/DieGildeAddOn/game/ch_script.h"
#include "Develop/Units/d3/d3_object.h"

extern float d3_UnitAxisVectors[3];
void d3_TransformPoint(char* src, char* pos, float* out);
void d3_TransformDirection(char* src, float* v, float* out);
void d3_SetObjectRotation(char* h, float* v);
void evt_LogScriptError(char* g, int h, const char* msg);

/* ADDRESS: GOLDDETL 0x0040cc40 */
/* ADDRESS: GOLDDE 0x0040cf10 */
int SetCharacterToDummy(char** character, char** dummy)
{
	float rotation[3];
	float dummy_direction[3];
	float position[4];

	if (*character == 0 || *dummy == 0) {
		evt_LogScriptError(
			evt_CurrentScript,
			*(int*) (evt_CurrentScript + 0x118),
			"SetCharacterToDummy(): invalid character or dummy"
		);
		return 1;
	}
	d3_TransformPoint(*dummy, *dummy + 0x4c, position);
	ch_SetPosition(*character, position, 1);
	rotation[0] = 0.0f;
	rotation[1] = 0.0f;
	rotation[2] = 0.0f;
	d3_TransformDirection(*dummy, d3_UnitAxisVectors, dummy_direction);
	rotation[1] = d3_SignedPlanarAngle(d3_UnitAxisVectors, dummy_direction);
	d3_SetObjectRotation(*(char**) (*character + 0x34), rotation);
	return 0;
}
