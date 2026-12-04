#include "Develop/DieGildeAddOn/game/evt_script_record.h"
#include "Develop/DieGildeAddOn/game/game_data.h"


EVT_SCRIPT_RECORD* __cdecl evt_LoadGfxScript(int);
#include "Develop/DieGildeAddOn/game/client_script_runtime.h"

/* ADDRESS: GOLDDE 0x004249b0 */
int __cdecl evt_LoadAndRunGfxScript(int a1, int a2, int a3)
{
	int result;
	EVT_SCRIPT_RECORD* script;

	script = evt_LoadGfxScript(a3);
	if (script != 0) {
		evt_RunScript((void *) script);
		result = script->f_100;
		evt_LastGfxScriptId = result;
		return result;
	}
	evt_LastGfxScriptId = -1;
	return -1;
}
