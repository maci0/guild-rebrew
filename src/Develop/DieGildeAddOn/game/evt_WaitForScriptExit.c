/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"


#include "Develop/DieGildeAddOn/game/script_flags.h"
/* clang-format on */
char* evt_FindScriptById(int);
void main_RunFrameLoop(int, unsigned int);

/* ADDRESS: GOLDDETL 0x00519c50 */
/* ADDRESS: GOLDDE 0x0052bb70 */
void evt_WaitForScriptExit(int script_id)
{
	unsigned int fl;
	char* script;

	fl = ((*(unsigned int*) &main_LoopFlags) & 0xffffff3f) | 0x100200;
	for (script = evt_FindScriptById(script_id); script != 0 && (script[0x124] & evt_SCRIPT_RUNNING) != 0;
		 script = evt_FindScriptById(script_id)) {
		main_RunFrameLoop(0, fl);
	}
}
