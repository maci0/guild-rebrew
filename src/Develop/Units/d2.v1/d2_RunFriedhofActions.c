/* clang-format off */
#include "Develop/Units/d3/d3_object.h"
/* clang-format on */
extern int d2_SelectedEntityUiFlags;
extern int sv_ClickedObjekt;
extern int gm_AllEntitiesControllable;
extern char io_LastKeyScancode;
#include "Develop/Units/vfs/txt_text_ids.h"
/* clang-format off */
#include "Develop/Units/d2.v1/d2_gui.h"
#include "Develop/Units/d2.v1/client_dialog_helpers.h"
#include "Develop/DieGildeAddOn/game/spiel.h"
/* clang-format on */

int RegisterStatusText(char*, int, int);
void he_DispatchEntityInteractReturn(int);
void d2_OpenTransportPanel(int);

/* ADDRESS: GOLDDETL 0x00574d60 */
/* ADDRESS: GOLDDE 0x00586840 */
void d2_RunFriedhofActions(int arg)
{
	int graveCareAction;
	int createHelperAction;
	int insuranceAction;
	int burialPlanAction;
	int transportAction;
	int ageAction;
	int hauntAction;
	int ingredientAction;
	int rentGraveAction;

	ageAction = 0;
	hauntAction = 0;
	burialPlanAction = 0;
	ingredientAction = 0;
	createHelperAction = 0;
	graveCareAction = 0;
	insuranceAction = 0;
	transportAction = 0;
	d2_ClearStatusTextSlots();
	while (main_RunFrameLoop(d2_RunFriedhofActions, 0x67fff) != 0) {
		((void (*)(int)) d3_TriggerFriedhofChatScript)(arg);
		if ((d2_SelectedEntityUiFlags & 0x200) != 0) {
			ageAction = RegisterStatusText("contact_ALTERN_LASSEN", (int) txt_TextEntries[16544], 0x2f);
			hauntAction = RegisterStatusText("contact_HEIMSUCHUNG", (int) txt_TextEntries[16532], 0x29);
			ingredientAction = RegisterStatusText("contact_ZUTATEN_SUCHEN", (int) txt_TextEntries[16679], 0x13);
			graveCareAction = RegisterStatusText("contact_GRAEBER_PFLEGEN", (int) txt_TextEntries[16669], 0x2a);
			createHelperAction = RegisterStatusText("contact_GEHILFEN_ERSCHAFFEN", (int) txt_TextEntries[16688], 0x28);
			insuranceAction = RegisterStatusText("contact_VERSICHERUNG", (int) txt_TextEntries[16628], 0x2b);
			burialPlanAction = RegisterStatusText("contact_LIEGEPLAN", (int) txt_TextEntries[16644], 0x13);
			transportAction =
				RegisterStatusText("contact_TRANSPORT", (int) txt_TextEntries[TXT_CONTACT_TRANSPORT], 0x15);
		}
		rentGraveAction = RegisterStatusText("contact_GRAB_MIETEN", (int) txt_TextEntries[16645], 0x16);
		if (sv_ClickedObjekt != 0) {
			if ((d2_SelectedEntityUiFlags & 0x200) != 0) {
				he_DispatchEntityInteractReturn(arg);
				if (sv_ClickedObjekt == ageAction) {
					d2_RunAlternLassenDialog((const unsigned char*) arg);
				}
				else if (sv_ClickedObjekt == hauntAction) {
					d2_ShowHauntingDialog((char*) arg);
				}
				else if (sv_ClickedObjekt == ingredientAction) {
					d2_RunRohstoffsuchenDialog((unsigned char*) arg);
				}
				else if (sv_ClickedObjekt == graveCareAction) {
					d2_StartGrabpflege(arg);
				}
				else if (sv_ClickedObjekt == createHelperAction) {
					d2_OpenFriedhofGehilfenDialog((char*) arg);
				}
				else if (sv_ClickedObjekt == insuranceAction) {
					d2_RunDeathPactDialog((char*) arg);
				}
				else if (sv_ClickedObjekt == burialPlanAction) {
					d2_RunLiegeplanDialog(arg);
				}
				else if (sv_ClickedObjekt == transportAction) {
					d2_OpenTransportPanel(arg);
				}
			}
			if ((d2_SelectedEntityUiFlags & 0x80) != 0 && sv_ClickedObjekt == rentGraveAction) {
				d2_RunGraveyardDialog((unsigned char*) arg);
			}
		}
		else if (gm_AllEntitiesControllable != 0) {
			if ((*(unsigned char*) &io_LastKeyScancode) == 0x1e) {
				d2_RunAlternLassenDialog((const unsigned char*) arg);
			}
			else if ((*(unsigned char*) &io_LastKeyScancode) == 0x2f) {
				d2_RunDeathPactDialog((char*) arg);
			}
			else if ((*(unsigned char*) &io_LastKeyScancode) == 0x22) {
				d2_OpenFriedhofFogDialog(arg);
			}
			else if ((*(unsigned char*) &io_LastKeyScancode) == 0x23) {
				d2_ShowHauntingDialog((char*) arg);
			}
			else if ((*(unsigned char*) &io_LastKeyScancode) == 0x19) {
				d2_StartGrabpflege(arg);
			}
			else if ((*(unsigned char*) &io_LastKeyScancode) == 0x16) {
				d2_RunGraveyardDialog((unsigned char*) arg);
			}
			else if ((*(unsigned char*) &io_LastKeyScancode) == 0x11) {
				d2_OpenFriedhofGehilfenDialog((char*) arg);
			}
		}
		d3_UpdateBuildingInteriorState();
	}
}
