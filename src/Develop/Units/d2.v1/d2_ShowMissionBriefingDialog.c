#ifdef REBREW_GOLD
extern int io_RightButtonReleased;
extern int d2_DialogButtonAction;
extern int d2_DialogCloseRequested;

char* gm_LookupMissionSpec(int key);
int d2_LoadForm(int, int, char*);
void d2_CenterDialogWindows(int);
int d2_SetForm(int, int);
void io_AppendText(int);
int sprintf(char*, char*, ...);
int d3snd_PlaySoundEffect(int, int, char*, int);
int main_RunFrameLoop(int (*)(int, int), int);
void d2_DestroyForm(int);
int sb_CheckVoicePlaying(int);
void sb_StopVoice(int, int);

/* ADDRESS: GOLD 0x004b3d50 */
/* ADDRESS: GOLDDE 0x004b3d50 */
int d2_ShowMissionBriefingDialog(int key, int context)
{
	int result;
	char* spec;
	int form;
	int sound;
	int loop;
	char buffer[256];

	result = 0;
	spec = gm_LookupMissionSpec(key);
	form = d2_LoadForm(0, 0, "special\\mission");
	d2_CenterDialogWindows(form);
	d2_SetForm(form, 1);
	io_AppendText(*(int*) (spec + 8) + 1);
	io_AppendText((int) "$N");
	io_AppendText(0x7d);
	io_AppendText((int) "$N");
	io_AppendText(0x7e);
	sprintf(buffer, "_AUFTRAEGE_VERGABE_HS_%.2d", *(int*) (spec + 0xc));
	sound = d3snd_PlaySoundEffect(-7, 0, buffer, -1);
	loop = main_RunFrameLoop(d2_ShowMissionBriefingDialog, context);
	while (loop != 0) {
		if (io_RightButtonReleased != 0 || d2_DialogButtonAction == 1) {
			d2_DialogCloseRequested = 1;
		}
		if (d2_DialogButtonAction == 0) {
			result = 1;
			d2_DialogCloseRequested = 1;
		}
		loop = main_RunFrameLoop(d2_ShowMissionBriefingDialog, context);
	}
	if (form != -1) {
		d2_DestroyForm(form);
	}
	if (sb_CheckVoicePlaying(sound) != 0) {
		sb_StopVoice(sound, 0x19);
	}
	return result;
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
	h = d2_LoadForm(0, 0, "special\\mission");
	d2_CenterDialogWindows(h);
	d2_SetForm(h, 1);
	io_AppendText((char*) (*(int*) (r + 8) + 1));
	io_AppendText("$N");
	io_AppendText((char*) (0x7d));
	io_AppendText("$N");
	io_AppendText((char*) (0x7e));
	sprintf(buf, "_AUFTRAEGE_VERGABE_HS_%.2d", *(int*) (r + 0xc));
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
#endif
