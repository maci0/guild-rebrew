/* clang-format off */
#include "Develop/Units/d2.v1/d2_gui.h"
/* clang-format on */
extern int d2_SelectedEntityUiFlags;
extern int g_14ad270;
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

/* ADDRESS: GOLDDETL 0x005843f0 */
/* ADDRESS: GOLDDE 0x005962b0 */
void d2_RunSteinmetzMenu(char* e)
{
	int prod;
	int lager;
	int transport;
	int meister;
	int personal;

	lager = 0;
	transport = 0;
	prod = 0;
	meister = 0;
	personal = 0;
	d2_ClearStatusTextSlots();
	while (main_RunFrameLoop((void*) d2_RunSteinmetzMenu, 0x67fff) != 0) {
		d2_OpenContactEinkaufPanel(e);
		if (d2_SelectedEntityUiFlags & 0x200) {
			prod = RegisterStatusText("contact_PRODUKTION_STEINMETZ", g_14ad270, 0x13);
		}
		if (d2_SelectedEntityUiFlags & 0x400) {
			meister = RegisterStatusText("ob_MEISTERBRIEF", d2_MeisterbriefTextId, 0x16);
			lager = RegisterStatusText("contact_LAGER", d2_ContactLagerTextId, 0xe);
			transport = RegisterStatusText("contact_TRANSPORT", d2_ContactTransportTextId, 0x15);
			personal = RegisterStatusText("ob_PERSONALBUCH", d2_PersonalbuchTextId, 0xc);
		}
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
