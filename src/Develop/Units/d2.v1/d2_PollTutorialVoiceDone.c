#include "Develop/Units/d2.v1/d2_gui.h"
extern int* const d2_TutorialState;
extern unsigned char** tp_d2_ActiveHudSlot;
extern char io_LastKeyScancode;
#include "Develop/DieGildeAddOn/game/game_data.h"

int sb_CheckVoicePlaying(int);
void sb_StopVoice(int, int);

/* ADDRESS: GOLDDETL 0x00566030 */
/* ADDRESS: GOLDDE 0x00577a00 */
int d2_PollTutorialVoiceDone(void)
{
	int o;
	unsigned char* p;

	o = d2_TutorialState[7];
	if (o == 0) {
		return -4;
	}
	if (*(int*) (o + 0x74) == 0) {
		return -4;
	}
	p = *tp_d2_ActiveHudSlot;
	if (p != 0 && *p == 0x87) {
		if (d2_DialogButtonAction != -1) {
			if (d2_CurrentElementId == d2_TutorialState[8]) {
				if (d2_TutorialState[5] != 0) {
					if (sb_CheckVoicePlaying(d2_TutorialState[5]) != 0) {
						sb_StopVoice(d2_TutorialState[5], 0);
					}
					d2_TutorialState[5] = 0;
				}
				return 1;
			}
		}
		else if (io_LastKeyScancode == 0x1c) {
			if (d2_TutorialState[5] != 0) {
				if (sb_CheckVoicePlaying(d2_TutorialState[5]) != 0) {
					sb_StopVoice(d2_TutorialState[5], 0);
				}
				d2_TutorialState[5] = 0;
			}
			return 1;
		}
	}
	return 0;
}
