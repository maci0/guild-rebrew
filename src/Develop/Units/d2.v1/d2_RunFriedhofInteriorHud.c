#include "Develop/Units/d2.v1/d2_gui.h"
extern int d2_SelectedEntityUiFlags;
extern int sv_ClickedObjekt;
extern int g_14b57fc;
extern int g_14b55f0;
extern char str_contact_GEHILFEN_VERBESSERN[];
extern char str_contact_NEBEL_DES_GRAUENS[];

int main_RunFrameLoop(void*, int);
int RegisterStatusText(char*, int, int);
#include "Develop/DieGildeAddOn/game/spiel.h"

/* ADDRESS: GOLDDETL 0x00575ff0 */
/* ADDRESS: GOLDDE 0x00587ad0 */
void d2_RunFriedhofInteriorHud(int a)
{
	int x;
	int y;

	x = 0;
	y = 0;
	d2_ClearStatusTextSlots();
	while (main_RunFrameLoop(d2_RunFriedhofInteriorHud, 0x67fff) != 0) {
		if (d2_SelectedEntityUiFlags & 0x200) {
			x = RegisterStatusText(str_contact_GEHILFEN_VERBESSERN, g_14b57fc, 0x28);
			y = RegisterStatusText(str_contact_NEBEL_DES_GRAUENS, g_14b55f0, 0x13);
		}
		if (sv_ClickedObjekt != 0) {
			if (sv_ClickedObjekt == x) {
				d2_RunFriedhofUpgradeWorkerDialog(a);
			}
			else if (sv_ClickedObjekt == y) {
				d2_OpenFriedhofFogDialog(a);
			}
		}
	}
}
