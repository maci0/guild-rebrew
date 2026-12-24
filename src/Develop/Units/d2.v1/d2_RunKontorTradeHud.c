/* clang-format off */
#include "Develop/DieGildeAddOn/game/spiel.h"
#include "Develop/Units/d2.v1/d2_gui.h"
#include "Develop/Units/d3/d3_object.h"
/* clang-format on */

extern int sv_ClickedObjekt;
#include "Develop/Units/vfs/txt_text_ids.h"

int main_RunFrameLoop(void*, int);
int RegisterStatusText(char*, int, int);

/* ADDRESS: GOLDDETL 0x00583220 */
/* ADDRESS: GOLDDE 0x005950e0 */
void d2_RunKontorTradeHud(int a)
{
	int x;
	int y;

	d2_ClearStatusTextSlots();
	while (main_RunFrameLoop(d2_RunKontorTradeHud, 0x67fff) != 0) {
		x = RegisterStatusText("FERNEINKAUF", (int) txt_TextEntries[8090], 0x10);
		y = RegisterStatusText("VERKAUF", (int) txt_TextEntries[8098], 0x10);
		d3_UpdateBuildingInteriorState();
		if (sv_ClickedObjekt != 0) {
			if (sv_ClickedObjekt == x) {
				d2_OpenShopTradePanel((void*) a);
			}
			else if (sv_ClickedObjekt == y) {
				d2_OpenLagerTradeMode2((void*) a);
			}
		}
	}
}
