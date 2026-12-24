/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d2.v1/d2_gui.h"
/* clang-format on */
extern int* const d2_TutorialState;

/* ADDRESS: GOLDDETL 0x00564a40 */
/* ADDRESS: GOLDDE 0x00576410 */
int d2_IsTutorialActionAllowed(int mask)
{
	char* p;

	if (d2_TutorialActive == 0) {
		return 1;
	}
	p = ((char*) d2_TutorialState);
	if (*(int*) (p + 0x3c) == 2 || *(int*) p == 5) {
		return 0;
	}
	p = *(char**) (p + 0x18);
	if (p == 0) {
		return 1;
	}
	if (tb_TimerPaused != 0) {
		return 0;
	}
	return (*(int*) (p + 0x6c) & mask) != 0;
}
