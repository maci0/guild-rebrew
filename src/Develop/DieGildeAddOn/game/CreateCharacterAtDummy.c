/* clang-format off */
#include "Develop/DieGildeAddOn/game/ch_script.h"
#include "Develop/Units/d3/d3_object.h"
#include <string.h>

#include "Develop/DieGildeAddOn/game/ch_character_record.h"
/* clang-format on */
extern float d3_UnitAxisVectors[3];

void evt_LogScriptError(char*, int, const char*);
void d3_TransformPoint(char*, char*, float*);
/* clang-format off */
#include "Develop/DieGildeAddOn/game/ch_motion.h"
/* clang-format on */
void d3_TransformDirection(char*, float*, float*);
void d3_SetObjectRotation(void*, float*);
void d3_SetNodePosition(void*, float*);

/* CreateCharacterAtDummy(): loads a character at a dummy object, facing
 * along the dummy's forward axis. */
/* ADDRESS: GOLD 0x0040ba90 */
/* ADDRESS: GOLDTL 0x0040c9b0 */
/* ADDRESS: GOLDDETL 0x0040b7c0 */
/* ADDRESS: GOLDDE 0x0040ba90 */
char* CreateCharacterAtDummy(char** file, char** dummy, char** name)
{
	char* ch;
	float rot[3];
	float dir[3];
	float pos[4];

	if (*dummy == 0) {
		evt_LogScriptError(
			evt_CurrentScript,
			*(int*) (evt_CurrentScript + 0x118),
			"CreateCharacterAtDummy(): invalid dummy"
		);
		return 0;
	}
	d3_TransformPoint(*dummy, *dummy + 0x4c, pos);
	ch = ch_CreateAtPosition(*file, pos);
	if (ch != 0) {
		strcpy(ch + 8, *name);
		strcpy(((CH_CHARACTER_RECORD*) ch)->f_34.p, *name);
		rot[0] = 0.0f;
		rot[1] = 0.0f;
		rot[2] = 0.0f;
		d3_TransformDirection(*dummy, d3_UnitAxisVectors, dir);
		rot[1] = d3_SignedPlanarAngle(d3_UnitAxisVectors, dir);
		d3_SetObjectRotation(((CH_CHARACTER_RECORD*) ch)->f_34.vp, rot);
		d3_SetNodePosition(((CH_CHARACTER_RECORD*) ch)->f_34.vp, pos);
		((CH_CHARACTER_RECORD*) ch)->f_30 = *(int*) (evt_CurrentScript + 0x104);
	}
	else {
		evt_LogScriptError(
			evt_CurrentScript,
			*(int*) (evt_CurrentScript + 0x118),
			"CreateCharacterAtDummy(): Could not load character"
		);
	}
	return ch;
}
