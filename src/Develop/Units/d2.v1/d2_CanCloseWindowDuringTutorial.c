extern int* const d2_TutorialState;
/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */

/* ADDRESS: GOLDDETL 0x00564a90 */
/* ADDRESS: GOLDDE 0x00576460 */
int d2_CanCloseWindowDuringTutorial(void)
{
	int* p;

	if (*(int*) ((char*) &d2_TutorialActive) == 0) {
		return 1;
	}
	p = d2_TutorialState;
	if (*(int*) ((char*) p + 0x3c) == 2 || *p == 5) {
		return 0;
	}
	return 1;
}
