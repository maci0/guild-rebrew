#include "Develop/DieGildeAddOn/game/ch_script.h"



#include "Develop/DieGildeAddOn/game/ch_character_record.h"
extern char* evt_CurrentScript;
#include "Develop/DieGildeAddOn/game/ch_motion.h"
void __cdecl evt_LogScriptError(char* g, int h, const char* msg);

/* ADDRESS: GOLDDE 0x0040b740 */
char* __cdecl CreateCharacter(char** a, float* b, float* c, float* d)
{
	float v[4];
	char* o;

	v[0] = *b;
	v[1] = *c;
	v[2] = *d;
	o = ch_CreateAtPosition(*a, v);
	if (o == 0) {
		evt_LogScriptError(evt_CurrentScript, *(int*) (evt_CurrentScript + 0x118), "object not created");
	} else {
		((CH_CHARACTER_RECORD*) o)->f_30 = *(int*) (evt_CurrentScript + 0x104);
	}
	return o;
}
