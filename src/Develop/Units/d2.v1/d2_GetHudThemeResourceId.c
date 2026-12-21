/* clang-format off */
#include "Develop/DieGildeAddOn/game/gm_slot_table_kind.h"
/* clang-format on */

extern char io_OptPanelMode;

extern GM_SLOT_TABLE_KIND gm_SlotTableKindView[768];

/* clang-format off */
#include "Develop/DieGildeAddOn/game/spiel.h"
/* clang-format on */

/* ADDRESS: GOLDDETL 0x005102b0 */
/* ADDRESS: GOLDDE 0x00522040 */
int d2_GetHudThemeResourceId(void)
{
	int r;
	int i;
	int k;

	r = 0x534;
	if (io_OptPanelMode == 0) {
		for (i = 0; i < 768; i++) {
			if (gm_SlotTableKindView[i].kind == 6 || gm_SlotTableKindView[i].kind == 7) {
				break;
			}
		}
		k = gm_MapEntityStatRange(gm_SlotTableKindView[i].b);
		if (k == 1 || k == 2 || k == 10) {
			r = 0x534;
		}
		else if (k == 3 || k == 4) {
			r = 0x538;
		}
		else if (k == 11 || k == 12 || k == 6) {
			r = 0x53c;
		}
		else if (k == 5 || k == 7 || k == 8 || k == 9) {
			r = 0x540;
		}
	}
	else if (io_OptPanelMode == 1) {
		r = 0x534;
	}
	else if (io_OptPanelMode == 2) {
		r = 0x538;
	}
	else if (io_OptPanelMode == 3) {
		r = 0x53c;
	}
	else if (io_OptPanelMode == 4) {
		r = 0x540;
	}
	return r;
}
