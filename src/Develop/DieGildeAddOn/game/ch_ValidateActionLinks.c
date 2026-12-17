#include "Develop/DieGildeAddOn/game/ch_queue.h"

/* ADDRESS: GOLDTL 0x00405180 */
/* ADDRESS: GOLDDETL 0x00404590 */
void ch_ValidateActionLinks(void* owner, void* action)
{
	void* action_cursor;
	void* neighbor_action;

	if (action != *(void**) ((char*) owner + 0x128)) {
		if (*(int*) ((char*) action + 0x24) == 0) {
			__asm { int 3 }
		}
		neighbor_action = *(void**) ((char*) action + 0x28);
		if (neighbor_action != 0 && *(void**) ((char*) neighbor_action + 0x24) != action) {
			__asm { int 3 }
		}
	}
	action_cursor = *(void**) ((char*) owner + 0x128);
	while (action_cursor != 0) {
		neighbor_action = *(void**) ((char*) action_cursor + 0x28);
		if (neighbor_action != 0 && *(void**) ((char*) neighbor_action + 0x14) != owner) {
			__asm { int 3 }
		}
		action_cursor = *(void**) ((char*) action_cursor + 0x28);
	}
}
