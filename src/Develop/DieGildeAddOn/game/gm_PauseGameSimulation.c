#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Unassigned/unassigned.h"

// gm_PauseGameSimulation — tb_SetCallbackPaused(0x5315f0, 1); for table: if(n && !([n+0x8c]&4)) ch_SetObjectAnimationPaused(n, 1).

int __cdecl tb_SetCallbackPaused(int, int);
int __cdecl ch_SetObjectAnimationPaused(void*, int);

void __cdecl gm_PauseGameSimulation(void)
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
