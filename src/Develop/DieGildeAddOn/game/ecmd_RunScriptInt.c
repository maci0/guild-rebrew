

#include "Develop/DieGildeAddOn/game/evt_script_record.h"
extern char* evt_CurrentScript;
EVT_SCRIPT_RECORD* __cdecl evt_LoadGfxScript(int id);
void __cdecl evt_CallScriptFunction(char* o, int n, ...);

/* ADDRESS: GOLDDE 0x0040b340 */
char* __cdecl ecmd_RunScriptInt(int* a, int* b)
{
	EVT_SCRIPT_RECORD* o;

	o = evt_LoadGfxScript(*a);
	if (o == 0) {
		return 0;
	}
	o->f_104 = *(int*) (evt_CurrentScript + 0x104);
	o->f_c8c = *(int*) (evt_CurrentScript + 0xc8c);
	o->f_c90 = *(int*) (evt_CurrentScript + 0xc90);
	evt_CallScriptFunction((char *) o, 1, *b);
	return (char *) o;
}
