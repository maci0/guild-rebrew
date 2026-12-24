extern int* const d2_TutorialState;
#include "Develop/DieGildeAddOn/game/game_data.h"

/* ADDRESS: GOLDDETL 0x00566700 */
/* ADDRESS: GOLDDE 0x005780e0 */
int d2_CheckTutorialCueClicked(void)
{
	int cue_clicked;

	if (*(int*) ((char*) &d2_TutorialActive) == 0) {
		return -4;
	}
	if (*(int*) ((char*) &d2_DialogButtonAction) != -1 && d2_CurrentElementId == d2_TutorialState[19]) {
		cue_clicked = 1;
	}
	else {
		cue_clicked = 0;
	}
	return cue_clicked;
}
