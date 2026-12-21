#include "Develop/DieGildeAddOn/game/he_action_record.h"
#include "Develop/Units/d2.v1/d2_gui.h"
extern char gm_InWorldHud;
#include "Develop/DieGildeAddOn/game/game_data.h"

void d2_CleanupTutorialAction(void);
void he_FreeAction(char*);
void main_ExitToFrameHandler(void*);
void main_RunGameLoop(int skipBuildingInit);
int d2_StepTutorialStateMachine(void);

/* ADDRESS: GOLDDETL 0x005411f0 */
/* ADDRESS: GOLDDE 0x00552bc0 */
void he_UpdateTutorialEvent(char* o)
{
	if (gm_InWorldHud != 0) {
		switch (((HE_ACTION_RECORD*) o)->action_state) {
		case 2:
			d2_CleanupTutorialAction();
			d2_ResetTutorialStep();
			he_FreeAction(o);
			main_ExitGameLoopFlag = 1;
			main_ExitToFrameHandler((void*) main_RunGameLoop);
			break;
		case 1:
			if (d2_StepTutorialStateMachine() != 0) {
				((HE_ACTION_RECORD*) o)->action_state = 2;
			}
			break;
		case 0:
			((HE_ACTION_RECORD*) o)->action_state = (d2_OpenTutorialMainDialog() != 0) + 1;
			break;
		}
	}
}
