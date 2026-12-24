/* clang-format off */
#include "Develop/Units/d2.v1/d2_gui.h"
/* clang-format on */

#include "Develop/Units/vfs/txt_text_ids.h"
extern int sv_ClickedObjekt;
extern int main_DebugHotkeysEnabled;
extern char io_LastKeyScancode;

int main_RunFrameLoop(void*, int);
int RegisterStatusText(char*, int, int);
void d2_RunTalenteDialog(char*, int, int);
/* clang-format off */
#include "Develop/Units/d2.v1/client_dialog_helpers.h"
#include "Develop/DieGildeAddOn/game/spiel.h"
/* clang-format on */

/* ADDRESS: GOLDDETL 0x00585640 */
/* ADDRESS: GOLDDE 0x00597500 */
void d2_RunCharacterActionsHud(char* e, int mode)
{
	int handwerk;
	int suicide;
	int verhandeln;
	int beweis;
	int meister;
	int spionage;

	d2_ClearStatusTextSlots();
	while (main_RunFrameLoop((void*) d2_RunCharacterActionsHud, 0x67fff) != 0) {
		if (d2_IsTutorialActionAllowed(8) == 1) {
			verhandeln = RegisterStatusText("contact_VERHANDELN", (int) txt_TextEntries[8190], 0xc);
			handwerk = RegisterStatusText("contact_HANDWERKSKUNST", (int) txt_TextEntries[8176], 0xc);
		}
		else {
			verhandeln = 0;
			handwerk = 0;
		}
		if (d2_IsTutorialInactive() == 1) {
			beweis = RegisterStatusText("contact_BEWEISBUCH", (int) txt_TextEntries[5950], 0xc);
			spionage = RegisterStatusText("contact_SPIONAGE", (int) txt_TextEntries[5880], 0x17);
			meister = RegisterStatusText("contact_MEISTERPRUEFUNG", (int) txt_TextEntries[8180], 0xc);
			suicide = RegisterStatusText("contact_SELBSTMORD", (int) txt_TextEntries[17108], 0x24);
		}
		else {
			beweis = 0;
			spionage = 0;
			meister = 0;
		}
		if (sv_ClickedObjekt != 0) {
			if (sv_ClickedObjekt == verhandeln) {
				d2_RunTalenteDialog(e, mode, 0);
			}
			else if (sv_ClickedObjekt == handwerk) {
				d2_RunTalenteDialog(e, mode, 1);
			}
			else if (sv_ClickedObjekt == beweis) {
				d2_RunOwnBeweiseSichtenDialog(e);
			}
			else if (sv_ClickedObjekt == meister) {
				((void (*)(char*)) d2_RunMeisterpruefungDialog)(e);
			}
			else if (sv_ClickedObjekt == spionage) {
				((void (*)(char*)) d2_OpenSpionageTargetPicker)(e);
			}
			else if (sv_ClickedObjekt == suicide) {
				((void (*)(char*)) d2_ShowWeinkellerDialog)(e);
			}
		}
		else if (main_DebugHotkeysEnabled != 0 && io_LastKeyScancode == 0x2d) {
			d2_ShowGeliebteDialog(e);
		}
	}
}
