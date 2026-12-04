


#include "Develop/DieGildeAddOn/game/game_data.h"
extern char g_681130[];
extern int d2_DialogButtonAction;
#include "Develop/Units/d2.v1/client_dialog_state.h"
#include "Develop/DieGildeAddOn/game/spiel.h"

unsigned short* gm_LookupEntityRecordById(int h);
int d2_LoadForm(int a, int b, int* c);
void d2_CenterDialogWindows(int h);
void d2_SetForm(int h, int on);
int io_AppendText(char*, ...);
int main_RunFrameLoop(void (* cb)(int), int flags);
void d2_DestroyForm(int h);

/* ADDRESS: GOLDDE 0x004a44a0 */
void d2_ShowMissionDialog(int arg)
{
	int mode;
	unsigned short* p;
	int h;

	mode = 0;
	p = gm_LookupEntityRecordById(g_6a3760);
	h = d2_LoadForm(mode, mode, &(*(int*)g_681130));
	d2_CenterDialogWindows(h);
	d2_SetForm(h, 1);
	io_AppendText((char*) (0x1b97), *p, *p);
	d2_DialogButtonAction = -1;
	do {
		if (g_6a3760 == -1) {
			mode = (g_774954 != 0) + 1;
			d2_DialogCloseRequested = 1;
		}
	} while (main_RunFrameLoop(d2_ShowMissionDialog, arg | 0x80) != 0);
	d2_DestroyForm(h);
	if (mode == 2) {
		main_ExitToGameLoop(arg);
	}
}
