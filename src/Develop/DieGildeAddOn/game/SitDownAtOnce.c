#include "Develop/DieGildeAddOn/game/ch_script.h"
#include "Develop/DieGildeAddOn/game/game_data.h"

extern char* evt_CurrentScript;
void evt_LogScriptError(char* g, int h, const char* msg);

/* ADDRESS: GOLDDETL 0x0040c5a0 */
/* ADDRESS: GOLDDE 0x0040c870 */
int SitDownAtOnce(char** character, char** animation_name)
{
	char* action;

	if (evt_WaitingScriptTask != 0 && *(void**) (evt_WaitingScriptTask + 0x44) == (void*) SitDownAtOnce) {
		if (*(int*) (*character + 0x128) != 0) {
			*(void**) (evt_CurrentScript + 0xc60) = (void*) SitDownAtOnce;
		}
		return 0;
	}
	if (*character == 0) {
		evt_LogScriptError(evt_CurrentScript, *(int*) (evt_CurrentScript + 0x118), "SitDown(): Invalid character");
		return 1;
	}
	action = CreateAnimationEvent(*character, *animation_name);
	if (action != 0) {
		*(int*) (action + 0x18c) |= 1;
	}
	if (*(int*) (evt_CurrentScript + 0xc84) == 1) {
		*(void**) (evt_CurrentScript + 0xc60) = (void*) SitDownAtOnce;
	}
	return 0;
}
