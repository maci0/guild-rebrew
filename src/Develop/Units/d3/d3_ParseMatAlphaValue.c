#include "Develop/DieGildeAddOn/game/game_data.h"
int strtok(int a, char* b);
int atoi(int a);

extern char str_space[];
/* ADDRESS: GOLDTL 0x0044d110 */
void d3_ParseMatAlphaValue(int unused, char* p)
{
	unsigned char v;

	(void) unused;
	v = atoi(strtok(0, str_space));
	((char*) *(int*) (p + 0x10))[*(int*) (p + 8) * 0xe0 + 0xc1] = v;
}
