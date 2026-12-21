#include "Develop/DieGildeAddOn/game/ch_script.h"

extern char* evt_WaitingScriptTask;
extern char* evt_CurrentScript;
char* ch_QueueStandUpAnimation(char* e, int v);
void evt_LogScriptError(char* g, int h, const char* msg);

/* ADDRESS: GOLDDETL 0x0040c640 */
/* ADDRESS: GOLD 0x0040c910 */
/* ADDRESS: GOLDDE 0x0040c910 */
int GetUp(char** character, int* animation_name)
{
	if (evt_WaitingScriptTask != 0 && *(void**) (evt_WaitingScriptTask + 0x44) == (void*) GetUp) {
		if (*(int*) (*character + 0x128) != 0) {
			*(void**) (evt_CurrentScript + 0xc60) = (void*) GetUp;
		}
		return 0;
	}
	if (*character == 0) {
		evt_LogScriptError(evt_CurrentScript, *(int*) (evt_CurrentScript + 0x118), "GetUp(): Invalid character");
		return 1;
	}
	ch_QueueStandUpAnimation(*character, *animation_name);
	if (*(int*) (evt_CurrentScript + 0xc84) == 1) {
		*(void**) (evt_CurrentScript + 0xc60) = (void*) GetUp;
	}
	return 0;
}
