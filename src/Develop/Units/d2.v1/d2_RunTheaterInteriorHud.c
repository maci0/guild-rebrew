#include "Develop/Units/d2.v1/d2_gui.h"
extern int d2_SelectedEntityUiFlags;
extern int sv_ClickedObjekt;
#include "Develop/Units/vfs/txt_text_ids.h"

int main_RunFrameLoop(void*, int);
int RegisterStatusText(char*, int, int);
void d2_ShowBlutracheDialog(char*);

/* ADDRESS: GOLDDETL 0x005c7c10 */
/* ADDRESS: GOLDDE 0x005d9b90 */
void d2_RunTheaterInteriorHud(int a)
{
	int x;
	int y;

	x = 0;
	d2_ClearStatusTextSlots();
	while (main_RunFrameLoop(d2_RunTheaterInteriorHud, 0x67fff) != 0) {
		if (d2_SelectedEntityUiFlags & 0x200) {
			x = RegisterStatusText("contact_THEATERSTUECK", (int) txt_TextEntries[16883], 0x16);
		}
		y = RegisterStatusText("contact_KARTENSPIEL", (int) txt_TextEntries[16951], 0x16);
		if (sv_ClickedObjekt != 0) {
			if (sv_ClickedObjekt == x) {
				d2_ShowBlutracheDialog((char*) a);
			}
			else if (sv_ClickedObjekt == y) {
				d2_RunCardGameDialog();
			}
		}
	}
}
