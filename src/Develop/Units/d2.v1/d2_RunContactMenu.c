/* clang-format off */
#include "Develop/Units/d2.v1/d2_gui.h"
/* clang-format on */
#include "Develop/Units/vfs/txt_text_ids.h"
extern int sv_ClickedObjekt, d2_SelectedEntityUiFlags;
int main_RunFrameLoop(void (*)(void*), int);
int RegisterStatusText(char*, int, int);
void d2_RunEhrerbietungDialog(void*);
/* ADDRESS: GOLDTL 0x005e6840 */
/* ADDRESS: GOLDDETL 0x005c7b00 */
/* ADDRESS: GOLDDE 0x005d9a80 */
/* ADDRESS: GOLD 0x005d9bd0 */
void d2_RunContactMenu(void* a)
{
	int x = 0, y = 0;
	d2_ClearStatusTextSlots();
	while (main_RunFrameLoop(d2_RunContactMenu, 0x67fff)) {
		if (d2_SelectedEntityUiFlags & 0x200) {
			x = RegisterStatusText("contact_BLUTRACHE", (int) txt_TextEntries[16817], 0x16);
			y = RegisterStatusText("contact_EHRERBIETUNG", (int) txt_TextEntries[16902], 0x16);
		}
		if (sv_ClickedObjekt) {
			if (sv_ClickedObjekt == x) {
				d2_RunZigeunerBlutracheDialog(a);
			}
			else if (sv_ClickedObjekt == y) {
				d2_RunEhrerbietungDialog(a);
			}
		}
	}
}
