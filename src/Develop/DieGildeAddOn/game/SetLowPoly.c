#include "Develop/DieGildeAddOn/game/ch_script.h"


extern char* evt_CurrentScript;
extern char str_SetLowPoly_invalid_character_or_dummy[];

void __cdecl evt_LogScriptError(void*, int, void*);

/* ADDRESS: GOLDDE 0x0040cdb0 */
int __cdecl SetLowPoly(char** pp, int* on)
{
	void* g;

	if (*pp == 0) {
		g = *(void**) ((char*)&evt_CurrentScript);
		evt_LogScriptError(g, *(int*) ((char*) g + 0x118), str_SetLowPoly_invalid_character_or_dummy);
		return 1;
	}
	if (*on != 0) {
		*(short*) (*pp + 0x8c) |= 0x200;
	} else {
		*(short*) (*pp + 0x8c) &= ~0x200;
	}
	return 1;
}
