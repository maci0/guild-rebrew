#include "Develop/DieGildeAddOn/game/evt_script_record.h"
#include "Develop/DieGildeAddOn/game/game_data.h"

EVT_SCRIPT_RECORD* evt_LoadGfxScript(int);
#include "Develop/DieGildeAddOn/game/client_script_runtime.h"

/* ADDRESS: GOLDDETL 0x004249b0 */
/* ADDRESS: GOLDDE 0x0042b6c0 */
int evt_LoadAndRunGfxScript(int a1, int a2, int script_name)
{
	int result;
	EVT_SCRIPT_RECORD* script;

	script = evt_LoadGfxScript(script_name);
	if (script != 0) {
		evt_RunScript((void*) script);
		result = script->f_100;
		evt_LastGfxScriptId = result;
		return result;
	}
	evt_LastGfxScriptId = -1;
	return -1;
}
