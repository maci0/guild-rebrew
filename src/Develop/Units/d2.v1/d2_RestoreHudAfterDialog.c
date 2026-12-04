#include "Develop/client_types.h"
#include "Develop/Units/d2.v1/d2_gui.h"
extern int d2_PlayerBarFormId;
#include "Develop/DieGildeAddOn/game/game_data.h"


void __cdecl d2_DestroyForm(int);

void __cdecl d2_SetFormVisibility(int, int);

/* ADDRESS: GOLDDE 0x005134e0 */
void __cdecl d2_RestoreHudAfterDialog(void)
{
	d2_DestroyForm(d2_PlayerBarFormId);
	d2_PlayerBarFormId = -1;
	ResetDisplayCounters();
	if (d2_InfoPanelFormId != -1) {
		d2_SetFormVisibility(d2_InfoPanelFormId, 1);
	}
	d2_UpdateSelectionPanels();
}
