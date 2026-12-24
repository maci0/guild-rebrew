/* clang-format off */
#include "Develop/Units/d2.v1/d2_gui.h"
/* clang-format on */
extern int sv_ClickedObjekt;
/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_player.h"
#include "Develop/DieGildeAddOn/game/entity_record.h"
/* clang-format on */
#include "Develop/Units/vfs/txt_text_ids.h"

int main_RunFrameLoop(void*, int);
int RegisterStatusText(char*, int, int);
int amt_CanUpgradeBuildingTier2(char*);
void d2_StartZunftLevel2Action(int);

/* ADDRESS: GOLD 0x5a1a20 */
/* ADDRESS: GOLDDETL 0x0058f850 */
/* ADDRESS: GOLD 0x005a1a20 */
/* ADDRESS: GOLDDE 0x005a18d0 */
void d2_RunZunftLevel2Menu(int a)
{
	int x;

	x = 0;
	d2_ClearStatusTextSlots();
	while (main_RunFrameLoop(d2_RunZunftLevel2Menu, 0x67fff) != 0) {
		if (amt_CanUpgradeBuildingTier2(((char*) &((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[gm_LocalPlayerSlot])) !=
			0) {
			x = RegisterStatusText("contact_ZUNFTLEVEL2", (int) txt_TextEntries[5725], 0x16);
		}
		if (sv_ClickedObjekt != 0 && sv_ClickedObjekt == x) {
			d2_StartZunftLevel2Action(a);
		}
	}
}
