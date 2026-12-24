#include "Develop/Units/d2.v1/d2_gui.h"
#include "Develop/Units/vfs/txt_text_ids.h"
extern char sv_ClickedObjekt[];
extern int RegisterStatusText(char* name, int a, int b);
extern int main_RunFrameLoop(int handler_fn, int flags);
#include "Develop/DieGildeAddOn/game/game_data.h"

#define SOUND_FLAG (*(unsigned char*) (gm_EntitySlotTable + 0x1b1 + gm_LocalPlayerSlot * 0x21c))

/* ADDRESS: GOLDTL 0x005ad260 */
/* ADDRESS: GOLDDETL 0x00591d70 */
/* ADDRESS: GOLDDE 0x005a3df0 */
void d2_RunKerkermeisterMenu(char* obj)
{
	int handle;
	int wait;

	handle = 0;
	d2_ClearStatusTextSlots();
	wait = SOUND_FLAG > 0 ? 0x677ff : 0x67fff;
	if (main_RunFrameLoop((int) d2_RunKerkermeisterMenu, wait) == 0) {
		return;
	}
	do {
		if (SOUND_FLAG > 0) {
			handle = RegisterStatusText("contact_BESTECHEN", (int) txt_TextEntries[6576], 0x10);
		}
		if (SOUND_FLAG > 0 && *(int*) &sv_ClickedObjekt != 0 && *(unsigned short*) (obj + 0x27) != 0xffff &&
			*(int*) &sv_ClickedObjekt == handle) {
			d2_RunKerkermeisterBribeDialog(obj);
		}
		wait = SOUND_FLAG > 0 ? 0x677ff : 0x67fff;
	} while (main_RunFrameLoop((int) d2_RunKerkermeisterMenu, wait) != 0);
}
