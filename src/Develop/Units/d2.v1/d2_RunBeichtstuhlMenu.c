/* clang-format off */
#include "Develop/Units/d2.v1/d2_gui.h"
/* clang-format on */

extern int sv_ClickedObjekt;
extern int d2_SelectedEntityUiFlags;
#include "Develop/Units/vfs/txt_text_ids.h"

int main_RunFrameLoop(void*, int);
int RegisterStatusText(char*, int, int);

/* ADDRESS: GOLDDETL 0x00590d60 */
/* ADDRESS: GOLDDE 0x005a2de0 */
void d2_RunBeichtstuhlMenu(int building)
{
	int x;

	x = 0;
	d2_ClearStatusTextSlots();
	while (main_RunFrameLoop(d2_RunBeichtstuhlMenu, 0x67fff) != 0) {
		if (!(d2_SelectedEntityUiFlags & 0x200)) {
			x = RegisterStatusText("contact_BEICHTE", (int) txt_TextEntries[6526], 0x16);
		}
		if (sv_ClickedObjekt != 0 && !(d2_SelectedEntityUiFlags & 0x200) && sv_ClickedObjekt == x) {
			d2_OpenBeichteDialog((unsigned char*) building);
		}
	}
}
