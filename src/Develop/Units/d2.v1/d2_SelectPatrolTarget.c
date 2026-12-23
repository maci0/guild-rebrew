#include "Develop/Units/d2.v1/d2_gui.h"
int d2_CheckOwnerBlocked(int);
void d2_InitPlayerBar(int, int);
void d2_RunCityScrollMapDialog(int, int, int, void*, int);
void sv_ClearObjectSelection(void);
#include "Develop/Units/d2.v1/client_dialog_helpers.h"
#include "Develop/Units/vfs/txt_text_ids.h"

/* ADDRESS: GOLDDETL 0x00594400 */
/* ADDRESS: GOLDDE 0x005a6480 */
void d2_SelectPatrolTarget(int building)
{
	if (d2_CheckOwnerBlocked(building) == 0 && building != 0) {
		d2_InitPlayerBar(building, 0);
		d2_RunCityScrollMapDialog(4, 0, (int) txt_TextEntries[6767], d2_ConfirmPatrol, 0);
		d2_RestoreHudAfterDialog();
		sv_ClearObjectSelection();
	}
}
