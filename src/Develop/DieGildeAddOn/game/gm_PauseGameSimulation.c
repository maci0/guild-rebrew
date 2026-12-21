#include "Develop/DieGildeAddOn/game/game_data.h"

/* gm_PauseGameSimulation -- tb_SetCallbackPaused(0x5315f0, 1); for table: if(n && !([n+0x8c]&4)) ch_SetObjectAnimationPaused(n, 1). */

int tb_SetCallbackPaused(int, int);
int ch_SetObjectAnimationPaused(void*, int);

/* ADDRESS: GOLDDE 0x004e3fe0 */
void gm_PauseGameSimulation(void)
{
	int p;
	tb_SetCallbackPaused((int) gm_AdvanceGameClock, 1);
	for (p = (int) ch_CharacterSlots; p < ((int) ch_CharacterSlots + 0xc00); p += 4) {
		int n;
		n = *(int*) p;
		if (n != 0 && (*(char*) (n + 0x8c) & 4) == 0) {
			ch_SetObjectAnimationPaused((void*) n, 1);
		}
	}
}
