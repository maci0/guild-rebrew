#include "Develop/DieGildeAddOn/game/game_data.h"
char* strtok(char* s, const char* delim);
int atoi(const char* s);

/* ADDRESS: GOLDTL 0x0044d110 */
void d3_ParseMatAlphaValue(int unused, char* p)
{
	unsigned char v;

	(void) unused;
	v = atoi(strtok(0, str_space));
	((char*) *(int*) (p + 0x10))[*(int*) (p + 8) * 0xe0 + 0xc1] = v;
}
