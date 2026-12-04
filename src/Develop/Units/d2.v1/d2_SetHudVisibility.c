/* Twin of GOLDTL 0x5270c0; the GOLD slot records are 0x3c4 bytes, not 0x3cc. */

// SIZE 0x3c4
#include "Develop/client_types.h"
#include "Develop/Units/d2.v1/gold_window.h"
#include "Develop/Units/d2.v1/d2_gui.h"

extern int d2_InfoPanelFormId;
extern int d2_HudVisibleFlag;
extern int d2_EventBarToggleButtonId;
extern int d2_HudTopBarWindowId;
extern Slot_f8f110 g_f8f110[];
extern int d2_GroundplanElements[15];
extern int d2_HudFamilyTreeButtonId;
extern int d2_HudRankingButtonId;
extern int d2_HudCityStatsButtonId;
extern int d2_HudInventoryButtonId;
extern int d2_HudPlayerStatsButtonId;
extern int d2_HudMsgFilterBtnId;
extern int d2_HudUnusedBtnId;
extern int d2_HudCityMapButtonId;
extern int d2_HudCompassButtonId;
extern int d2_HudPlayerTitleButtonId;
extern int d2_HudTreasuryLabelId;

void __cdecl d2_SetFormVisibility(int h, int v);

void __cdecl d2_SetHudVisibility(int show)
{
	int i;

	d2_HudVisibleFlag = show;
	if (d2_InfoPanelFormId != -1) {
		d2_SetFormVisibility(d2_InfoPanelFormId, show);
	}
	d2_SetTooltipPanelVisible(show);
	if (d2_InfoPanelFormId != -1) {
		d2_SetFormVisibility(d2_InfoPanelFormId, show);
	}
	if (d2_HudFamilyTreeButtonId != -1) {
		d2_ApplyElementEnabled(d2_HudFamilyTreeButtonId, show);
	}
	if (d2_HudRankingButtonId != -1) {
		d2_ApplyElementEnabled(d2_HudRankingButtonId, show);
	}
	if (d2_HudCityStatsButtonId != -1) {
		d2_ApplyElementEnabled(d2_HudCityStatsButtonId, show);
	}
	if (d2_HudInventoryButtonId != -1) {
		d2_ApplyElementEnabled(d2_HudInventoryButtonId, show);
	}
	if (d2_HudPlayerStatsButtonId != -1) {
		d2_ApplyElementEnabled(d2_HudPlayerStatsButtonId, show);
	}
	if (d2_HudMsgFilterBtnId != -1) {
		d2_ApplyElementEnabled(d2_HudMsgFilterBtnId, show);
	}
	if (d2_HudUnusedBtnId != -1) {
		d2_ApplyElementEnabled(d2_HudUnusedBtnId, show);
	}
	if (d2_HudCityMapButtonId != -1) {
		d2_ApplyElementEnabled(d2_HudCityMapButtonId, show);
	}
	if (d2_HudCompassButtonId != -1) {
		d2_ApplyElementEnabled(d2_HudCompassButtonId, show);
	}
	if (d2_EventBarToggleButtonId != -1 && show == 0) {
		d2_ApplyElementEnabled(d2_EventBarToggleButtonId, show);
	}
	if (d2_HudPlayerTitleButtonId != -1) {
		d2_ApplyElementEnabled(d2_HudPlayerTitleButtonId, show);
	}
	if (d2_HudTreasuryLabelId != -1) {
		d2_ApplyElementEnabled(d2_HudTreasuryLabelId, show);
	}
	if (d2_HudTopBarWindowId != -1) {
		d2_ApplyElementEnabled(((GOLD_GUI_WINDOW*) ((char*) g_f8f110 + 0x10))[d2_HudTopBarWindowId].id, show);
	}
	for (i = 0; i < 15; i++) {
		if (d2_GroundplanElements[i] != -1) {
			d2_ApplyElementEnabled(d2_GroundplanElements[i], show);
		}
	}
}
