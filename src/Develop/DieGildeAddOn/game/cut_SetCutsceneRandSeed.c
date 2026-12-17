/* cut_SetCutsceneRandSeed: [0x92c4e0]=a; sprintf(buf, (const char*)0x60e9ec, a). */

/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
#include <stdio.h>
/* clang-format on */

void cut_SetCutsceneRandSeed(int a)
{
	char buf[0x40];
	*(int*) &cut_RandomSeed = a;
	sprintf(buf, (const char*) 0x60e9ec, a);
}
