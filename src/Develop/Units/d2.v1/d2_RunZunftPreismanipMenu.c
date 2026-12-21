/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d2.v1/d2_gui.h"
/* clang-format on */
extern int sv_ClickedObjekt;
/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_player.h"
#include "Develop/DieGildeAddOn/game/entity_record.h"
/* clang-format on */
extern int g_14aac24;
extern char str_contact_ZUNFTLEVEL1[];

int main_RunFrameLoop(void*, int);
int RegisterStatusText(char*, int, int);

/* ADDRESS: GOLD 0x5a1bb0 */
/* ADDRESS: GOLDDETL 0x0058f9e0 */
/* ADDRESS: GOLD 0x005a1bb0 */
/* ADDRESS: GOLDDE 0x005a1a60 */
void d2_RunZunftPreismanipMenu(int a)
{
	int x;

	x = 0;
	d2_ClearStatusTextSlots();
	while (main_RunFrameLoop(d2_RunZunftPreismanipMenu, 0x67fff) != 0) {
		if (gm_CheckZunftPreismanipulation(((char*) &((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[gm_LocalPlayerSlot])) !=
			0) {
			x = RegisterStatusText(str_contact_ZUNFTLEVEL1, g_14aac24, 0x16);
		}
		if (sv_ClickedObjekt != 0 && sv_ClickedObjekt == x) {
			d2_RunZunftPreismanipulationDialog(a);
		}
	}
}
