/* clang-format off */
#include "Develop/DieGildeAddOn/game/ch_script.h"
/* clang-format on */
extern char* evt_CurrentScript;
extern char evt_StopCharacterErrStr[];

void evt_LogScriptError(int*, int, char*);
/* clang-format off */
#include "Develop/DieGildeAddOn/game/ch_queue.h"
/* clang-format on */

/* ADDRESS: GOLDDETL 0x0040c910 */
/* ADDRESS: GOLDDE 0x0040cbe0 */
int StopCharacter(void* actorRef)
{
	void* actor;

	actor = *(void**) actorRef;
	if (actor == 0) {
		evt_LogScriptError(
			((int*) evt_CurrentScript),
			*(int*) ((char*) ((int*) evt_CurrentScript) + 0x118),
			evt_StopCharacterErrStr
		);
	}
	else {
		ch_CancelActionQueue(actor);
	}
	return 0;
}
