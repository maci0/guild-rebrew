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
void d2_ShowHandelSearch(char*, int);
void d2_OpenMeisterbriefDialog(char*);

/* ADDRESS: GOLD 0x00595fb0 */
/* ADDRESS: GOLDTL 0x0059f190 */
/* ADDRESS: GOLDDETL 0x00584010 */
/* ADDRESS: GOLDDE 0x00595ed0 */
void d2_RunParfumerieProductionMenu(char* building, int searchArg)
{
	int prod;
	int sammeln;
	int lager;
	int transport;
	int meister;
	int personal;

	lager = 0;
	transport = 0;
	prod = 0;
	meister = 0;
	sammeln = 0;
	personal = 0;
	d2_ClearStatusTextSlots();
	while (main_RunFrameLoop((void*) d2_RunParfumerieProductionMenu, 0x67fff) != 0) {
		if (d2_SelectedEntityUiFlags & 0x200) {
			sammeln = RegisterStatusText("contact_SAMMELN", (int) txt_TextEntries[6141], 0x16);
			prod = RegisterStatusText("contact_PRODUKTION_PARFUMERIE", (int) txt_TextEntries[8118], 0x13);
		}
		if (d2_SelectedEntityUiFlags & 0x400) {
			lager = RegisterStatusText("contact_LAGER", (int) txt_TextEntries[TXT_CONTACT_LAGER], 0xe);
			transport = RegisterStatusText("contact_TRANSPORT", (int) txt_TextEntries[TXT_CONTACT_TRANSPORT], 0x15);
			meister = RegisterStatusText("ob_MEISTERBRIEF", (int) txt_TextEntries[TXT_MEISTERBRIEF], 0x16);
			personal = RegisterStatusText("ob_PERSONALBUCH", (int) txt_TextEntries[TXT_PERSONALBUCH], 0xc);
		}
		d2_OpenContactEinkaufPanel(building);
		if (sv_ClickedObjekt != 0) {
			if (sv_ClickedObjekt == prod) {
				d2_RunProduktionDialog(building);
			}
			else if (sv_ClickedObjekt == transport) {
				d2_OpenTransportPanel(building);
			}
			else if (sv_ClickedObjekt == personal) {
				d2_ShowPersonalbuch(building, "ob_PERSONALBUCH");
			}
			else if (sv_ClickedObjekt == lager) {
				d2_ShowLagerOptions(building, *(int*) (building + 0x5d));
			}
			else if (sv_ClickedObjekt == sammeln) {
				d2_ShowHandelSearch(building, searchArg);
			}
			else if (sv_ClickedObjekt == meister) {
				d2_OpenMeisterbriefDialog(building);
			}
		}
	}
}

/* ADDRESS: GOLD 0x00596200 */
/* ADDRESS: GOLDTL 0x0059f3e0 */
/* ADDRESS: GOLDDETL 0x00584260 */
/* ADDRESS: GOLDDE 0x00596120 */
void d2_RunMixingProductionMenu(char* e, int a2)
{
	int prod;
	int sammeln;
	int lager;
	int transport;
	int meister;
	int personal;

	meister = 0;
	lager = 0;
	transport = 0;
	prod = 0;
	sammeln = 0;
	personal = 0;
	d2_ClearStatusTextSlots();
	while (main_RunFrameLoop((void*) d2_RunMixingProductionMenu, 0x67fff) != 0) {
		if (d2_SelectedEntityUiFlags & 0x200) {
			sammeln = RegisterStatusText("contact_SAMMELN", (int) txt_TextEntries[6141], 0x16);
			prod = RegisterStatusText("contact_PRODUKTION_MISCHEN", (int) txt_TextEntries[8116], 0x13);
		}
		if (d2_SelectedEntityUiFlags & 0x400) {
			meister = RegisterStatusText("ob_MEISTERBRIEF", (int) txt_TextEntries[TXT_MEISTERBRIEF], 0x16);
			personal = RegisterStatusText("ob_PERSONALBUCH", (int) txt_TextEntries[TXT_PERSONALBUCH], 0xc);
			lager = RegisterStatusText("contact_LAGER", (int) txt_TextEntries[TXT_CONTACT_LAGER], 0xe);
			transport = RegisterStatusText("contact_TRANSPORT", (int) txt_TextEntries[TXT_CONTACT_TRANSPORT], 0x15);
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
			else if (sv_ClickedObjekt == sammeln) {
				d2_ShowHandelSearch(e, a2);
			}
			else if (sv_ClickedObjekt == meister) {
				d2_OpenMeisterbriefDialog(e);
			}
		}
	}
}
