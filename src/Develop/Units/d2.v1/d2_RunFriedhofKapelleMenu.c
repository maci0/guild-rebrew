/* clang-format off */
#include "Develop/Units/d2.v1/d2_gui.h"
/* clang-format on */
extern int d2_SelectedEntityUiFlags;
#include "Develop/Units/vfs/txt_text_ids.h"
/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/game/spiel.h"
extern void d2_RunFriedhofKapelleMenu(char* e);
/* clang-format on */

#ifdef REBREW_GOLD
#define VA_58FDC0 ((int) d2_RunFriedhofKapelleMenu)
#else
#define VA_58FDC0 ((int) d2_RunFriedhofKapelleMenu)
#endif

extern int sv_ClickedObjekt;

int main_RunFrameLoop(void*, int);
int RegisterStatusText(char*, int, int);
void he_DispatchEntityInteractReturn(char*);
unsigned int d2_RunProduktionDialog();
void d2_OpenTransportPanel(char*);
void d2_ShowLagerOptions(unsigned char* buildingRecord, int ownerEntityId);
void d2_OpenMeisterbriefDialog(char*);

/* ADDRESS: GOLD 0x00587820 */
/* ADDRESS: GOLDTL 0x0058fdc0 */
/* ADDRESS: GOLDDETL 0x00575a80 */
/* ADDRESS: GOLDDE 0x00587560 */
void d2_RunFriedhofKapelleMenu(char* e)
{
	int r1;
	int r2;
	int r3;
	int r4;
	int r5;

	r1 = 0;
	r2 = 0;
	r3 = 0;
	r4 = 0;
	r5 = 0;
	d2_ClearStatusTextSlots();
	while (main_RunFrameLoop((void*) d2_RunFriedhofKapelleMenu, 0x67fff) != 0) {
		((void (*)(char*)) d3_TriggerFriedhofChatScript)(e);
		if (d2_SelectedEntityUiFlags & 0x200) {
			r1 = RegisterStatusText("contact_PRODUKTION_FRIEDHOFSKAPELLE", (int) txt_TextEntries[16725], 0x13);
			r2 = RegisterStatusText("contact_TRANSPORT", (int) txt_TextEntries[TXT_CONTACT_TRANSPORT], 0x15);
			r3 = RegisterStatusText("ob_MEISTERBRIEF", (int) txt_TextEntries[TXT_MEISTERBRIEF], 0xc);
			r4 = RegisterStatusText("ob_GEHILFENBUCH", (int) txt_TextEntries[TXT_PERSONALBUCH], 0xc);
			r5 = RegisterStatusText("contact_LAGER", (int) txt_TextEntries[TXT_CONTACT_LAGER], 0xe);
			he_DispatchEntityInteractReturn(e);
		}
		if (sv_ClickedObjekt != 0) {
			if (sv_ClickedObjekt == r1) {
				d2_RunProduktionDialog(e);
			}
			else if (sv_ClickedObjekt == r2) {
				d2_OpenTransportPanel(e);
			}
			else if (sv_ClickedObjekt == r3) {
				d2_OpenMeisterbriefDialog(e);
			}
			else if (sv_ClickedObjekt == r4) {
				d2_RunPersonalbuchDialog(e, "ob_GEHILFENBUCH");
			}
			else if (sv_ClickedObjekt == r5) {
				d2_ShowLagerOptions(e, *(int*) (e + 0x5d));
			}
		}
	}
}
