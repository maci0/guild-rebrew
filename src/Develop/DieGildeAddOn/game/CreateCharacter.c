#include "Develop/DieGildeAddOn/game/ch_character_record.h"
#include "Develop/DieGildeAddOn/game/ch_motion.h"
#include "Develop/DieGildeAddOn/game/ch_script.h"
void evt_LogScriptError(char* g, int h, const char* msg);

/* ADDRESS: GOLDDETL 0x0040b740 */
/* ADDRESS: GOLDDE 0x0040ba10 */
char* CreateCharacter(char** resource, float* x, float* y, float* z)
{
	float position[4];
	char* character;

	position[0] = *x;
	position[1] = *y;
	position[2] = *z;
	character = ch_CreateAtPosition(*resource, position);
	if (character == 0) {
		evt_LogScriptError(
			evt_CurrentScript,
			*(int*) (evt_CurrentScript + 0x118),
			"CreateCharacter(): Could not load character"
		);
	}
	else {
		((CH_CHARACTER_RECORD*) character)->f_30 = *(int*) (evt_CurrentScript + 0x104);
	}
	return character;
}
