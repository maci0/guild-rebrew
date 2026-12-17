#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d2.v1/d2_gui.h"

/* SIZE 0x1c */
typedef struct {
	int win;
	int items[6];
} CARD_ROW_WIN;

extern char str_Locations_zigeuner_poker[];
extern int d2_CardGameFormId;
extern int d2_CardGameButtonIds[5];
extern int d2_CardGameBetGaugeId;
extern CARD_ROW_WIN d2_CardGameRowWindows[];
extern char* d2_CardGameButtonText[5];

int d2_LoadForm(int, int, char*);
void d2_SetOverlayAnimation(int, int);
int d2_SetForm(int, int);
void d2_CreateButtonRow(int, int, int*, int, ...);
#if defined(REBREW_GOLD)
#define d2_CenterDialogWindows d2_CenterTopLevelWindows
#define d2_SetElementEnabled d2_SetElementEnabledVisibility
#else
void d2_CenterDialogWindows(int);
void d2_SetElementEnabled(int, int);
#endif

static __inline void d2_ResetCardRow(CARD_ROW_WIN* row, int active)
{
	int i;
	row->win = d2_CurrentWindowId;
	for (i = 0; i < 5; i++) {
		row->items[i] = -1;
	}
	row->items[5] = active;
}

/* ADDRESS: GOLDTL 0x005e6ba0 */
/* ADDRESS: GOLD 0x005d9f30 */
/* ADDRESS: GOLDDETL 0x005c7e60 */
int d2_OpenPokerDialog(void)
{
	if (d2_CardGameFormId != -1) {
		return 0;
	}
	d2_CardGameFormId = d2_LoadForm(0, 0, str_Locations_zigeuner_poker);
	if (d2_CardGameFormId == -1) {
		return 0;
	}
	d2_CardGameBetGaugeId = -1;
	d2_SetOverlayAnimation(0, 0);
	d2_CenterDialogWindows(d2_CardGameFormId);
	d2_SetForm(d2_CardGameFormId, 1);
	d2_ResetCardRow(&d2_CardGameRowWindows[1], 0);
	d2_SetForm(d2_CardGameFormId, 2);
	d2_ResetCardRow(&d2_CardGameRowWindows[2], 0);
	d2_SetForm(d2_CardGameFormId, 3);
	d2_ResetCardRow(&d2_CardGameRowWindows[0], 1);
	d2_SetForm(d2_CardGameFormId, 6);
	d2_CreateButtonRow(d2_CurrentWindowId, 0, d2_CardGameButtonIds, 5, d2_CardGameButtonText[0],
		d2_CardGameButtonText[1], d2_CardGameButtonText[2], d2_CardGameButtonText[3], d2_CardGameButtonText[4]);
	d2_SetElementEnabled(d2_CardGameButtonIds[2], 0);
	return 1;
}
