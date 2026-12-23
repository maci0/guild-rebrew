/* clang-format off */
#include "Develop/Units/d2.v1/d2_gui.h"
/* clang-format on */
extern int d2_SelectedEntityUiFlags;
extern int g_14ad1d8;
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

/* ADDRESS: GOLDDETL 0x00591640 */
/* ADDRESS: GOLDDE 0x005a36c0 */
void d2_RunSchreibstubeMenu(char* e)
{
	int meister;
	int lager;
	int prod;
	int personal;
	int transport;

	meister = 0;
	lager = 0;
	prod = 0;
	personal = 0;
	transport = 0;
	d2_ClearStatusTextSlots();
	while (main_RunFrameLoop((void*) d2_RunSchreibstubeMenu, 0x67fff) != 0) {
		d2_OpenContactEinkaufPanel(e);
		if (d2_SelectedEntityUiFlags & 0x200) {
			prod = RegisterStatusText("contact_PRODUKTION_SCHREIBEN", g_14ad1d8, 0x13);
			lager = RegisterStatusText("contact_LAGER", d2_ContactLagerTextId, 0xe);
			transport = RegisterStatusText("contact_TRANSPORT", d2_ContactTransportTextId, 0x15);
			personal = RegisterStatusText("ob_PERSONALBUCH", d2_PersonalbuchTextId, 0xc);
			meister = RegisterStatusText("ob_MEISTERBRIEF", d2_MeisterbriefTextId, 0xc);
		}
		if (sv_ClickedObjekt != 0 && (d2_SelectedEntityUiFlags & 0x200)) {
			if (sv_ClickedObjekt == personal) {
				d2_ShowPersonalbuch(e, "ob_PERSONALBUCH");
			}
			else if (sv_ClickedObjekt == lager) {
				d2_ShowLagerOptions(e, *(int*) (e + 0x5d));
			}
			else if (sv_ClickedObjekt == prod) {
				d2_RunProduktionDialog(e);
			}
			else if (sv_ClickedObjekt == transport) {
				d2_OpenTransportPanel(e);
			}
			else if (sv_ClickedObjekt == meister) {
				d2_OpenMeisterbriefDialog(e);
			}
		}
	}
}
