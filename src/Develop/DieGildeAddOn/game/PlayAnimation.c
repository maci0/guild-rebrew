#include "Develop/DieGildeAddOn/game/ch_script.h"

extern char* evt_WaitingScriptTask;
extern char* evt_CurrentScript;
int ch_QueuePlayAnimation(char* e, char* name, int param);
void evt_LogScriptError(char* g, int h, const char* msg);

/* ADDRESS: GOLDDETL 0x0040bbf0 */
/* ADDRESS: GOLDDE 0x0040bec0 */
int PlayAnimation(char** character, char** name, int* param)
{
	if (evt_WaitingScriptTask != 0 && *(void**) (evt_WaitingScriptTask + 0x44) == (void*) PlayAnimation) {
		if (*(int*) (*character + 0x128) != 0) {
			*(void**) (evt_CurrentScript + 0xc60) = (void*) PlayAnimation;
		}
		return 0;
	}
	if (*character == 0) {
		evt_LogScriptError(
			evt_CurrentScript,
			*(int*) (evt_CurrentScript + 0x118),
			"PlayCharacterAni(): invalid character or dummy"
		);
		return 1;
	}
	ch_QueuePlayAnimation(*character, *name, *param);
	if (*(int*) (evt_CurrentScript + 0xc84) == 1) {
		*(void**) (evt_CurrentScript + 0xc60) = (void*) PlayAnimation;
	}
	return 0;
}
