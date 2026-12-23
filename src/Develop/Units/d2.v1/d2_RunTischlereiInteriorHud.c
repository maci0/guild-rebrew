/* clang-format off */
#include "Develop/Units/d2.v1/d2_gui.h"
/* clang-format on */
extern int d2_SelectedEntityUiFlags;
#include "Develop/Units/vfs/txt_text_ids.h"
/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */
extern int sv_ClickedObjekt;

int main_RunFrameLoop(void*, int);
int RegisterStatusText(char*, int, int);
unsigned int d2_RunProduktionDialog();
void d2_OpenTransportPanel(char*);
void d2_ShowPersonalbuch(char*, char*);
void d2_ShowLagerOptions(unsigned char* buildingRecord, int ownerEntityId);
void d2_OpenMeisterbriefDialog(char*);

/* ADDRESS: GOLDDETL 0x00583470 */
/* ADDRESS: GOLDDE 0x00595330 */
void d2_RunTischlereiInteriorHud(char* e)
{
	int prod;
	int lager;
	int transport;
	int meister;
	int personal;

	meister = 0;
	lager = 0;
	prod = 0;
	transport = 0;
	personal = 0;
	d2_ClearStatusTextSlots();
	while (main_RunFrameLoop((void*) d2_RunTischlereiInteriorHud, 0x67fff) != 0) {
		if (d2_SelectedEntityUiFlags & 0x200) {
			prod = RegisterStatusText("contact_PRODUKTION_TISCHLER", (int) txt_TextEntries[8150], 0x13);
		}
		if (d2_SelectedEntityUiFlags & 0x400) {
			lager = RegisterStatusText("contact_LAGER", (int) txt_TextEntries[TXT_CONTACT_LAGER], 0xe);
			transport = RegisterStatusText("contact_TRANSPORT", (int) txt_TextEntries[TXT_CONTACT_TRANSPORT], 0x15);
			meister = RegisterStatusText("ob_MEISTERBRIEF", (int) txt_TextEntries[TXT_MEISTERBRIEF], 0xc);
			personal = RegisterStatusText("ob_PERSONALBUCH", (int) txt_TextEntries[TXT_PERSONALBUCH], 0xc);
		}
		d2_OpenContactEinkaufPanel(e);
		if (sv_ClickedObjekt != 0) {
			if (sv_ClickedObjekt == prod) {
				d2_RunProduktionDialog(e);
			}
			else if (sv_ClickedObjekt == transport) {
				d2_OpenTransportPanel(e);
			}
			else if (sv_ClickedObjekt == personal) {
				d2_ShowPersonalbuch(e, "ob_PERSONALBUCH");
			}
			else if (sv_ClickedObjekt == lager) {
				d2_ShowLagerOptions(e, *(int*) (e + 0x5d));
			}
			else if (sv_ClickedObjekt == meister) {
				d2_OpenMeisterbriefDialog(e);
			}
		}
	}
}
