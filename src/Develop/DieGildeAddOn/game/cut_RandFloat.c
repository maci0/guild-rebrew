/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */
extern char str_cut_rndfloat_f[];

int sprintf(char*, char*, ...);

/* ADDRESS: GOLDTL 0x004e6d20 */
/* ADDRESS: GOLDDETL 0x004d3540 */
/* ADDRESS: GOLDDE 0x004e5360 */
float cut_RandFloat(void)
{
	char buf[0x40];

	cut_RandomSeed = cut_RandomSeed * 0x41c64e6d + 0x3039;
	sprintf(buf, str_cut_rndfloat_f, ((unsigned short*) &cut_RandomSeed)[1] % 0x7fffu * (1.0f / 32767.0f));
	return ((unsigned short*) &cut_RandomSeed)[1] % 0x7fffu * (1.0f / 32767.0f);
}
