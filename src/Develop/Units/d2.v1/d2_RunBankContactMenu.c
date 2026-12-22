#include "Develop/DieGildeAddOn/game/game_player.h"
#include "Develop/DieGildeAddOn/game/spiel.h"
#include "Develop/Units/d2.v1/d2_gui.h"
extern char g_14ad1b0[];
extern char d2_SelectedEntityUiFlags[];
extern char d2_MeisterbriefTextId[];
extern char sv_ClickedObjekt[];
int main_RunFrameLoop(void* handler_fn, int flags);
char* RegisterStatusText(char* name, int id, int len);
void d2_OpenMeisterbriefDialog(char* obj);
void d2_ShowMoneyExchangeDialog(char* obj);

/* ADDRESS: GOLDTL 0x005a7200 */
/* ADDRESS: GOLDDETL 0x0058bf10 */
/* ADDRESS: GOLDDE 0x0059df80 */
/* ADDRESS: GOLD 0x0059e0d0 */
void d2_RunBankContactMenu(char* subject)
{
	char* s1;
	char* s2;
	char* s3;
	char* s4;
	char* obj;

	s3 = 0;
	s4 = 0;
	d2_ClearStatusTextSlots();
	if (!main_RunFrameLoop((void*) d2_RunBankContactMenu, 0x67fff)) {
		return;
	}
	do {
		s1 = RegisterStatusText("contact_GELDWECHSEL", *(int*) ((int) &d2_MeisterbriefTextId + 0x39c8), 0x10);
		s2 = RegisterStatusText("contact_KREDITE", *(int*) ((int) &d2_MeisterbriefTextId + 0x3918), 0x10);
		if (*(int*) &d2_SelectedEntityUiFlags & 0x200) {
			s3 = RegisterStatusText("contact_MEISTERBRIEF", *(int*) &d2_MeisterbriefTextId, 0x16);
			s4 = RegisterStatusText("contact_VERMOEGENSUEBERSICHT", *(int*) &g_14ad1b0, 0x16);
		}
		obj = *(char**) &sv_ClickedObjekt;
		if (obj) {
			if (obj == s3) {
				d2_OpenMeisterbriefDialog(subject);
				obj = *(char**) &sv_ClickedObjekt;
			}
			else if (obj == s4) {
				d2_SelectWealthOverviewTarget(subject);
				obj = *(char**) &sv_ClickedObjekt;
			}
			if (obj) {
				if (*(unsigned short*) (subject + 0x27) == gm_LocalPlayerSlot) {
					if (obj == s1) {
						d2_RunGeldleiheWechselDialog(subject);
					}
					else if (obj == s2) {
						d2_RunKreditGeberDialog(subject);
					}
				}
				else {
					if (obj == s1) {
						d2_ShowMoneyExchangeDialog(subject);
					}
					else if (obj == s2) {
						d2_ShowLoanDialog(subject);
					}
				}
			}
		}
	} while (main_RunFrameLoop((void*) d2_RunBankContactMenu, 0x67fff));
}
