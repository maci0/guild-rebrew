extern int* const d2_TutorialState;
extern int d2_TutorialSampleBanks[];
extern char* d2_TutorialNodeList;
/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */
extern int d2_TutorialPaused;

void sb_ReleaseSampleBank(int);
void d2_FreeTutorialNodes(int);
void d2_DestroyForm(int);

/* ADDRESS: GOLDDETL 0x00566990 */
/* ADDRESS: GOLDDE 0x00578370 */
void d2_ShutdownTutorial(void)
{
	int i;

	for (i = 0; i < 6; i++) {
		if (d2_TutorialSampleBanks[i] != 0) {
			sb_ReleaseSampleBank(d2_TutorialSampleBanks[i]);
		}
	}
	d2_FreeTutorialNodes((*(int*) &d2_TutorialNodeList));
	(*(int*) &d2_TutorialNodeList) = 0;
	d2_TutorialState[0] = 0;
	d2_TutorialState[2] = 0;
	d2_TutorialState[3] = 0;
	d2_TutorialState[4] = 0;
	d2_TutorialState[5] = 0;
	d2_TutorialState[6] = 0;
	d2_TutorialState[7] = 0;
	d2_TutorialState[8] = -1;
	d2_DestroyForm(d2_TutorialState[9]);
	d2_TutorialState[9] = -1;
	d2_DestroyForm(d2_TutorialState[13]);
	d2_TutorialState[13] = -1;
	d2_TutorialState[5] = 0;
	d2_TutorialActive = 0;
	d2_TutorialPaused = 0;
}
