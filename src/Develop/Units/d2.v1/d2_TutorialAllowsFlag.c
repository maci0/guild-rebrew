/* clang-format off */
#include "Develop/Units/d2.v1/d2_gui.h"
/* clang-format on */
extern int* const d2_TutorialState;
/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */

/* ADDRESS: GOLD 0x00576680 */
/* ADDRESS: GOLDTL 0x0057ec20 */
/* ADDRESS: GOLDDETL 0x005649f0 */
/* ADDRESS: GOLDDE 0x005763c0 */
int d2_TutorialAllowsFlag(int a1)
{
	int* p;

	if (*(int*) ((char*) &d2_TutorialActive) == 0) {
		return 1;
	}
	p = d2_TutorialState;
	if (*(int*) ((char*) p + 0x3c) == 2 || *p == 5) {
		return 0;
	}
	p = (int*) p[6];
	if (p == 0) {
		return 1;
	}
	if (*(int*) ((char*) &tb_TimerPaused) != 0) {
		return 0;
	}
	return (*(int*) ((char*) p + 0x68) & a1) != 0;
}
