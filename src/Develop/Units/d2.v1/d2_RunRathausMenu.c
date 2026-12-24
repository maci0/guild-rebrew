/* clang-format off */
#include "Develop/Units/d2.v1/d2_gui.h"
/* clang-format on */
#include "Develop/Units/vfs/txt_text_ids.h"
extern int gm_AllEntitiesControllable;
extern char io_LastKeyScancode;
extern int sv_ClickedObjekt;

int main_RunFrameLoop(void*, int);
int RegisterStatusText(char*, int, int);

/* ADDRESS: GOLDDETL 0x0058dcc0 */
/* ADDRESS: GOLDDE 0x0059fd30 */
void d2_RunRathausMenu(void)
{
	int kauf;
	int tages;
	int amt;

	d2_ClearStatusTextSlots();
	while (main_RunFrameLoop((void*) d2_RunRathausMenu, 0x67fff) != 0) {
		if (d2_IsTutorialActionAllowed(0x200) == 1) {
			kauf = RegisterStatusText("contact_GEB_KAUFEN", (int) txt_TextEntries[8140], 0x10);
		}
		else {
			kauf = 0;
		}
		if (d2_IsTutorialActionAllowed(0x400) == 1) {
			tages = RegisterStatusText("contact_TAGESORDNUNG", (int) txt_TextEntries[8144], 0x16);
		}
		else {
			tages = 0;
		}
		if (d2_IsTutorialActionAllowed(0x800) == 1) {
			amt = RegisterStatusText("contact_AMT_INFO", (int) txt_TextEntries[140], 0x16);
		}
		else {
			amt = 0;
		}
		if (gm_AllEntitiesControllable != 0 && io_LastKeyScancode == 0x14) {
			d2_ShowTaxStatistics();
		}
		if (sv_ClickedObjekt != 0) {
			if (sv_ClickedObjekt == kauf) {
				d2_OpenRathausGebInfo();
			}
			else if (sv_ClickedObjekt == tages) {
				d2_OpenTagesordnungDialog();
			}
			else if (sv_ClickedObjekt == amt) {
				d2_RunAmtCandidatesMenu();
			}
		}
	}
}
