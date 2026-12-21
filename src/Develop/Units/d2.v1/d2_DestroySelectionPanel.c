/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/m_alloc/m_alloc.h"
/* clang-format on */
extern int d2_InfoPanelBuildingIconId;
extern int d2_InfoPanelSlotIconIds[4];
extern int d2_TransporterPanelWinId;
extern int d2_PersonPanelPortraitId;
extern int d2_InfoPanelBuildBtnId;
extern int d2_InfoPanelPickerBtnId;
extern int d2_InfoPanelInventoryBtnId;
extern int d2_InfoPanelTradeRouteBtnId;
extern int d2_InfoPanelPlantingBtnId;

void d2_DestroyForm(int);
/* ADDRESS: GOLD 0x529ff0 */

/* ADDRESS: GOLDDETL 0x005180a0 */
/* ADDRESS: GOLD 0x00529ff0 */
/* ADDRESS: GOLDDE 0x00529fb0 */
void d2_DestroySelectionPanel(void)
{
	int i;

	if (d2_InfoPanelFormId != -1) {
		for (i = 0; i < 4; i++) {
			if (d2_InfoPanelSlotIconIds[i] != -1) {
				d2_DestroyElement(d2_InfoPanelSlotIconIds[i]);
				d2_InfoPanelSlotIconIds[i] = -1;
			}
		}
		d2_DestroyForm(d2_InfoPanelFormId);
		d2_InfoPanelFormId = -1;
		d2_InfoPanelBuildingIconId = -1;
		d2_CurrentValueBar = -1;
		d2_InfoPanelPlantingBtnId = -1;
		d2_InfoPanelTopButtonId = -1;
		d2_InfoPanelInventoryBtnId = -1;
		d2_InfoPanelTradeRouteBtnId = -1;
		d2_InfoPanelBuildBtnId = -1;
		d2_InfoPanelPickerBtnId = -1;
		d2_PersonPanelPortraitId = -1;
		d2_TransporterPanelWinId = -1;
	}
}
