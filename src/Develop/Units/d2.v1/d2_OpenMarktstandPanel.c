extern char* d2_SelectedBuilding;
extern char* d3_FocusedEntityObject;
extern int d2_BuildingUiRefreshNeeded;
/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */

void d2_DestroySelectionPanel(void);
void d2_SetFormVisibility(int, int);
int gm_QueryEntities(int, int, int, int);
void d2_DispatchTutorialInput(int, int, int, int);
void d2_RunTradeInventoryPanel(int, int);

/* ADDRESS: GOLDDETL 0x00588750 */
/* ADDRESS: GOLDDE 0x0059a710 */
void d2_OpenMarktstandPanel(int buildingArg, int queryTypeId)
{
	(*(int*) &d2_SelectedBuilding) = 0;
	d3_FocusedEntityObject = 0;
	d2_DestroySelectionPanel();
	sv_ClearObjectSelection();
	d2_BuildingUiRefreshNeeded = 1;
	if (d2_InfoPanelFormId != -1) {
		d2_SetFormVisibility(d2_InfoPanelFormId, 0);
	}
	(*(int*) &sv_SelectedBuilding) = gm_QueryEntities(*(int*) (gm_MarketEntity + 0x5d), 1, 0, queryTypeId);
	if ((*(int*) &sv_SelectedBuilding) != 0) {
		d2_DispatchTutorialInput(0x17, (*(int*) &sv_SelectedBuilding), 0, queryTypeId);
		while ((*(int*) &sv_SelectedBuilding) != 0) {
			d2_BuildingUiRefreshNeeded = 1;
			d2_RunTradeInventoryPanel(buildingArg, 9);
		}
	}
	d2_DispatchTutorialInput(0x18, (*(int*) &sv_SelectedBuilding), 0, queryTypeId);
	d2_DispatchTutorialInput(0x17, (*(int*) &sv_SelectedBuilding), 1, queryTypeId);
	(*(int*) &sv_SelectedBuilding) = 0;
	if (d2_InfoPanelFormId != -1) {
		d2_SetFormVisibility(d2_InfoPanelFormId, 1);
	}
}
