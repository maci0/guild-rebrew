#if defined(REBREW_GOLD)
#include "Develop/DieGildeAddOn/game/game_data.h"
extern int d2_CardGameBetGaugeId;
extern int d2_CardGameFormId;
#include "Develop/Units/d2.v1/gold_window.h"
extern int g_6f35a4;
extern int g_6f35a8;

int d2_SetForm(int k, int i);
int d2_AddWindowSlider(int x, int y, int barLength, int value, int maxValue, int resourceId, int flags, int windowId);
int gm_AmountToUnits(int a, unsigned char k);
void d2_SetElementValue(int id, ...);
void d2_ApplyElementEnabled(int id, int flag);
/* ADDRESS: GOLD 0x005da0a0 */
void d2_UpdateCardGameBetGauge(int param_1)
{
    if (param_1 != 0) {
        if (d2_CardGameBetGaugeId == -1) {
            d2_SetForm(d2_CardGameFormId, 5);
            d2_CardGameBetGaugeId = d2_AddWindowSlider(
                0,
                0,
                d2_Windows[d2_CurrentWindowId].width - 0xb4,
                0,
                100,
                0x7b,
                2,
                d2_CurrentWindowId
            );
            d2_SetElementValue(
                d2_CardGameBetGaugeId,
                gm_AmountToUnits(g_6f35a4, (*(char*) &gm_ActiveTownIndex)),
                gm_AmountToUnits(g_6f35a8, (*(char*) &gm_ActiveTownIndex)),
                gm_AmountToUnits(g_6f35a4, (*(char*) &gm_ActiveTownIndex)),
                1
            );
        } else {
            d2_ApplyElementEnabled(d2_CardGameBetGaugeId, param_1);
        }
    }
}
#else
#include "Develop/DieGildeAddOn/game/game_data.h"
extern int d2_CardGameBetGaugeId;
extern int d2_CardGameFormId;
#include "Develop/client_types.h"
extern s_1015f4c d2_WindowMetricsView[];
extern int g_776644;
extern int g_776648;

void d2_SetForm(int, int);
int d2_AddWindowValueGauge(int x, int y, int barLength, int value, int maxValue, int resourceId, int flags, int win);
int gm_AmountToUnits(int, char);
#include "Develop/Units/d2.v1/d2_gui.h"
void d2_SetSlotVisibility(int, int);

/* ADDRESS: GOLDDETL 0x005c7fd0 */
void d2_UpdateCardGameBetGauge(int show)
{
	if (show != 0) {
		if (d2_CardGameBetGaugeId == -1) {
			d2_SetForm(d2_CardGameFormId, 5);
			d2_CardGameBetGaugeId = d2_AddWindowValueGauge(
				0,
				0,
				((int*) d2_WindowMetricsView)[d2_CurrentWindowId * 243] - 0xb4,
				0,
				100,
				0x7b,
				2,
				d2_CurrentWindowId
			);
			d2_SetElementValue(
				d2_CardGameBetGaugeId,
				gm_AmountToUnits(g_776644, (*(char*) &gm_ActiveTownIndex)),
				gm_AmountToUnits(g_776648, (*(char*) &gm_ActiveTownIndex)),
				gm_AmountToUnits(g_776644, (*(char*) &gm_ActiveTownIndex)),
				1
			);
		}
		else {
			d2_SetSlotVisibility(d2_CardGameBetGaugeId, show);
		}
	}
}
#endif
