extern char str_special_mission[];
extern char str_N[];
extern char str_AUFTRAEGE_VERGABE_HS_2d[];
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

/* ADDRESS: GOLDTL 0x004b3ec0 */
/* ADDRESS: GOLDDETL 0x004a21b0 */
int d2_ShowMissionBriefingDialog(int a1, int flags)
{
	char buf[0x100];
	char* r;
	int h;
	int w;
	int result;

	result = 0;
	r = gm_LookupMissionSpec(a1);
	h = d2_LoadForm(0, 0, str_special_mission);
	d2_CenterDialogWindows(h);
	d2_SetForm(h, 1);
	io_AppendText((char*) (*(int*) (r + 8) + 1));
	io_AppendText((char*) ((int) str_N));
	io_AppendText((char*) (0x7d));
	io_AppendText((char*) ((int) str_N));
	io_AppendText((char*) (0x7e));
	sprintf(buf, str_AUFTRAEGE_VERGABE_HS_2d, *(int*) (r + 0xc));
	w = d3snd_PlaySoundEffect(-7, 0, buf, -1);
	while (main_RunFrameLoop(d2_ShowMissionBriefingDialog, flags) != 0) {
		if (io_RightButtonReleased != 0 || d2_DialogButtonAction == 1) {
			d2_DialogCloseRequested = 1;
		}
		if (d2_DialogButtonAction == 2) {
			result = 1;
			d2_DialogCloseRequested = 1;
		}
	}
	if (h != -1) {
		d2_DestroyForm(h);
	}
	if (sb_CheckVoicePlaying(w) != 0) {
		sb_StopVoice(w, 0x19);
	}
	return result;
}
