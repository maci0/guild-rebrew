#include "Develop/Units/d2.v1/d2_gui.h"
#include "Develop/Units/d3/d3_object.h"
extern int sv_ClickedObjekt;
extern int g_14ab0b8;
extern int g_14aadd8;
extern int g_14ab098;
extern char str_contact_FESTGEBEN[];
extern char str_contact_KAMPF[];
extern char str_contact_ANSCHWAERZEN[];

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
		x = RegisterStatusText(str_contact_FESTGEBEN, g_14ab0b8, 0x16);
		y = RegisterStatusText(str_contact_KAMPF, g_14aadd8, 0xc);
		z = RegisterStatusText(str_contact_ANSCHWAERZEN, g_14ab098, 0xc);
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
