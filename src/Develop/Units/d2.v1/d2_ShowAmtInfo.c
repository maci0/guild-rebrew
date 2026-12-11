#include "Develop/Units/d2.v1/d2_gui.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d2.v1/client_dialog_state.h"
extern char str_special_amtinfo[];
extern char str_Z_s_A_Z[];

int d2_LoadForm(int, int, char*);
void d2_CenterDialogWindows(int);
void d2_SetForm(int, int);
int io_AppendText(char*, ...);
int main_RunFrameLoop(void*, int);
void d2_DestroyForm(int);

/* ADDRESS: GOLDDE 0x005af820 */
void d2_ShowAmtInfo(int k)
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
#include "Develop/Units/vfs/txt_text_entries.h"
void d2_RunAmtChamberMenu(void*, int, int);
void d3_EndCameraAndUiMode(void);
void fcn_005c1650(void); /* GOLD 0x005c1650: Amt chamber callback, no recovered definition */

/* ADDRESS: GOLD 0x005c1c70 */
void d2_RunModalDialogAndRestoreCamera(void)
{
	d2_RunAmtChamberMenu((void*) fcn_005c1650, (int) txt_TextEntries[140], 1);
	d3_EndCameraAndUiMode();
}
#endif
