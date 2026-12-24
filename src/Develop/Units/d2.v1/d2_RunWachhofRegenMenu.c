/* clang-format off */
#include "Develop/Units/d2.v1/d2_gui.h"
/* clang-format on */
extern int d2_SelectedEntityUiFlags;
extern int sv_ClickedObjekt;
/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */
#include "Develop/Units/vfs/txt_text_ids.h"

int main_RunFrameLoop(void*, int);
int RegisterStatusText(char*, int, int);
void d2_RunWorkerTrainingDialog(unsigned char* obj);

/* ADDRESS: GOLDDETL 0x00594a10 */
/* ADDRESS: GOLDDE 0x005a6a90 */
void d2_RunWachhofRegenMenu(int building)
{
	int x;
	int y;
	int z;

	x = 0;
	y = 0;
	z = 0;
	d2_ClearStatusTextSlots();
	while (main_RunFrameLoop(d2_RunWachhofRegenMenu, 0x67fff) != 0) {
		if (d2_SelectedEntityUiFlags & 0x200) {
			x = RegisterStatusText("ob_ZIELSCHEIBE", (int) txt_TextEntries[6723], 0xc);
			y = RegisterStatusText("contact_NACHT", (int) txt_TextEntries[6724], 0xc);
			z = RegisterStatusText("contact_REGENERATION", (int) txt_TextEntries[8082], 0x17);
		}
		if ((d2_SelectedEntityUiFlags & 0x200) && sv_ClickedObjekt != 0 &&
			(sv_ClickedObjekt == x || sv_ClickedObjekt == y || sv_ClickedObjekt == z)) {
			d2_RunWorkerTrainingDialog((unsigned char*) building);
		}
	}
}
