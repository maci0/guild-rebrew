#include "Develop/Units/d2.v1/d2_gui.h"
extern int io_OptGameSpeed;
extern int main_LoopFlags;
extern char main_AdvanceDialogActive;
extern float ch_GameWalkSpeedScale;
extern char io_LastKeyScancode;
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d2.v1/client_dialog_state.h"
extern float flt_0_00625;
extern char str_misc_advancegame[];

void __cdecl d2_DispatchTutorialInput(int, int, int, int);
int __cdecl d2_LoadForm(int, int, char*);
void __cdecl d2_CenterDialogWindows(int);
int __cdecl io_AppendText(char*, ...);
int __cdecl main_RunFrameLoop(void (__cdecl*)(void), int);
void __cdecl d2_DestroyForm(int);
/* ADDRESS: GOLD 0x530820 */

/* ADDRESS: GOLDDE 0x0051ebc0 */
/* ADDRESS: GOLD 0x00530820 */
void __cdecl main_RunAdvanceGameDialog(void)
{
	int saved;
	int flags;
	int h;

	saved = io_OptGameSpeed;
	flags = main_LoopFlags;
	if (d2_TutorialAllowsFlag(8) != 0) {
		d2_DispatchTutorialInput(0xb, 0, 0, 0);
		flags = (flags & 0xffffc3e7) | 0xc0;
		main_AdvanceDialogActive = 1;
		io_OptGameSpeed = 0x2ee;
		ch_GameWalkSpeedScale = 4.9375f;
		h = d2_LoadForm(0, 0, str_misc_advancegame);
		d2_CenterDialogWindows(h);
		io_AppendText((char*) (0x82));
		while (main_RunFrameLoop(main_RunAdvanceGameDialog, flags) != 0) {
			if (io_LastKeyScancode != 0 || io_LeftButtonClicked != 0 || io_RightButtonReleased != 0) {
				d2_DialogCloseRequested = 1;
			}
		}
		io_OptGameSpeed = saved;
		main_AdvanceDialogActive = 0;
		ch_GameWalkSpeedScale = (saved * flt_0_00625 + 0.25);
		d2_DestroyForm(h);
		d2_DispatchTutorialInput(0xb, 0, 1, 0);
	}
}
