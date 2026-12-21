#include "Develop/DieGildeAddOn/game/ch_script.h"

extern char* evt_WaitingScriptTask;
extern char* evt_CurrentScript;
int ch_QueueTakeObjectLeft(char* e, char* name, char* src, int param);
void evt_LogScriptError(char* g, int h, const char* msg);

/* ADDRESS: GOLDDETL 0x0040c170 */
/* ADDRESS: GOLD 0x0040c440 */
/* ADDRESS: GOLDDE 0x0040c440 */
int TakeObjectLeft(char** character, char** name, int* param, char** src)
{
	if (evt_WaitingScriptTask != 0 && *(void**) (evt_WaitingScriptTask + 0x44) == (void*) TakeObjectLeft) {
		if (*(int*) (*character + 0x128) != 0) {
			*(void**) (evt_CurrentScript + 0xc60) = (void*) TakeObjectLeft;
		}
		return 0;
	}
	if (*character == 0) {
		evt_LogScriptError(
			evt_CurrentScript,
			*(int*) (evt_CurrentScript + 0x118),
			"TakeObjectLeft(): Invalid character"
		);
		return 1;
	}
	if (*src == 0) {
		evt_LogScriptError(evt_CurrentScript, *(int*) (evt_CurrentScript + 0x118), "TakeObjectLeft(): Invalid dummy");
		return 1;
	}
	ch_QueueTakeObjectLeft(*character, *name, *src, *param);
	if (*(int*) (evt_CurrentScript + 0xc84) == 1) {
		*(void**) (evt_CurrentScript + 0xc60) = (void*) TakeObjectLeft;
	}
	return 0;
}
