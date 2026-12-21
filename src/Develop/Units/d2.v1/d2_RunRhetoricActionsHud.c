/* clang-format off */
#include "Develop/DieGildeAddOn/game/spiel.h"
#include "Develop/Units/d2.v1/d2_gui.h"
#include "Develop/Units/d3/d3_object.h"
/* clang-format on */

extern int sv_ClickedObjekt;
extern int gm_AllEntitiesControllable;
extern char io_LastKeyScancode;
extern int g_14ab07c;
extern int g_14ab750;
extern int g_14aadd8;
extern char str_contact_DROHBRIEF[];
extern char str_contact_PAMPHLET[];
extern char str_contact_RHETORIK[];

int main_RunFrameLoop(void*, int);
int RegisterStatusText(char*, int, int);
void d2_RunTalenteDialog(int, int, int);

/* ADDRESS: GOLDDETL 0x00584730 */
/* ADDRESS: GOLDDE 0x005965f0 */
void d2_RunRhetoricActionsHud(int entity, int mode)
{
	int x;
	int y;
	int z;

	d2_ClearStatusTextSlots();
	while (main_RunFrameLoop(d2_RunRhetoricActionsHud, 0x67fff) != 0) {
		x = RegisterStatusText(str_contact_DROHBRIEF, g_14ab07c, 0xc);
		y = RegisterStatusText(str_contact_PAMPHLET, g_14ab750, 0xc);
		z = RegisterStatusText(str_contact_RHETORIK, g_14aadd8, 0xc);
		if (gm_AllEntitiesControllable != 0) {
			if (io_LastKeyScancode == 0x19) {
				d2_OpenDuelTargetPicker(entity);
			}
			if (io_LastKeyScancode == 0x20) {
				d2_OpenStraftatAccusePicker(entity);
			}
		}
		if (sv_ClickedObjekt != 0) {
			if (sv_ClickedObjekt == x) {
				d2_OpenStraftatAccusePicker(entity);
				d3_EndCameraAndUiMode();
			}
			else if (sv_ClickedObjekt == y) {
				d2_OpenDuelTargetPicker(entity);
			}
			else if (sv_ClickedObjekt == z) {
				d2_RunTalenteDialog(entity, mode, 4);
			}
		}
	}
}
