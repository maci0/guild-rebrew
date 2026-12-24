/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */
extern int* const d2_TutorialState;

int d2_IsTutorialCuePhase(void)
{
	if (d2_TutorialActive == 0) {
		return 0;
	}
	return *(int*) (((char*) d2_TutorialState) + 0x3c) == 2;
}
