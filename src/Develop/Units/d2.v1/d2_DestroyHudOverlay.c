#include "Develop/DieGildeAddOn/game/game_data.h"
extern int d2_HudUnusedBtnId;
extern int d2_HudMsgFilterBtnId;
extern int d2_HudTreasuryLabelId;

void d2_SetFormVisibility(int h, int v);
#ifdef REBREW_GOLD
#define d2_DestroyElement d2_DestroyGuiElement
#endif
void d2_DestroyElement(int h);
void d2_SetSlotVisibility(int h, int v);

/* ADDRESS: GOLDDETL 0x005104f0 */
/* ADDRESS: GOLDDE 0x00522280 */
void d2_DestroyHudOverlay(void)
{
	if (d2_InfoPanelFormId != -1) {
		d2_SetFormVisibility(d2_InfoPanelFormId, 0);
	}
	if (d2_HudFamilyTreeButtonId != -1) {
		d2_DestroyElement(d2_HudFamilyTreeButtonId);
		d2_HudFamilyTreeButtonId = -1;
	}
	if (d2_HudRankingButtonId != -1) {
		d2_DestroyElement(d2_HudRankingButtonId);
		d2_HudRankingButtonId = -1;
	}
	if (d2_HudCityStatsButtonId != -1) {
		d2_DestroyElement(d2_HudCityStatsButtonId);
		d2_HudCityStatsButtonId = -1;
	}
	if (d2_HudUnusedBtnId != -1) {
		d2_DestroyElement(d2_HudUnusedBtnId);
		d2_HudUnusedBtnId = -1;
	}
	if (d2_HudInventoryButtonId != -1) {
		d2_DestroyElement(d2_HudInventoryButtonId);
		d2_HudInventoryButtonId = -1;
	}
	if (d2_HudPlayerStatsButtonId != -1) {
		d2_DestroyElement(d2_HudPlayerStatsButtonId);
		d2_HudPlayerStatsButtonId = -1;
	}
	if (d2_HudMsgFilterBtnId != -1) {
		d2_DestroyElement(d2_HudMsgFilterBtnId);
		d2_HudMsgFilterBtnId = -1;
	}
	if (d2_HudCityMapButtonId != -1) {
		d2_DestroyElement(d2_HudCityMapButtonId);
		d2_HudCityMapButtonId = -1;
	}
	if (d2_HudCompassButtonId != -1) {
		d2_DestroyElement(d2_HudCompassButtonId);
		d2_HudCompassButtonId = -1;
	}
	if (d2_HudPlayerTitleButtonId != -1) {
		d2_DestroyElement(d2_HudPlayerTitleButtonId);
		d2_HudPlayerTitleButtonId = -1;
	}
	if (d2_HudTreasuryLabelId != -1) {
		d2_DestroyElement(d2_HudTreasuryLabelId);
		d2_HudTreasuryLabelId = -1;
	}
	if (d2_EventBarToggleButtonId != -1) {
		d2_SetSlotVisibility(d2_EventBarToggleButtonId, 0);
	}
}
