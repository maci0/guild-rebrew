/* clang-format off */
#include "Develop/DieGildeAddOn/game/entity_record.h"


#include "Develop/DieGildeAddOn/game/game_player.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d3/d3_object.h"
#include "Develop/Units/d2.v1/client_dialog_state.h"
/* clang-format on */

int d2_LoadForm(int, int, char*);
int gm_AccumulateTyped2(ENTITY_RECORD*);
void d2_CenterDialogWindows(int);
void d2_SetForm(int, int);
void d2_InitWindowBounds(int);
int io_AppendText(char*, ...);
int d2_GetWindowListItem(int, int, int);
int gm_AmountToUnits(int, char);
/* clang-format off */
#include "Develop/Units/d2.v1/d2_gui.h"
/* clang-format on */
void d2_SetOverlayAnimation(int, int);
int d2_GetControlValue(int);
int gm_ConvertUnitsToAmount(int, char);
void cm_RequestMoveCredits(int, int, char, int);
int main_RunFrameLoop(void*, int);
void d2_DestroyForm(int);

#if defined(REBREW_GOLD)
#define DIALOG_BUTTON_OK 0
#else
#define DIALOG_BUTTON_OK 2
#endif

#if defined(REBREW_GOLD) || defined(REBREW_GOLDDETL)
int gm_SumQueryEntryValues(int containerId);
#define gm_SumContainerCredits gm_SumQueryEntryValues
#endif

/* ADDRESS: GOLDTL 0x005a3e10 */
/* ADDRESS: GOLDDETL 0x00588b20 */
/* ADDRESS: GOLD 0x0059ac30 */
/* ADDRESS: GOLDDE 0x0059aae0 */
void d2_RunWeinkellerDialog(void)
{
	int sl;
	int dlg;
	int have;
	int stock;
	int max;
	int v;

	dlg = d2_LoadForm(0, 0, "locations\\wohnsitz\\weinkeller");
	have = gm_AccumulateTyped2(((ENTITY_RECORD*) &((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[gm_LocalPlayerSlot]));
	stock = gm_SumContainerCredits(*(int*) (sv_SelectedBuilding + 0x14));
	d2_CenterDialogWindows(dlg);
	d2_SetForm(dlg, 0);
	d2_InitWindowBounds(d2_CurrentWindowId);
	d2_SetForm(dlg, 1);
	io_AppendText((char*) (0x1a4c));
	d2_SetForm(dlg, 2);
	sl = d2_GetWindowListItem(dlg, 2, io_AppendText((char*) (0x1a4d), gm_ActiveTownIndex));
	max = gm_AmountToUnits(stock, gm_ActiveTownIndex) + gm_AmountToUnits(have, gm_ActiveTownIndex) >
				  gm_AmountToUnits(stock, gm_ActiveTownIndex)
			  ? gm_AmountToUnits(stock, gm_ActiveTownIndex) + gm_AmountToUnits(have, gm_ActiveTownIndex)
			  : gm_AmountToUnits(stock, gm_ActiveTownIndex);
	d2_SetElementValue(sl, 0, max, gm_AmountToUnits(stock, gm_ActiveTownIndex));
	d2_SetOverlayAnimation(0, 0);
	if (main_RunFrameLoop((void*) d2_RunWeinkellerDialog, 0x677c7) != 0) {
		do {
			if (io_RightButtonReleased != 0 || d2_DialogButtonAction == 1) {
				d2_DialogCloseRequested = 1;
			}
			if (d2_DialogButtonAction == DIALOG_BUTTON_OK) {
				v = gm_ConvertUnitsToAmount(d2_GetControlValue(sl), gm_ActiveTownIndex);
				if (stock < v) {
					cm_RequestMoveCredits(
						*(int*) (sv_SelectedBuilding + 2),
						((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[gm_LocalPlayerSlot].entity_id,
						gm_ActiveTownIndex,
						v - stock
					);
				}
				else {
					cm_RequestMoveCredits(
						((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[gm_LocalPlayerSlot].entity_id,
						*(int*) (sv_SelectedBuilding + 2),
						gm_ActiveTownIndex,
						stock - v
					);
				}
				d2_DialogCloseRequested = 1;
			}
		} while (main_RunFrameLoop((void*) d2_RunWeinkellerDialog, 0x677c7) != 0);
	}
	if (dlg != 0) {
		d2_DestroyForm(dlg);
	}
	d3_EndCameraAndUiMode();
}
