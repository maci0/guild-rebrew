/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */
extern char str_cut_rnd_i[];

int sprintf(char*, char*, ...);

/* ADDRESS: GOLDDETL 0x004d34d0 */
/* ADDRESS: GOLDDE 0x004e52f0 */
unsigned int cut_RandMod(unsigned int n)
{
	char buf[0x40];

	if (n == 0) {
		return 0;
	}
	cut_RandomSeed = cut_RandomSeed * 0x41c64e6d + 0x3039;
	sprintf(buf, str_cut_rnd_i, ((unsigned short*) &cut_RandomSeed)[1] % 0x7fffu);
	return ((unsigned short*) &cut_RandomSeed)[1] % 0x7fffu % n;
}
unsigned char _dpad_9afde4[2620];
