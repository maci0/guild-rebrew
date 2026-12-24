#ifdef REBREW_GOLD
/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d2.v1/d2_gui.h"
#include <stdio.h>
/* clang-format on */

int d2_LoadForm(int, int, char*);
void d2_SetForm(int, int);
int io_AppendText(char*, ...);
int d3snd_PlaySoundEffect(int, int, int, int);
int main_RunFrameLoop(void*, int);
int sb_CheckVoicePlaying(int*);
void sb_StopVoice(int*, int);

/* ADDRESS: GOLD 0x004b5360 */
/* ADDRESS: GOLDDE 0x004b5360 */
void d2_ShowMissionSpecDialog(int id, int flags)
{
	char text[0x100];
	char* rec;
	int window;
	int sound;

	rec = gm_LookupMissionSpec(id);
	window = d2_LoadForm(0, 0, "special\\mission");
	d2_CenterDialogWindows(window);
	d2_SetForm(window, 1);
	io_AppendText((char*) (*(int*) (rec + 8) + 1));
	io_AppendText((char*) ((int) "$N"));
	io_AppendText((char*) (0x7d));
	sprintf(text, "_AUFTRAEGE_VERGABE_HS_%.2d", *(int*) (rec + 0xc));
	sound = d3snd_PlaySoundEffect(-7, 0, (int) text, -1);
	while (main_RunFrameLoop(d2_ShowMissionSpecDialog, flags)) {
		if (io_RightButtonReleased) {
			d2_DialogCloseRequested = 1;
		}
		if (!d2_DialogButtonAction) {
			d2_DialogCloseRequested = 1;
		}
	}
	if (window != -1) {
		d2_DestroyForm(window);
	}
	if (sb_CheckVoicePlaying((int*) sound)) {
		sb_StopVoice((int*) sound, 0x19);
	}
}
#else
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

/* ADDRESS: GOLDDETL 0x004a37c0 */
void d2_ShowMissionSpecDialog(int a1, int flags)
{
	char buf[0x100];
	char* r;
	int h;
	int x;

	r = gm_LookupMissionSpec(a1);
	h = d2_LoadForm(0, 0, "special\\mission");
	d2_CenterDialogWindows(h);
	d2_SetForm(h, 1);
	io_AppendText((char*) (*(int*) (r + 8) + 1));
	io_AppendText("$N");
	io_AppendText((char*) (0x7d));
	sprintf(buf, "_AUFTRAEGE_VERGABE_HS_%.2d", *(int*) (r + 0xc));
	x = d3snd_PlaySoundEffect(-7, 0, buf, -1);
	while (main_RunFrameLoop(d2_ShowMissionSpecDialog, flags) != 0) {
		if (io_RightButtonReleased != 0) {
			d2_DialogCloseRequested = 1;
		}
		if (d2_DialogButtonAction == 2) {
			d2_DialogCloseRequested = 1;
		}
	}
	if (h != -1) {
		d2_DestroyForm(h);
	}
	if (sb_CheckVoicePlaying(x) != 0) {
		sb_StopVoice(x, 0x19);
	}
}
#endif
