extern char* d2_CurrentWindow;
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d2.v1/client_dialog_state.h"

unsigned short* gm_StartFilteredEntitySearch(int, ...);
char* gm_LookupEntityRecordById(int);
int gm_AccumulateTyped2(char*);
void d2_ClampAmountToRange(int, int, int, int*);
int gm_AmountToUnits(int, unsigned char);
int d2_LoadForm(int, int, char*);
void d2_CenterForm(int, int);
void d2_SetForm(int, int);
int io_AppendText(char*, ...);
int d2_GetWindowListItem(int, int, char*);
#include "Develop/Units/d2.v1/d2_gui.h"
int d2_AddWindowValueGauge(int x, int y, int barLength, int value, int maxValue, int resourceId, int flags, int win);
int main_RunFrameLoop(void*, int);
char* d2_GetControlValue(int);
int gm_ConvertUnitsToAmount(char*, unsigned char);
void d2_DestroyForm(int);

#if defined(REBREW_GOLD)
#define AUCTION_WIDTH() (*(short*) (d2_CurrentWindow + 8))
#define AUCTION_OK_BUTTON 0
#else
#define AUCTION_WIDTH() (*(int*) (d2_CurrentWindow + 0xc))
#define AUCTION_OK_BUTTON 2
#endif
/* ADDRESS: GOLDTL 0x004e3de0 */
/* ADDRESS: GOLD 0x004e24c0 */
/* ADDRESS: GOLDDETL 0x004d07f0 */
/* ADDRESS: GOLDDE 0x004e24c0 */
void cut_RunAuctionBidDialog(char* a, int* b)
{
	int i;
	int val;
	int cap;
	int max;
	int lo;
	int hi;
	int dlg;
	int w;
	int bar;
	int x;
	char* o;
	char* t;

	*(int*) (a + 0x98) = 0;
	for (i = 0; i < b[0x12]; i++) {
		if (b[9 + i] == *(int*) (a + 0x10)) {
			break;
		}
	}
	if (i >= b[0x12]) {
		return;
	}
	if (b[i] == -1) {
		return;
	}
	*(int*) (a + 0x94) = b[8];
	gm_StartFilteredEntitySearch(1, 1, b[0x11]);
	val = b[8];
	o = gm_LookupEntityRecordById(*(int*) (a + 0x10));
	if (o == 0) {
		return;
	}
	cap = gm_AccumulateTyped2(o);
	d2_ClampAmountToRange(val, cap, 0x20, &max);
	lo = gm_AmountToUnits(val, gm_ActiveTownIndex);
	hi = gm_AmountToUnits(max, gm_ActiveTownIndex);
	if (cap < val) {
		return;
	}
	dlg = d2_LoadForm(0, 0, "cutscenes\\pacht");
	d2_CenterForm(dlg, 3);
	d2_DialogButtonAction = -1;
	d2_SetForm(dlg, 0);
	t = io_AppendText((char*) (0x1aa6), gm_ActiveTownIndex);
	io_AppendText((char*) (0x1aa7));
	w = d2_GetWindowListItem(dlg, 0, t);
	d2_SetElementValue(w, lo, hi, lo);
	bar = d2_AddWindowValueGauge((AUCTION_WIDTH() - 0x12c) / 2 - 8, 8, 0x12c, 0, 100, 0x75, 0x42, d2_CurrentWindowId);
	d2_UpdateProgressBar(bar, 0x5dc, 1);
	d2_DialogButtonAction = -1;
	while (main_RunFrameLoop(cut_RunAuctionBidDialog, cut_EventLoopFlags) != 0) {
		if (d2_UpdateProgressBar(bar, 0, 0) == 0) {
			d2_DialogCloseRequested = 1;
		}
		else {
			x = d2_DialogButtonAction;
			if (x != -1) {
				d2_DialogCloseRequested = 1;
				if (x != 1 && x == AUCTION_OK_BUTTON) {
					*(int*) (a + 0x98) = 1;
					*(int*) (a + 0x94) = gm_ConvertUnitsToAmount(d2_GetControlValue(w), gm_ActiveTownIndex);
				}
			}
		}
	}
	d2_DestroyForm(dlg);
}
