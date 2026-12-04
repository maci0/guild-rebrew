#include "Develop/DieGildeAddOn/game/game_data.h"
int __cdecl strtok(int a, char* b);
int __cdecl atoi(int a);

/* ADDRESS: GOLDTL 0x0044d110 */
void __cdecl d3_ParseMatAlphaValue(int unused, char* p)
{
	unsigned char v;

	(void) unused;
	v = atoi(strtok(0, str_space));
	((char*) *(int*) (p + 0x10))[*(int*) (p + 8) * 0xe0 + 0xc1] = v;
}
