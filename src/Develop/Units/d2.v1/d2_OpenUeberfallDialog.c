/* clang-format off */
#include "Develop/Units/d2.v1/client_dialog_helpers.h"
#include "Develop/Units/d2.v1/d2_gui.h"
/* clang-format on */

extern int g_14abd70;

int d2_CheckOwnerBlocked(char*);
void d2_InitPlayerBar(char*, int);
void d2_RunCityScrollMapDialog(int, void*, int, void*, int);
void sv_ClearObjectSelection(void);

/* ADDRESS: GOLDDETL 0x005822c0 */
void d2_OpenUeberfallDialog(char* a)
{
	if (d2_CheckOwnerBlocked(a) == 0) {
		d2_InitPlayerBar(a, 0);
		d2_RunCityScrollMapDialog(4, 0, g_14abd70, (void*) d2_ConfirmUeberfall, 0);
		d2_RestoreHudAfterDialog();
		sv_ClearObjectSelection();
	}
}
