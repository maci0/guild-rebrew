#include "Develop/DieGildeAddOn/game/evt_script_record.h"
extern char* evt_CurrentScript;



EVT_SCRIPT_RECORD* __cdecl evt_LoadGfxScript(int);
#include "Develop/DieGildeAddOn/game/client_script_runtime.h"

/* ADDRESS: GOLDDE 0x0040b2e0 */
char* __cdecl RunScript(int* scriptName)
{
	EVT_SCRIPT_RECORD* p;

	p = evt_LoadGfxScript(*scriptName);
	if (p == 0) {
		return 0;
	}
	p->f_104 = *(int*) (evt_CurrentScript + 0x104);
	p->f_c8c = *(int*) (evt_CurrentScript + 0xc8c);
	p->f_c90 = *(int*) (evt_CurrentScript + 0xc90);
	evt_RunScript((char *) p);
	return (char *) p;
}
