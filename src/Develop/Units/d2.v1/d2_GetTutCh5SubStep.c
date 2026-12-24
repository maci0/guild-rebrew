/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */

extern int* const d2_TutorialState;

/* ADDRESS: GOLDDETL 0x00565900 */
/* ADDRESS: GOLDDE 0x005772d0 */
int d2_GetTutCh5SubStep(void)
{
	unsigned short* p;
	unsigned short k;
	int v;

	p = ((unsigned short*) sv_SelectedBuilding);
	if (p != 0) {
		k = *p;
		v = k;
		if (v >= 0x92 && (v <= 0x97 || v == 0x2db) && *(int*) ((int) d2_TutorialState + 0x38) == 0) {
			return k != 0x92;
		}
	}
	return -1;
}
