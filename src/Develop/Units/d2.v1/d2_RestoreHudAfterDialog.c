/* clang-format off */
#include "Develop/client_types.h"
#include "Develop/Units/d2.v1/d2_gui.h"
/* clang-format on */
extern int d2_PlayerBarFormId;
/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */

void d2_DestroyForm(int);

void d2_SetFormVisibility(int, int);

/* ADDRESS: GOLDDETL 0x005134e0 */
/* ADDRESS: GOLDDE 0x00525440 */
void d2_RestoreHudAfterDialog(void)
{
	d2_DestroyForm(d2_PlayerBarFormId);
	d2_PlayerBarFormId = -1;
	ResetDisplayCounters();
	if (d2_InfoPanelFormId != -1) {
		d2_SetFormVisibility(d2_InfoPanelFormId, 1);
	}
	d2_UpdateSelectionPanels();
}
