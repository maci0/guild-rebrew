#include "Develop/DieGildeAddOn/game/game_data.h"

#include <stdio.h>

/* ADDRESS: GOLDTL 0x004e6c60 */
/* ADDRESS: GOLDDETL 0x004d3480 */
/* ADDRESS: GOLD 0x004e52a0 */
/* ADDRESS: GOLDDE 0x004e52a0 */
void cut_SetRandSeed(int seed)
{
	char buf[0x40];

	*(int*) &cut_RandomSeed = seed;
	sprintf(buf, "cut_randseed: %i", seed);
}
