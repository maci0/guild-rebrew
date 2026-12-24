/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d2.v1/d2_gui.h"
#include "Develop/Units/m_alloc/m_alloc.h"
#ifdef REBREW_GOLD
#include "Develop/Units/d2.v1/gold_window.h"
#endif
/* clang-format on */

#ifndef REBREW_GOLD
/* Window record of the T&L clients. */
typedef struct {
	char pad0[0x27c];
	int id;
	char pad280[0x3cc - 0x280];
} HUD_WINDOW;
/* SIZE 0x3cc */

extern HUD_WINDOW d2_Windows[0x60];
#endif

extern int d2_HudVisibleFlag;
extern int d2_GroundplanElements[15];
extern int d2_HudMsgFilterBtnId;
extern int d2_HudUnusedBtnId;
extern int d2_HudTreasuryLabelId;

void d2_SetFormVisibility(int h, int v);
void d2_SetSlotVisibility(int h, int v);

/* ADDRESS: GOLDDETL 0x00510370 */
/* ADDRESS: GOLDDE 0x00522100 */
void d2_UpdateHudVisibility(int show)
{
	int i;

	d2_HudVisibleFlag = show;
	if (d2_InfoPanelFormId != -1) {
		d2_SetFormVisibility(d2_InfoPanelFormId, show);
	}
	d2_SetEventLeisteVisibility(show);
	if (d2_InfoPanelFormId != -1) {
		d2_SetFormVisibility(d2_InfoPanelFormId, show);
	}
	if (d2_HudFamilyTreeButtonId != -1) {
		d2_SetSlotVisibility(d2_HudFamilyTreeButtonId, show);
	}
	if (d2_HudRankingButtonId != -1) {
		d2_SetSlotVisibility(d2_HudRankingButtonId, show);
	}
	if (d2_HudCityStatsButtonId != -1) {
		d2_SetSlotVisibility(d2_HudCityStatsButtonId, show);
	}
	if (d2_HudInventoryButtonId != -1) {
		d2_SetSlotVisibility(d2_HudInventoryButtonId, show);
	}
	if (d2_HudPlayerStatsButtonId != -1) {
		d2_SetSlotVisibility(d2_HudPlayerStatsButtonId, show);
	}
	if (d2_HudMsgFilterBtnId != -1) {
		d2_SetSlotVisibility(d2_HudMsgFilterBtnId, show);
	}
	if (d2_HudUnusedBtnId != -1) {
		d2_SetSlotVisibility(d2_HudUnusedBtnId, show);
	}
	if (d2_HudCityMapButtonId != -1) {
		d2_SetSlotVisibility(d2_HudCityMapButtonId, show);
	}
	if (d2_HudCompassButtonId != -1) {
		d2_SetSlotVisibility(d2_HudCompassButtonId, show);
	}
	if (d2_EventBarToggleButtonId != -1 && show == 0) {
		d2_SetSlotVisibility(d2_EventBarToggleButtonId, show);
	}
	if (d2_HudPlayerTitleButtonId != -1) {
		d2_SetSlotVisibility(d2_HudPlayerTitleButtonId, show);
	}
	if (d2_HudTreasuryLabelId != -1) {
		d2_SetSlotVisibility(d2_HudTreasuryLabelId, show);
	}
	if (d2_HudTopBarWindowId != -1) {
		d2_SetSlotVisibility(d2_Windows[d2_HudTopBarWindowId].id, show);
	}
	for (i = 0; i < 15; i++) {
		if (d2_GroundplanElements[i] != -1) {
			d2_SetSlotVisibility(d2_GroundplanElements[i], show);
		}
	}
}
