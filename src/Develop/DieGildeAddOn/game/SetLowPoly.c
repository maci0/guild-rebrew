#include "Develop/DieGildeAddOn/game/ch_script.h"

extern char* evt_CurrentScript;
extern char str_SetLowPoly_invalid_character_or_dummy[];

void evt_LogScriptError(void*, int, void*);

/* ADDRESS: GOLDDETL 0x0040cdb0 */
/* ADDRESS: GOLDDE 0x0040d080 */
int SetLowPoly(char** target, int* on)
{
	void* script;

	if (*target == 0) {
		script = *(void**) ((char*) &evt_CurrentScript);
		evt_LogScriptError(script, *(int*) ((char*) script + 0x118), str_SetLowPoly_invalid_character_or_dummy);
		return 1;
	}
	if (*on != 0) {
		*(short*) (*target + 0x8c) |= 0x200;
	}
	else {
		*(short*) (*target + 0x8c) &= ~0x200;
	}
	return 1;
}
