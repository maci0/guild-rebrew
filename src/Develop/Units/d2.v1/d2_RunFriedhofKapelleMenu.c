/* clang-format off */
#include "Develop/Units/d2.v1/d2_gui.h"
/* clang-format on */
extern int d2_SelectedEntityUiFlags;
extern int g_14b5874;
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

extern char str_contact_PRODUKTION_FRIEDHOFSKAPELLE[];
extern char str_contact_TRANSPORT[];
extern char str_ob_MEISTERBRIEF[];
extern char str_ob_GEHILFENBUCH[];
extern char str_contact_LAGER[];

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
		d3_TriggerFriedhofChatScript(e);
		if (d2_SelectedEntityUiFlags & 0x200) {
			r1 = RegisterStatusText(str_contact_PRODUKTION_FRIEDHOFSKAPELLE, g_14b5874, 0x13);
			r2 = RegisterStatusText(str_contact_TRANSPORT, d2_ContactTransportTextId, 0x15);
			r3 = RegisterStatusText(str_ob_MEISTERBRIEF, d2_MeisterbriefTextId, 0xc);
			r4 = RegisterStatusText(str_ob_GEHILFENBUCH, d2_PersonalbuchTextId, 0xc);
			r5 = RegisterStatusText(str_contact_LAGER, d2_ContactLagerTextId, 0xe);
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
				d2_RunPersonalbuchDialog(e, str_ob_GEHILFENBUCH);
			}
			else if (sv_ClickedObjekt == r5) {
				d2_ShowLagerOptions(e, *(int*) (e + 0x5d));
			}
		}
	}
}
