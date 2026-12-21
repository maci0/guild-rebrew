#include "Develop/DieGildeAddOn/game/ch_script.h"

void ch_SetBodyAttachment(int, int, int);

/* ADDRESS: GOLDDETL 0x0040c360 */
/* ADDRESS: GOLDDE 0x0040c630 */
int GiveObject(int* character, int* model_name)
{
	if (*character == 0) {
		return 0;
	}
	ch_SetBodyAttachment(*character, 2, *model_name);
	return 1;
}
