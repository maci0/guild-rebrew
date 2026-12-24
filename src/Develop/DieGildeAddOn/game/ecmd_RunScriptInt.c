#include "Develop/DieGildeAddOn/game/evt_script_record.h"
extern char* evt_CurrentScript;
EVT_SCRIPT_RECORD* evt_LoadGfxScript(int id);
void evt_CallScriptFunction(char* o, int n, ...);

/* ADDRESS: GOLDTL 0x0040c4c0 */
/* ADDRESS: GOLDDETL 0x0040b340 */
/* ADDRESS: GOLD 0x0040b680 */
/* ADDRESS: GOLDDE 0x0040b680 */
char* ecmd_RunScriptInt(int* script_name, int* argument)
{
	EVT_SCRIPT_RECORD* script;

	script = evt_LoadGfxScript(*script_name);
	if (script == 0) {
		return 0;
	}
	script->f_104 = *(int*) (evt_CurrentScript + 0x104);
	script->f_c8c = *(int*) (evt_CurrentScript + 0xc8c);
	script->f_c90 = *(int*) (evt_CurrentScript + 0xc90);
	evt_CallScriptFunction((char*) script, 1, *argument);
	return (char*) script;
}
