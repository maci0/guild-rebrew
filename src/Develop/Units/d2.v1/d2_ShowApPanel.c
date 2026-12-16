#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d2.v1/d2_gui.h"

typedef struct {
	int w;
	char* p;
} D2_DEAL_SUMMARY_BTN;
/* SIZE 0x8 */
extern D2_DEAL_SUMMARY_BTN d2_DealSummaryButtons[256];
extern char str_Panel_Panel_AP[15];
extern int d2_LoadForm(int a, int b, char* name);
void d2_CenterDialogWindows(int obj);
void d2_SetForm(int obj, int a);
int io_AppendText(char*, ...);
int d2_GetControlValue(int key);
int main_RunFrameLoop(void* handler_fn, int flags);
void d2_DestroyForm(int obj);

/* ADDRESS: GOLDTL 0x005c4dc0 */
void d2_ShowApPanel(void)
{
	int dlg;
	int i;
	int v;

	dlg = d2_LoadForm(0, 0, str_Panel_Panel_AP);
	d2_CenterDialogWindows(dlg);
	d2_SetForm(dlg, 1);
	io_AppendText((char*) (0x1ef9));
	d2_PopulateDealSummaryList(dlg, 0, gm_LocalPlayerSlot, 0);
	d2_DialogButtonAction = -1;
	do {
		if (io_RightButtonReleased != 0) {
			d2_DialogCloseRequested = 1;
		}
		if (d2_DialogButtonAction == 2) {
			v = d2_CurrentElementId;
			for (i = 0; i < 0x100; i++) {
				if (d2_DealSummaryButtons[i].p != 0 && d2_DealSummaryButtons[i].w == v) {
					*(int*) ((int) d2_DealSummaryButtons[i].p + 8) = d2_GetControlValue(d2_DealSummaryButtons[i].w);
					d2_SetForm(dlg, 0);
					io_AppendText(str_dollar_C);
					d2_PopulateDealSummaryList(dlg, 0, gm_LocalPlayerSlot, 0);
					break;
				}
			}
		}
	} while (main_RunFrameLoop((void*) d2_ShowApPanel, 0x657c7) != 0);
	d2_DestroyForm(dlg);
}
