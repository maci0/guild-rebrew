#include "Develop/DieGildeAddOn/game/game_data.h"

/* main_InitFrameRateTimer -- tb_OpenFunction(main_SampleFrameCounter, 0x47); memset 0x75e920 0x300B; memset 0x935c00 0x100B. */

int tb_OpenFunction(int, int);

/* ADDRESS: GOLDDE 0x00520ee0 */
void main_InitFrameRateTimer(void)
{
	tb_OpenFunction((int) main_SampleFrameCounter, 0x47);
	memset((void*) sv_EntityGreyTintFlags, 0, 0x300);
	memset((void*) 0x935c00, 0, 0x100);
}
