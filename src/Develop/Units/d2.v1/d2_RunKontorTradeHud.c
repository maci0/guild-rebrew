/* clang-format off */
#include "Develop/DieGildeAddOn/game/spiel.h"
#include "Develop/Units/d2.v1/d2_gui.h"
#include "Develop/Units/d3/d3_object.h"
/* clang-format on */

extern int sv_ClickedObjekt;
extern int g_14ad188;
extern int g_14ad1a8;
extern char str_FERNEINKAUF[];
extern char str_VERKAUF[];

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
		x = RegisterStatusText(str_FERNEINKAUF, g_14ad188, 0x10);
		y = RegisterStatusText(str_VERKAUF, g_14ad1a8, 0x10);
		d3_UpdateBuildingInteriorState();
		if (sv_ClickedObjekt != 0) {
			if (sv_ClickedObjekt == x) {
				d2_OpenShopTradePanel(a);
			}
			else if (sv_ClickedObjekt == y) {
				d2_OpenLagerTradeMode2(a);
			}
		}
	}
}
