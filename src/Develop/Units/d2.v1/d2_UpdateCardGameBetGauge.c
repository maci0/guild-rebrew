#include "Develop/DieGildeAddOn/game/game_data.h"
extern int d2_CardGameBetGaugeId;
extern int d2_CardGameFormId;
#include "Develop/client_types.h"
extern s_1015f4c d2_WindowMetricsView[];
extern int g_776644;
extern int g_776648;

void __cdecl d2_SetForm(int, int);
int __cdecl d2_AddWindowValueGauge(int, int, int, int, int, int, int, int);
int __cdecl gm_AmountToUnits(int, char);
#include "Develop/Units/d2.v1/d2_gui.h"
void __cdecl d2_SetSlotVisibility(int, int);

/* ADDRESS: GOLDDE 0x005c7fd0 */
void __cdecl d2_UpdateCardGameBetGauge(int show)
{
	if (show != 0) {
		if (d2_CardGameBetGaugeId == -1) {
			d2_SetForm(d2_CardGameFormId, 5);
			d2_CardGameBetGaugeId = d2_AddWindowValueGauge(0, 0, ((int*)d2_WindowMetricsView)[d2_CurrentWindowId * 243] - 0xb4, 0, 100, 0x7b, 2,
			    d2_CurrentWindowId);
			d2_SetElementValue(d2_CardGameBetGaugeId, gm_AmountToUnits(g_776644, (*(char*)&gm_ActiveTownIndex)), gm_AmountToUnits(g_776648, (*(char*)&gm_ActiveTownIndex)),
			    gm_AmountToUnits(g_776644, (*(char*)&gm_ActiveTownIndex)), 1);
		}
		else {
			d2_SetSlotVisibility(d2_CardGameBetGaugeId, show);
		}
	}
}
