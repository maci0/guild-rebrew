#include "Develop/DieGildeAddOn/game/ch_script.h"

#include <string.h>

void ch_SetBodyAttachment(char* e, int slot, int v);

/* `slot` is left unset for an unknown name; the reference reads it from the
 * homed parameter slot. */
/* ADDRESS: GOLDDETL 0x0040ce00 */
/* ADDRESS: GOLDDE 0x0040d0d0 */
int AttachObject(char** character, const char* name, int* model_name)
{
	int slot;

	if (*character == 0) {
		return 0;
	}
	if (strcmp(name, "d3_LeftHand") == 0) {
		slot = 1;
	}
	else if (strcmp(name, "d3_RightHand") == 0) {
		slot = 2;
	}
	else if (strcmp(name, "d3_Head") == 0) {
		slot = 3;
	}
	ch_SetBodyAttachment(*character, slot, *model_name);
	return 1;
}
