extern int d2_SelectedEntityUiFlags;
extern int sv_ClickedObjekt;
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d2.v1/d2_gui.h"
extern int g_14ad118;
extern int g_14ad160;
extern int g_14ad140;
extern int g_14a5554;

int main_RunFrameLoop(void*, int);
int RegisterStatusText(char*, int, int);
void d2_ShowLagerOptions(unsigned char* buildingRecord, int ownerEntityId);
void d2_RunEquipmentDialog(int);
void d2_OpenTransportPanel(int);

/* ADDRESS: GOLDDETL 0x005948a0 */
/* ADDRESS: GOLDDE 0x005a6920 */
void d2_RunRazziaWacheMenu(int building)
{
	int a;
	int b;
	int c;
	int d;
	int e;
	int f;

	a = 0;
	b = 0;
	c = 0;
	f = 0;
	d = 0;
	e = 0;
	d2_ClearStatusTextSlots();
	if (main_RunFrameLoop((void*) d2_RunRazziaWacheMenu, 0x67fff) != 0) {
		do {
			if (d2_SelectedEntityUiFlags & 0x200) {
				a = RegisterStatusText("contact_LAGER", d2_ContactLagerTextId, 0xe);
				b = RegisterStatusText("contact_AUSRUESTEN", g_14ad118, 0xd);
				c = RegisterStatusText("contact_RAZZIA", g_14ad160, 0x16);
				d = RegisterStatusText("contact_GEBAEUDE_AUSSPIONIEREN", g_14ad140, 0x17);
				e = RegisterStatusText("ub_INFORMATIONSPERGAMENT", g_14a5554, 0xc);
				f = RegisterStatusText("contact_TRANSPORT", d2_ContactTransportTextId, 0x15);
			}
			if (sv_ClickedObjekt != 0 && (d2_SelectedEntityUiFlags & 0x200)) {
				if (sv_ClickedObjekt == a) {
					d2_ShowLagerOptions(building, *(int*) (sv_SelectedBuilding + 0x14));
				}
				else if (sv_ClickedObjekt == b) {
					d2_RunEquipmentDialog(building);
				}
				else if (sv_ClickedObjekt == c) {
					d2_OpenRazziaDialog(building);
				}
				else if (sv_ClickedObjekt == d) {
					d2_StartThievesGuildSpyPicker(building);
				}
				else if (sv_ClickedObjekt == e) {
					d2_RunDiebesgildeInfoDialog(building);
				}
				else if (sv_ClickedObjekt == f) {
					d2_OpenTransportPanel(building);
				}
			}
		} while (main_RunFrameLoop((void*) d2_RunRazziaWacheMenu, 0x67fff) != 0);
	}
}
