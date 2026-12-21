extern int cut_SkipMode;
#include "Develop/DieGildeAddOn/game/game_data.h"

int main_RunFrameLoop(int, int);
int evt_FindScriptById(int);

/* ADDRESS: GOLDDETL 0x004d0ee0 */
/* ADDRESS: GOLDDE 0x004e2c70 */
void cut_WaitForScript(int scriptId)
{
	if (cut_SkipMode == 0 && main_RunFrameLoop(0, cut_EventLoopFlags | 0x8000) != 0) {
		while (evt_FindScriptById(scriptId) != 0 && main_RunFrameLoop(0, cut_EventLoopFlags | 0x8000) != 0) {
		}
	}
}
