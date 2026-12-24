/* clang-format off */
#include "Develop/Units/d2.v1/d2_gui.h"
/* clang-format on */

extern int sv_ClickedObjekt;
#include "Develop/Units/vfs/txt_text_ids.h"

int main_RunFrameLoop(void*, int);
int RegisterStatusText(char*, int, int);

/* ADDRESS: GOLD 0x005d9c70 */
/* ADDRESS: GOLDDETL 0x005c7ba0 */
/* ADDRESS: GOLDDE 0x005d9b20 */
void d2_RunFortuneTellerHud(int a)
{
	int x;

	d2_ClearStatusTextSlots();
	while (main_RunFrameLoop(d2_RunFortuneTellerHud, 0x67fff) != 0) {
		x = RegisterStatusText("contact_FLUCH_WIRKEN", (int) txt_TextEntries[16832], 0x16);
		if (sv_ClickedObjekt != 0 && sv_ClickedObjekt == x) {
			d2_RunBlutracheDialog((char*) a);
		}
	}
}
