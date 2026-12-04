#include "Develop/Units/d2.v1/d2_gui.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d2.v1/client_dialog_state.h"
extern char str_special_amtinfo[];
extern char str_Z_s_A_Z[];

int __cdecl d2_LoadForm(int, int, char*);
void __cdecl d2_CenterDialogWindows(int);
void __cdecl d2_SetForm(int, int);
int __cdecl io_AppendText(char*, ...);
int __cdecl main_RunFrameLoop(void*, int);
void __cdecl d2_DestroyForm(int);

/* ADDRESS: GOLDDE 0x005af820 */
void __cdecl d2_ShowAmtInfo(int k)
{
	int h;

	h = d2_LoadForm(0, 0, str_special_amtinfo);
	d2_CenterDialogWindows(h);
	d2_SetForm(h, 2);
	io_AppendText(str_Z_s_A_Z, k + 0x253);
	d2_SetForm(h, 1);
	io_AppendText((char*) (k * 2 + 0x134b));
	io_AppendText((char*) (k * 2 + 0x134c));
	d2_DialogButtonAction = -1;
	do {
		if (io_RightButtonReleased != 0) {
			d2_DialogCloseRequested = 1;
		}
	} while (main_RunFrameLoop(d2_ShowAmtInfo, 0x657c7) != 0);
	d2_DestroyForm(h);
}

#if defined(REBREW_GOLD)
void __cdecl d2_RunAmtChamberMenu(void*, int, int);
void __cdecl d3_EndCameraAndUiMode(void);

/* ADDRESS: GOLD 0x005c1c70 */
void __cdecl d2_RunModalDialogAndRestoreCamera(void)
{
	d2_RunAmtChamberMenu((void*) 0x005c1650, *(int*) 0x0143a3f0, 1);
	d3_EndCameraAndUiMode();
}
#endif
