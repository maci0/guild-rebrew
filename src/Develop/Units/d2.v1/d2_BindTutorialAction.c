extern int* const d2_TutorialState;
/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */

/* ADDRESS: GOLDDETL 0x00566740 */
/* ADDRESS: GOLDDE 0x00578120 */
int d2_BindTutorialAction(int action)
{
	int* p;

	if (*(int*) ((char*) &d2_TutorialActive) == 0) {
		return -4;
	}
	p = d2_TutorialState;
	*(int*) ((char*) p + 0x1c) = action;
	*(int*) ((char*) d2_TutorialState + 0x20) = -1;
	return 0;
}
