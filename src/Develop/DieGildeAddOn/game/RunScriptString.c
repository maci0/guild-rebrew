/* clang-format off */
#include "Develop/DieGildeAddOn/game/evt_script_record.h"
/* clang-format on */
extern char* evt_CurrentScript;
EVT_SCRIPT_RECORD* evt_LoadGfxScript(int id);
void evt_CallScriptFunction(char* o, int n, ...);

char* RunScriptString(int* a, int* b)
{
	EVT_SCRIPT_RECORD* o;

	o = evt_LoadGfxScript(*a);
	if (o == 0) {
		return 0;
	}
	o->f_104 = *(int*) (evt_CurrentScript + 0x104);
	o->f_c8c = *(int*) (evt_CurrentScript + 0xc8c);
	o->f_c90 = *(int*) (evt_CurrentScript + 0xc90);
	evt_CallScriptFunction((char*) o, 1, *b);
	return (char*) o;
}
