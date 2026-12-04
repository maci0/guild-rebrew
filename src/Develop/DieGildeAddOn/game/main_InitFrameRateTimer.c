#include "Develop/DieGildeAddOn/game/game_data.h"

// main_InitFrameRateTimer — fcn_0042e970(0x520ef0, 0x47); memset 0x75e920 0x300B; memset 0x935c00 0x100B.

int __cdecl tb_OpenFunction(int, int);

void __cdecl main_InitFrameRateTimer(void)
{
	tb_OpenFunction((int) main_SampleFrameCounter, 0x47);
	memset((void*) 0x75e920, 0, 0x300);
	memset((void*) 0x935c00, 0, 0x100);
}
