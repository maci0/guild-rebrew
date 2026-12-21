/* cm_ChkGraveyardTransfer -- set b header; r=gv_MoveSlotEntry(a+0x10); if(b&&!r) b[0]=1. */

#include "Develop/DieGildeAddOn/game/game_data.h"

/* ADDRESS: GOLD 0x004cced0 */
/* ADDRESS: GOLDTL 0x004cda50 */
/* ADDRESS: GOLDDETL 0x004bb230 */
/* ADDRESS: GOLDDE 0x004cced0 */
void cm_ChkGraveyardTransfer(char* a, char* b)
{
	int r;
	if (b != 0) {
		b[0] = 2;
		b[1] = 0;
		*(int*) (b + 6) = 0;
	}
	r = gv_MoveSlotEntry(a + 0x10);
	if (b != 0 && r == 0) {
		b[0] = 1;
	}
}
