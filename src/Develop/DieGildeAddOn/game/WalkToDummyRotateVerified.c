#include "Develop/DieGildeAddOn/game/ch_script.h"

extern char* evt_WaitingScriptTask;
extern char* evt_CurrentScript;

#if defined(REBREW_GOLD)
#define ch_QueueWalkToDummyRotate ch_QueueObjectWalkAndFace
#endif
void ch_QueueWalkToDummyRotate(char* a, char* b);
void evt_LogScriptError(char* g, int h, const char* msg);

/* ADDRESS: GOLDDETL 0x0040ba70 */
/* ADDRESS: GOLD 0x0040bd40 */
/* ADDRESS: GOLDDE 0x0040bd40 */
int WalkToDummyRotateVerified(char** character, char** dummy, int* range)
{
	if (evt_WaitingScriptTask != 0 && *(void**) (evt_WaitingScriptTask + 0x44) == (void*) WalkToDummyRotateVerified) {
		if (*(int*) (*character + 0x128) != 0) {
			*(void**) (evt_CurrentScript + 0xc60) = (void*) WalkToDummyRotateVerified;
		}
		return 0;
	}
	if (*dummy == 0 || *character == 0) {
		evt_LogScriptError(
			evt_CurrentScript,
			*(int*) (evt_CurrentScript + 0x118),
			"WalkToDummyRotateVerified(): invalid character or dummy"
		);
		return 0;
	}
	if (DummyBlocked(dummy, range)) {
		evt_LogScriptError(
			evt_CurrentScript,
			*(int*) (evt_CurrentScript + 0x118),
			"WalkToDummyRotateVerified(): dummy blocked"
		);
		return 0;
	}
	ch_QueueWalkToDummyRotate(*character, *dummy);
	if (*(int*) (evt_CurrentScript + 0xc84) == 1) {
		*(void**) (evt_CurrentScript + 0xc60) = (void*) WalkToDummyRotateVerified;
	}
	return 1;
}
#if defined(REBREW_GOLD)
#undef ch_QueueWalkToDummyRotate
#endif
