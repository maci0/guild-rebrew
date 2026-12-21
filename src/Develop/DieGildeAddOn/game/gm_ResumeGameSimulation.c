#include "Develop/DieGildeAddOn/game/game_data.h"

/* gm_ResumeGameSimulation -- tb_SetCallbackPaused(0x5315f0, 0); for table: if(n && ([n+0x8c]&4)) ch_SetObjectAnimationPaused(n, 0). */

int tb_SetCallbackPaused(int, int);
int ch_SetObjectAnimationPaused(void*, int);

/* ADDRESS: GOLDDE 0x004e4020 */
void gm_ResumeGameSimulation(void)
{
	int p;
	tb_SetCallbackPaused((int) gm_AdvanceGameClock, 0);
	for (p = (int) ch_CharacterSlots; p < ((int) ch_CharacterSlots + 0xc00); p += 4) {
		int n;
		n = *(int*) p;
		if (n != 0 && (*(char*) (n + 0x8c) & 4) != 0) {
			ch_SetObjectAnimationPaused((void*) n, 0);
		}
	}
}
