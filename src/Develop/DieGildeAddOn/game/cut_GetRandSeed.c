/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */
char str_cut_getrandseed_i[] = "cut_getrandseed: %i";
extern char str_cut_getrandseed_i[];
/* cut_GetRandSeed -- format a message with the current global string. */

int sprintf(char*, char*, ...);

/* ADDRESS: GOLD 0x004e52c0 */
/* ADDRESS: GOLDTL 0x004e6c80 */
/* ADDRESS: GOLDDETL 0x004d34a0 */
/* ADDRESS: GOLDDE 0x004e52c0 */
char* cut_GetRandSeed(void)
{
	char buf[0x40];

	sprintf(buf, str_cut_getrandseed_i, cut_RandomSeed);
	return (char*) cut_RandomSeed;
}
