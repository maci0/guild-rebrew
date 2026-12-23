#include "Develop/Units/d2.v1/d2_gui.h"
#include "Develop/Units/d3/d3_object.h"
extern int sv_ClickedObjekt;
#include "Develop/Units/vfs/txt_text_ids.h"

int main_RunFrameLoop(void*, int);
int RegisterStatusText(char*, int, int);
void d2_RunTalenteDialog(int, int, int);

/* ADDRESS: GOLDDETL 0x00584830 */
/* ADDRESS: GOLDDE 0x005966f0 */
void d2_RunSocialActionsHud(int entity, int mode)
{
	int x;
	int y;
	int z;

	d2_ClearStatusTextSlots();
	while (main_RunFrameLoop(d2_RunSocialActionsHud, 0x67fff) != 0) {
		x = RegisterStatusText("contact_FESTGEBEN", (int) txt_TextEntries[5990], 0x16);
		y = RegisterStatusText("contact_KAMPF", (int) txt_TextEntries[5806], 0xc);
		z = RegisterStatusText("contact_ANSCHWAERZEN", (int) txt_TextEntries[5982], 0xc);
		if (sv_ClickedObjekt != 0) {
			if (sv_ClickedObjekt == x) {
				d2_ShowFestInvitation(entity, mode);
			}
			else if (sv_ClickedObjekt == y) {
				d2_RunTalenteDialog(entity, mode, 3);
			}
			else if (sv_ClickedObjekt == z) {
				d2_ShowAnschwaerzenDialog(entity);
				d3_EndCameraAndUiMode();
			}
		}
	}
}
