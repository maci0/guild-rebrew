#include "Develop/DieGildeAddOn/game/ch_action.h"
#include "Develop/DieGildeAddOn/game/ch_script.h"

extern char* evt_WaitingScriptTask;
extern char* evt_CurrentScript;

void evt_LogScriptError(char* g, int h, const char* msg);

/* ADDRESS: GOLDDETL 0x0040bb30 */
/* ADDRESS: GOLD 0x0040be00 */
/* ADDRESS: GOLDDE 0x0040be00 */
int WalkToDummyVerified(char** character, char** dummy, int* range)
{
	if (evt_WaitingScriptTask != 0 && *(void**) (evt_WaitingScriptTask + 0x44) == (void*) WalkToDummyVerified) {
		if (*(int*) (*character + 0x128) != 0) {
			*(void**) (evt_CurrentScript + 0xc60) = (void*) WalkToDummyVerified;
		}
		return 0;
	}
	if (*dummy == 0 || *character == 0) {
		evt_LogScriptError(
			evt_CurrentScript,
			*(int*) (evt_CurrentScript + 0x118),
			"WalkToDummyVerified(): invalid character or dummy"
		);
		return 0;
	}
	if (DummyBlocked(dummy, range)) {
		evt_LogScriptError(
			evt_CurrentScript,
			*(int*) (evt_CurrentScript + 0x118),
			"WalkToDummyVerified(): dummy blocked"
		);
		return 0;
	}
	ch_QueueWalkToDummy(*character, *dummy);
	if (*(int*) (evt_CurrentScript + 0xc84) == 1) {
		*(void**) (evt_CurrentScript + 0xc60) = (void*) WalkToDummyVerified;
	}
	return 1;
}
