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
void d2_ShowLagerOptions(unsigned char* buildingRecord, int ownerEntityId);
unsigned int d2_RunProduktionDialog();
void d2_OpenTransportPanel(char*);
void d2_ShowPersonalbuch(char*, char*);
void d2_OpenMeisterbriefDialog(char*);

/* ADDRESS: GOLDDETL 0x005832b0 */
/* ADDRESS: GOLDDE 0x00595170 */
void d2_RunTutorialSchmiedeHud(char* e)
{
	int lager;
	int prod;
	int transport;
	int meister;
	int personal;

	lager = 0;
	prod = 0;
	transport = 0;
	meister = 0;
	personal = 0;
	d2_ClearStatusTextSlots();
	while (main_RunFrameLoop((void*) d2_RunTutorialSchmiedeHud, 0x67fff) != 0) {
		if (d2_SelectedEntityUiFlags & 0x200) {
			if (d2_IsTutorialActionAllowed(0x20) == 1) {
				prod = RegisterStatusText("contact_PRODUKTION_SCHMIEDEN", (int) txt_TextEntries[8146], 0x13);
			}
			else {
				prod = 0;
			}
			if (d2_IsTutorialActionAllowed(0x80) == 1) {
				meister = RegisterStatusText("ob_MEISTERBRIEF", (int) txt_TextEntries[TXT_MEISTERBRIEF], 0x16);
			}
			else {
				meister = 0;
			}
		}
		if (d2_SelectedEntityUiFlags & 0x400) {
			if (d2_IsTutorialActionAllowed(0x10) == 1) {
				lager = RegisterStatusText("contact_LAGER", (int) txt_TextEntries[TXT_CONTACT_LAGER], 0xe);
			}
			else {
				lager = 0;
			}
			if (d2_IsTutorialActionAllowed(0x100) == 1) {
				transport = RegisterStatusText("contact_TRANSPORT", (int) txt_TextEntries[TXT_CONTACT_TRANSPORT], 0x15);
			}
			else {
				transport = 0;
			}
			if (d2_IsTutorialActionAllowed(0x40) == 1) {
				personal = RegisterStatusText("ob_PERSONALBUCH", (int) txt_TextEntries[TXT_PERSONALBUCH], 0xc);
			}
			else {
				personal = 0;
			}
		}
		if (sv_ClickedObjekt != 0) {
			if (sv_ClickedObjekt == lager) {
				d2_ShowLagerOptions(e, *(int*) (e + 0x5d));
			}
			else if (sv_ClickedObjekt == prod) {
				d2_RunProduktionDialog(e);
			}
			else if (sv_ClickedObjekt == transport) {
				d2_OpenTransportPanel(e);
			}
			else if (sv_ClickedObjekt == personal) {
				d2_ShowPersonalbuch(e, "ob_PERSONALBUCH");
			}
			else if (sv_ClickedObjekt == meister) {
				d2_OpenMeisterbriefDialog(e);
			}
		}
		d2_OpenContactEinkaufPanel(e);
	}
	d2_ClearStatusTextSlots();
}
