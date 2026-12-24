extern int d2_SelectedEntityUiFlags;
extern int sv_ClickedObjekt;
#include "Develop/Units/vfs/txt_text_ids.h"
/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d2.v1/d2_gui.h"
/* clang-format on */

int main_RunFrameLoop(void*, int);
int RegisterStatusText(char*, int, int);
void d2_ShowLagerOptions(unsigned char* buildingRecord, int ownerEntityId);
unsigned int d2_RunProduktionDialog();
void d2_OpenTransportPanel(char*);
void d2_ShowPersonalbuch(char*, char*);
void d2_OpenMeisterbriefDialog(char*);
void d2_ShowHandelSearch(char*, int);

/* ADDRESS: GOLDDETL 0x005c64b0 */
/* ADDRESS: GOLDDE 0x005d8420 */
void d2_RunSchneiderMenu(char* obj, int arg)
{
	int info;
	int trade;
	int build;
	int stats;
	int family;
	int title;
	int diary;

	info = 0;
	stats = 0;
	family = 0;
	title = 0;
	diary = 0;
	trade = 0;
	build = 0;
	d2_ClearStatusTextSlots();
	while (main_RunFrameLoop(d2_RunSchneiderMenu, 0x67fff)) {
		if (d2_SelectedEntityUiFlags & 0x200) {
			info = RegisterStatusText("contact_PRODUKTION_SCHNEIDER", (int) txt_TextEntries[16945], 0x13);
			trade = RegisterStatusText("contact_ROHSTOFFE_SUCHEN_SCHNEIDER", (int) txt_TextEntries[6141], 0x16);
			build = RegisterStatusText("contact_PLAUSCH", (int) txt_TextEntries[16934], 0xc);
		}
		if (d2_SelectedEntityUiFlags & 0x400) {
			stats = RegisterStatusText("contact_LAGER", (int) txt_TextEntries[TXT_CONTACT_LAGER], 0xe);
			family = RegisterStatusText("contact_TRANSPORT", (int) txt_TextEntries[TXT_CONTACT_TRANSPORT], 0x15);
			title = RegisterStatusText("ob_PERSONALBUCH", (int) txt_TextEntries[TXT_PERSONALBUCH], 0xc);
			diary = RegisterStatusText("ob_MEISTERBRIEF", (int) txt_TextEntries[TXT_MEISTERBRIEF], 0x16);
		}
		if (sv_ClickedObjekt) {
			if (sv_ClickedObjekt == stats) {
				d2_ShowLagerOptions(obj, *(int*) (obj + 0x5d));
			}
			else if (sv_ClickedObjekt == info) {
				d2_RunProduktionDialog(obj);
			}
			else if (sv_ClickedObjekt == family) {
				d2_OpenTransportPanel(obj);
			}
			else if (sv_ClickedObjekt == title) {
				d2_ShowPersonalbuch(obj, "ob_PERSONALBUCH");
			}
			else if (sv_ClickedObjekt == diary) {
				d2_OpenMeisterbriefDialog(obj);
			}
			else if (sv_ClickedObjekt == trade) {
				d2_ShowHandelSearch(obj, arg);
			}
			else if (sv_ClickedObjekt == build) {
				((void (*)(char*, int)) d2_SelectPlauschTarget)(obj, arg);
			}
		}
		d2_OpenContactEinkaufPanel(obj);
	}
	d2_ClearStatusTextSlots();
}
