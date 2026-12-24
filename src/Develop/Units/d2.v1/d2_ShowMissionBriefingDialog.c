/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d2.v1/client_dialog_state.h"
/* clang-format on */

int d2_LoadForm(int, int, char*);
void d2_CenterDialogWindows(int);
void d2_SetForm(int, int);
int io_AppendText(char*, ...);
int sprintf(char*, char*, ...);
int d3snd_PlaySoundEffect(int, int, char*, int);
int main_RunFrameLoop(void*, int);
void d2_DestroyForm(int);
int sb_CheckVoicePlaying(int);
void sb_StopVoice(int, int);

/* Value of d2_DialogButtonAction for the confirming button. */
#ifdef REBREW_GOLD
#define DIALOG_ACTION_CONFIRM 0
#else
#define DIALOG_ACTION_CONFIRM 2
#endif

/* ADDRESS: GOLD 0x004b3d50 */
/* ADDRESS: GOLDTL 0x004b3ec0 */
/* ADDRESS: GOLDDETL 0x004a21b0 */
/* ADDRESS: GOLDDE 0x004b3d50 */
int d2_ShowMissionBriefingDialog(int mission, int flags)
{
	char text[0x100];
	char* spec;
	int form;
	int voice;
	int result;

	result = 0;
	spec = gm_LookupMissionSpec(mission);
	form = d2_LoadForm(0, 0, "special\\mission");
	d2_CenterDialogWindows(form);
	d2_SetForm(form, 1);
	io_AppendText((char*) (*(int*) (spec + 8) + 1));
	io_AppendText("$N");
	io_AppendText((char*) (0x7d));
	io_AppendText("$N");
	io_AppendText((char*) (0x7e));
	sprintf(text, "_AUFTRAEGE_VERGABE_HS_%.2d", *(int*) (spec + 0xc));
	voice = d3snd_PlaySoundEffect(-7, 0, text, -1);
	while (main_RunFrameLoop(d2_ShowMissionBriefingDialog, flags) != 0) {
		if (io_RightButtonReleased != 0 || d2_DialogButtonAction == 1) {
			d2_DialogCloseRequested = 1;
		}
		if (d2_DialogButtonAction == DIALOG_ACTION_CONFIRM) {
			result = 1;
			d2_DialogCloseRequested = 1;
		}
	}
	if (form != -1) {
		d2_DestroyForm(form);
	}
	if (sb_CheckVoicePlaying(voice) != 0) {
		sb_StopVoice(voice, 0x19);
	}
	return result;
}
