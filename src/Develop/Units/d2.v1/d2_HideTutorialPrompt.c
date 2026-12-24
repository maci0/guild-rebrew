extern int* const d2_TutorialState;
#include "Develop/DieGildeAddOn/game/game_data.h"

void d2_SetForm(int, int);
int io_AppendText(char*, ...);
void d2_SetFormVisibility(int, int);
int sb_CheckVoicePlaying(int);
void sb_StopVoice(int, int);

/* ADDRESS: GOLDDETL 0x00566290 */
/* ADDRESS: GOLDDE 0x00577c60 */
void d2_HideTutorialPrompt(void)
{
	d2_SetForm(d2_TutorialState[13], 0);
	io_AppendText(str_dollar_C);
	d2_SetFormVisibility(d2_TutorialState[13], 0);
	if (d2_TutorialState[5] != 0) {
		if (sb_CheckVoicePlaying(d2_TutorialState[5]) != 0) {
			sb_StopVoice(d2_TutorialState[5], 0);
		}
		d2_TutorialState[5] = 0;
	}
}
