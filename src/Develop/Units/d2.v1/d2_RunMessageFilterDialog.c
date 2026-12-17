#ifndef REBREW_GOLD
extern char* d2_Controls;
#endif
extern int g_14ac660[];
/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d2.v1/client_dialog_state.h"
/* clang-format on */

int d2_LoadForm(int, int, char*);
void d2_CenterDialogWindows(int);
void d2_SetForm(int, int);
int d2_AddElementToWindow(int, int, int, int);
void d2_SetElementFont(int, int);
void d2_SetControlText(int, int);
int d2_IsPrivilegeMessageEnabled(int);
/* clang-format off */
#include "Develop/Units/d2.v1/d2_gui.h"
/* clang-format on */
int main_RunFrameLoop(void*, int);
int d2_GetControlValue(int);
void d2_DestroyForm(int);

/* ADDRESS: GOLDDETL 0x005c5f90 */
void d2_RunMessageFilterDialog(void)
{
	int h;
	int btn[16];
	int i;
	int b;

	h = d2_LoadForm(0, 0, "menu\\messagefilter");
	d2_CenterDialogWindows(h);
	d2_SetForm(h, 2);
	for (i = 0; i < 9; i++) {
		b = d2_AddElementToWindow(8, i * 0x1c + 0xa, 0x605 + i, d2_CurrentWindowId);
		btn[i] = b;
		*(int*) (((char*) &((D2_CONTROL_TL*) d2_Controls)[b].value_058)) = 1;
		*(int*) (((char*) &((D2_CONTROL_TL*) d2_Controls)[b].value_05c)) = 1;
		d2_SetElementFont(b, 0x55);
		d2_SetControlText(b, g_14ac660[i]);
		*(int*) (((char*) &((D2_CONTROL_TL*) d2_Controls)[b].value_1d4)) = 0x78;
		*(int*) (((char*) &((D2_CONTROL_TL*) d2_Controls)[b].value_1dc)) = 0x1e;
		*(int*) (((char*) &((D2_CONTROL_TL*) d2_Controls)[b].value_1e0)) = 3;
		d2_SetElementValue(b, d2_IsPrivilegeMessageEnabled(0x605 + i) == 0);
	}
	while (main_RunFrameLoop(d2_RunMessageFilterDialog, 0x677c7) != 0) {
		if (io_RightButtonReleased != 0 || (*(unsigned char*) &io_LastKeyScancode) == 1) {
			d2_DialogCloseRequested = 1;
			for (i = 0; i < 9; i++) {
				d2_ToggleMessageFilterFlag(0x605 + i, d2_GetControlValue(btn[i]) == 0);
			}
		}
	}
	d2_DestroyForm(h);
}
