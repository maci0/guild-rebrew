#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d2.v1/client_dialog_state.h"

void __cdecl cm_RequestModifyHealth(int, int);
unsigned short __cdecl gm_RandomMod(int);
void __cdecl gm_ApplyMiracleEffect(char*, int);
int __cdecl d2_LoadForm(int, int, char*);
void __cdecl d2_SetOverlayAnimation(int, int);
void __cdecl d2_CenterDialogWindows(int);
void __cdecl d2_SetForm(int, int);
int __cdecl io_AppendText(char*, ...);
int __cdecl d2_CheckActionBlocker(char*, int);
int __cdecl main_RunFrameLoop(void*, int);
void __cdecl d2_DestroyForm(int);

#if defined(REBREW_GOLD)
/* ADDRESS: GOLD 0x005cd430 */
int __cdecl gm_HandleWunder(char* e)
{
	int r;
	int dlg;

	if (e[2] != 6 && e[2] != 7) {
		if (*(int*) (e + 0x194) < 4) {
			return 0x20;
		}
		cm_RequestModifyHealth(*(int*) (e + 4), -4);
		gm_ApplyMiracleEffect(e, gm_RandomMod(6));
		return 0x10;
	}
	if (e[2] == 6) {
		r = 0;
		dlg = d2_LoadForm(0, 0, "privillegien\\wunder");
		d2_SetOverlayAnimation(0, 0);
		d2_CenterDialogWindows(dlg);
		d2_SetForm(dlg, 1);
		io_AppendText((char*) (0x1df6), 4);
		d2_DialogButtonAction = -1;
		do {
			if (d2_DialogButtonAction != -1) {
				if (d2_DialogButtonAction == 0) {
					if (d2_CheckActionBlocker(e, 4) != 0) {
						cm_RequestModifyHealth(*(int*) (e + 4), -4);
						gm_ApplyMiracleEffect(e, gm_RandomMod(6));
						r = 1;
						d2_DialogCloseRequested = 1;
					}
				} else if (d2_DialogButtonAction == 1) {
					d2_DialogCloseRequested = 1;
				}
			}
			if (io_RightButtonReleased != 0) {
				d2_DialogCloseRequested = 1;
			}
		} while (main_RunFrameLoop((void*) gm_HandleWunder, 0x657c7) != 0);
		d2_DestroyForm(dlg);
		return r;
	}
	return 0;
}
#else
/* ADDRESS: GOLDTL 0x005d96d0 */
/* ADDRESS: GOLDDE 0x005baf30 */
int __cdecl gm_HandleWunder(char* e)
{
	int r;
	int dlg;

	if (e[2] != 6 && e[2] != 7) {
		if (*(int*) (e + 0x194) < 4) {
			return 0x20;
		}
		cm_RequestModifyHealth(*(int*) (e + 4), -4);
		gm_ApplyMiracleEffect(e, gm_RandomMod(6));
		return 0x10;
	}
	if (e[2] == 6) {
		r = 0;
		dlg = d2_LoadForm(0, 0, "privillegien\\wunder");
		d2_SetOverlayAnimation(0, 0);
		d2_CenterDialogWindows(dlg);
		d2_SetForm(dlg, 1);
		io_AppendText((char*) (0x1df6), 4);
		d2_DialogButtonAction = -1;
		do {
			if (d2_DialogButtonAction != -1) {
				if (d2_DialogButtonAction == 2) {
					if (d2_CheckActionBlocker(e, 4) != 0) {
						cm_RequestModifyHealth(*(int*) (e + 4), -4);
						gm_ApplyMiracleEffect(e, gm_RandomMod(6));
						r = 1;
						d2_DialogCloseRequested = 1;
					}
				} else if (d2_DialogButtonAction == 1) {
					d2_DialogCloseRequested = 1;
				}
			}
			if (io_RightButtonReleased != 0) {
				d2_DialogCloseRequested = 1;
			}
		} while (main_RunFrameLoop((void*) gm_HandleWunder, 0x657c7) != 0);
		d2_DestroyForm(dlg);
		return r;
	}
	return 0;
}
#endif
