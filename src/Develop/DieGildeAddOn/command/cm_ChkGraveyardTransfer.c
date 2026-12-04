// cm_ChkGraveyardTransfer — set b header; r=gv_MoveSlotEntry(a+0x10); if(b&&!r) b[0]=1.

#include "Develop/DieGildeAddOn/game/game_data.h"

/* ADDRESS: GOLDDE 0x004bb230 */
void __cdecl cm_ChkGraveyardTransfer(char* a, char* b)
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

