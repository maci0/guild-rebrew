#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d2.v1/d2_gui.h"
#include <stdio.h>

extern int io_RightButtonReleased;
extern int d2_DialogButtonAction;
extern int d2_DialogCloseRequested;
int __cdecl d2_LoadForm(int, int, char*);
void __cdecl d2_SetForm(int, int);
int __cdecl io_AppendText(char*, ...);
int __cdecl d3snd_PlaySoundEffect(int, int, int, int);
int __cdecl main_RunFrameLoop(void*, int);
int __cdecl sb_CheckVoicePlaying(int*);
void __cdecl sb_StopVoice(int*, int);

/* ADDRESS: GOLD 0x004b5360 */
void __cdecl d2_ShowMissionBriefing(int id, int flags)
{
	char text[0x100];
	char* rec;
	int window;
	int sound;

	rec = gm_LookupMissionSpec(id);
	window = d2_LoadForm(0, 0, "special\\mission");
	d2_CenterTopLevelWindows(window);
	d2_SetForm(window, 1);
	io_AppendText((char*) (*(int*) (rec + 8) + 1));
	io_AppendText((char*) ((int) "$N"));
	io_AppendText((char*) (0x7d));
	sprintf(text, "_AUFTRAEGE_VERGABE_HS_%.2d", *(int*) (rec + 0xc));
	sound = d3snd_PlaySoundEffect(-7, 0, (int) text, -1);
	while (main_RunFrameLoop(d2_ShowMissionBriefing, flags)) {
		if (io_RightButtonReleased)
			d2_DialogCloseRequested = 1;
		if (!d2_DialogButtonAction)
			d2_DialogCloseRequested = 1;
	}
	if (window != -1)
		d2_FreeWindowSlot(window);
	if (sb_CheckVoicePlaying((int*) sound))
		sb_StopVoice((int*) sound, 0x19);
}
