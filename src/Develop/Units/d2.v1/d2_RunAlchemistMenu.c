/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d2.v1/client_dialog_state.h"
#include "Develop/Units/d2.v1/d2_gui.h"
/* clang-format on */
extern int d2_SelectedEntityUiFlags;
extern int sv_ClickedObjekt;
#include "Develop/Units/vfs/txt_text_ids.h"

int main_RunFrameLoop(void (*)(char*, char*), int);
int RegisterStatusText(char*, int, int);
void d2_OpenTransportPanel(char*);
void d2_ShowLagerOptions(unsigned char* buildingRecord, int ownerEntityId);
void d2_RunDomizilKabinettDialog(char*, char*);
void d2_ShowModalMessageBox(int, int);
unsigned int d2_RunProduktionDialog();

/* ADDRESS: GOLDDETL 0x00570790 */
/* ADDRESS: GOLDDE 0x005821d0 */
void d2_RunAlchemistMenu(char* a, char* b)
{
	int book;
	int alch;
	int x;
	int y;
	int contract;
	int store;
	int transport;
	int alchcontract;
	int r;

	contract = 0;
	store = 0;
	transport = 0;
	book = 0;
	alchcontract = 0;
	alch = 0;
	d2_ClearStatusTextSlots();
	while (main_RunFrameLoop(d2_RunAlchemistMenu, 0x67fff) != 0) {
		if (io_RightButtonReleased != 0) {
			d2_DialogCloseRequested = 1;
		}
		if (d2_SelectedEntityUiFlags & 0x200) {
			alch = RegisterStatusText("contact_REZEPTBUCH", (int) txt_TextEntries[16462], 0x16);
			book = RegisterStatusText("contact_PRODUKTION_ALCHIMIST", (int) txt_TextEntries[8054], 0x13);
		}
		if (d2_SelectedEntityUiFlags & 0x400) {
			contract = RegisterStatusText("contact_CONTRACT", (int) txt_TextEntries[16440], 0xe);
			store = RegisterStatusText("contact_LAGER", (int) txt_TextEntries[TXT_CONTACT_LAGER], 0xe);
			transport = RegisterStatusText("contact_TRANSPORT", (int) txt_TextEntries[TXT_CONTACT_TRANSPORT], 0x15);
			alchcontract = RegisterStatusText("contact_ALCHIMISTENVERTRAG", (int) txt_TextEntries[16439], 0x16);
		}
		if (sv_ClickedObjekt != 0) {
			if (sv_ClickedObjekt == transport) {
				d2_OpenTransportPanel(a);
			}
			else if (sv_ClickedObjekt == store) {
				d2_ShowLagerOptions(a, *(int*) (a + 0x5d));
			}
			else if (*(int*) (b + 0x1c) != 0) {
				d2_RunDomizilKabinettDialog(a, b);
			}
			else if (sv_ClickedObjekt == book) {
				r = he_GetActionProgress(a, &y, (float*) &x, 0);
				if (r != 0) {
					d2_ShowModalMessageBox((int) txt_TextEntries[16812 + r], 0x100);
				}
				else {
					d2_RunProduktionDialog(a);
				}
			}
			else if (sv_ClickedObjekt == alch) {
				d2_ShowAlchemyFormulaBook((int) a);
			}
			else if (sv_ClickedObjekt == alchcontract) {
				d2_RunAlchemistryWorkshopDialog(a);
			}
			else if (sv_ClickedObjekt == contract) {
				d2_RunAlchemyDialog(a);
			}
		}
	}
}
