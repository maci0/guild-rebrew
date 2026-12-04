// SIZE 0x3cc
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d2.v1/d2_gui.h"
#include "Develop/Units/m_alloc/m_alloc.h"
typedef struct {
	char pad0[0x27c];
	int panel;
	char pad280[0x3cc - 0x280];
} Slot;

extern int d2_HudVisibleFlag;
#include "Develop/client_types.h"
extern Win_1015f40 d2_Windows[0x60];
extern int d2_GroundplanElements[15];
extern int d2_HudMsgFilterBtnId;
extern int g_6a259c;
extern int d2_HudTreasuryLabelId;

void __cdecl d2_SetFormVisibility(int h, int v);
void __cdecl d2_SetSlotVisibility(int h, int v);

/* ADDRESS: GOLDDE 0x00510370 */
void __cdecl d2_UpdateHudVisibility(int show)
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
	if (g_6a259c != -1) {
		d2_SetSlotVisibility(g_6a259c, show);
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
		d2_SetSlotVisibility(((Slot*)d2_Windows)[d2_HudTopBarWindowId].panel, show);
	}
	for (i = 0; i < 15; i++) {
		if (d2_GroundplanElements[i] != -1) {
			d2_SetSlotVisibility(d2_GroundplanElements[i], show);
		}
	}
}
