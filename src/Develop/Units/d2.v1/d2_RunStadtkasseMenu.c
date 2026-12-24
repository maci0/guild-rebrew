/* clang-format off */
#include "Develop/DieGildeAddOn/game/entity_record.h"
#include "Develop/Units/d2.v1/d2_gui.h"
/* clang-format on */

extern int sv_ClickedObjekt;
/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_player.h"
#include "Develop/Units/d2.v1/client_dialog_helpers.h"
/* clang-format on */
#include "Develop/Units/vfs/txt_text_ids.h"

int RegisterStatusText(char*, int, int);

/* ADDRESS: GOLDDETL 0x0058dc30 */
/* ADDRESS: GOLDDE 0x0059fca0 */
void d2_RunStadtkasseMenu(int building)
{
	int x;

	d2_ClearStatusTextSlots();
	while (main_RunFrameLoop(d2_RunStadtkasseMenu, 0x67fff) != 0) {
		if (((char*) &((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[gm_LocalPlayerSlot])[0x166] != 0) {
			x = RegisterStatusText("ob_STADTKASSE", (int) txt_TextEntries[6670], 0x16);
		}
		else {
			x = 0;
		}
		if (sv_ClickedObjekt != 0 && sv_ClickedObjekt == x) {
			d2_ShowGildenkasseDialog((char*) building);
		}
	}
}
