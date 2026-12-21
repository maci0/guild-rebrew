/* clang-format off */
#include "Develop/DieGildeAddOn/game/ch_script.h"
/* clang-format on */
extern char str_DeleteCharacterAnimations_Invalid[];

/* clang-format off */
#include "Develop/DieGildeAddOn/game/ch_queue.h"
/* clang-format on */
extern char* evt_CurrentScript;
void evt_LogScriptError(void*, int, char*);

/* ADDRESS: GOLDDETL 0x0040c950 */
/* ADDRESS: GOLDDE 0x0040cc20 */
int KillCharacterAnimations(char** target)
{
	char* p;
	char* q;
	char* e;

	p = *target;
	if (p == 0) {
		evt_LogScriptError(
			evt_CurrentScript,
			*(int*) (evt_CurrentScript + 0x118),
			str_DeleteCharacterAnimations_Invalid
		);
	}
	else {
		q = *(char**) (p + 0x128);
		if (q != 0) {
			q[0x190] = 1;
			while ((e = *(char**) (q + 0x28)) != 0) {
				ch_RemoveQueueEntry(e);
			}
		}
	}
	return 0;
}
