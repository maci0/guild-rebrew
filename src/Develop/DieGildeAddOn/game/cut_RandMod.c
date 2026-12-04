#include "Develop/DieGildeAddOn/game/game_data.h"
extern char g_68d6d0[];

int __cdecl sprintf(char*, char*, ...);

/* ADDRESS: GOLDDE 0x004d34d0 */
unsigned int __cdecl cut_RandMod(unsigned int n)
{
	char buf[0x40];

	if (n == 0)
		return 0;
	cut_RandomSeed = cut_RandomSeed * 0x41c64e6d + 0x3039;
	sprintf(buf, g_68d6d0, ((unsigned short*) &cut_RandomSeed)[1] % 0x7fffu);
	return ((unsigned short*) &cut_RandomSeed)[1] % 0x7fffu % n;
}
unsigned char _dpad_9afde4[2620];
