/* clang-format off */
#include "Develop/Units/d2.v1/d2_gui.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d2.v1/client_dialog_state.h"
/* clang-format on */
extern char str_locations_Wirtshaus_WS_regeln[];

int d2_LoadForm(int, int, char*);
void d2_CenterDialogWindows(int);
void d2_SetForm(int, int);
void d2_InitWindowBounds(int);
void d2_SetOverlayAnimation(int, int);
int io_AppendText(char*, ...);
int main_RunFrameLoop(void*, int);
void d2_DestroyForm(int);

/* ADDRESS: GOLDDETL 0x005857e0 */
/* ADDRESS: GOLDDE 0x005976a0 */
void d2_ShowWirtshausRules(void)
{
	int h;
	int a;

	h = d2_LoadForm(0, 0, str_locations_Wirtshaus_WS_regeln);
	d2_CenterDialogWindows(h);
	d2_SetForm(h, 0);
	d2_InitWindowBounds(d2_CurrentWindowId);
	d2_SetOverlayAnimation(0, 0);
	d2_SetForm(h, 2);
	a = d2_CurrentWindowId;
	d2_SetForm(h, 3);
	d2_AddWindowScrollButtons(-1, -1, d2_CurrentWindowId, a, 0x767);
	d2_SetForm(h, 1);
	io_AppendText((char*) (0x1889));
	d2_SetForm(h, 2);
	io_AppendText((char*) (0x188a));
	while (main_RunFrameLoop(d2_ShowWirtshausRules, 0x677c7) != 0) {
		if (io_RightButtonReleased != 0) {
			d2_DialogCloseRequested = 1;
		}
	}
	d2_DestroyForm(h);
}
