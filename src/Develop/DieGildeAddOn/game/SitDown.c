#include "Develop/DieGildeAddOn/game/ch_script.h"
#include "Develop/DieGildeAddOn/game/game_data.h"

extern char* evt_WaitingScriptTask;
extern char* evt_CurrentScript;
void evt_LogScriptError(char* g, int h, const char* msg);

/* ADDRESS: GOLDDETL 0x0040c510 */
/* ADDRESS: GOLD 0x0040c7e0 */
int SitDown(char** character, char** animation_name)
{
	if (evt_WaitingScriptTask != 0 && *(void**) (evt_WaitingScriptTask + 0x44) == (void*) SitDown) {
		if (*(int*) (*character + 0x128) != 0) {
			*(void**) (evt_CurrentScript + 0xc60) = (void*) SitDown;
		}
		return 0;
	}
	if (*character == 0) {
		evt_LogScriptError(evt_CurrentScript, *(int*) (evt_CurrentScript + 0x118), "SitDown(): Invalid character");
		return 1;
	}
	CreateAnimationEvent(*character, *animation_name);
	if (*(int*) (evt_CurrentScript + 0xc84) == 1) {
		*(void**) (evt_CurrentScript + 0xc60) = (void*) SitDown;
	}
	return 0;
}
