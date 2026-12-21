extern int he_AssassinActionActiveMessage;

/* clang-format off */
#include "Develop/DieGildeAddOn/game/he_action.h"
/* clang-format on */
void d2_ShowModalMessageBox(int, int);

/* ADDRESS: GOLDDETL 0x0056f5b0 */
/* ADDRESS: GOLDDE 0x00580fe0 */
int he_HasNoActiveAssassinAction(void* entry)
{
	void* match;

	match = he_HasActiveAction0x99(*(int*) ((char*) entry + 1));
	if (match != 0) {
		d2_ShowModalMessageBox(he_AssassinActionActiveMessage, 0);
	}
	return match == 0;
}
