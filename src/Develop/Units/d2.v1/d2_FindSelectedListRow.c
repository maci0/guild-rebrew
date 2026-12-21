#include "Develop/DieGildeAddOn/game/game_data.h"

/* SIZE 0x1c */
typedef struct {
	int id;
	int pad[6];
} Slot;

/* ADDRESS: GOLDDETL 0x0058a690 */
/* ADDRESS: GOLDDE 0x0059c6b0 */
int d2_FindSelectedListRow(Slot* tbl)
{
	int i;

	if (io_LeftButtonPressed != 0) {
		for (i = 0; i < 16; i++) {
			if (tbl[i].id != -1 && d2_CurrentElementId == tbl[i].id) {
				return i;
			}
		}
	}
	return -1;
}
