extern int* const d2_TutorialState;
extern char str_empty[];
#include "Develop/DieGildeAddOn/game/game_data.h"

void d2_ShowStatusBanner(char*);
void d2_SetForm(int, int);
int io_AppendText(char*, ...);
void d2_SetFormVisibility(int, int);
int sb_CheckVoicePlaying(int);
void sb_StopVoice(int, int);
int d3snd_PlaySoundEffect(int, int, int, int);

/* ADDRESS: GOLD 0x00577e50 */
/* ADDRESS: GOLDDETL 0x005661c0 */
/* ADDRESS: GOLDDE 0x00577b90 */
void d2_ShowTutorialStepMessage(void)
{
	if (d2_TutorialState[6] != 0 && *(int*) (d2_TutorialState[6] + 0x1c) != 0) {
		d2_ShowStatusBanner(str_empty);
		d2_SetForm(d2_TutorialState[13], 0);
		io_AppendText(str_dollar_C);
		io_AppendText(*(char**) (d2_TutorialState[6] + 0x1c));
		d2_SetFormVisibility(d2_TutorialState[13], 1);
		if (*(int*) (d2_TutorialState[6] + 0x20) != 0) {
			if (d2_TutorialState[5] != 0) {
				if (sb_CheckVoicePlaying(d2_TutorialState[5]) != 0) {
					sb_StopVoice(d2_TutorialState[5], 0);
				}
				d2_TutorialState[5] = 0;
			}
			d2_TutorialState[5] = d3snd_PlaySoundEffect(-7, 0, *(int*) (d2_TutorialState[6] + 0x20), -1);
		}
	}
}
