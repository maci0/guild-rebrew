#include "Develop/DieGildeAddOn/game/game_data.h"
extern char str_misc_statistics_taxes[];
extern char str_Runde_i_T_N[];
#include "Develop/client_types.h"
extern pos14_7f4c00 gm_GameTime;
extern char gm_RoundTaxStatHistory[];
#include "Develop/Units/d2.v1/client_dialog_state.h"

int __cdecl d2_LoadForm(int a, int b, char* s);
void __cdecl d2_CenterDialogWindows(int h);
void __cdecl d2_SetOverlayAnimation(int a, int b);
void __cdecl d2_SetForm(int h, int b);
int __cdecl io_AppendText(char*, ...);
int __cdecl main_RunFrameLoop(void* fn, int y);
void __cdecl d2_DestroyForm(int h);

/* ADDRESS: GOLDDE 0x004e8000 */
void __cdecl d2_ShowTaxStatistics(void)
{
	int h;
	int i;

	h = d2_LoadForm(0, 0, str_misc_statistics_taxes);
	d2_CenterDialogWindows(h);
	d2_SetOverlayAnimation(0, 0);
	d2_SetForm(h, 0);
	for (i = 0; i < 0x11; i++) {
		io_AppendText(str_Runde_i_T_N, (*(int*)&gm_GameTime) + i - 0x10, ((int*)gm_RoundTaxStatHistory)[i]);
	}
	do {
		if (io_RightButtonReleased) {
			d2_DialogCloseRequested = 1;
		}
	} while (main_RunFrameLoop((void*) d2_ShowTaxStatistics, 0x677c7));
	d2_DestroyForm(h);
}
