#include "Develop/DieGildeAddOn/game/game_data.h"
extern const char str_space[];
char* strtok(char* s, const char* delim);
int atoi(const char* s);

/* ADDRESS: GOLDTL 0x0044d110 */
/* ADDRESS: GOLDDETL 0x00442f00 */
/* ADDRESS: GOLDDE 0x0044e8d0 */
/* ADDRESS: GOLD 0x0044e8e0 */
void d3_ParseMatAlphaValue(int unused, char* p)
{
	unsigned char v;

	(void) unused;
	v = atoi(strtok(0, str_space));
	((char*) *(int*) (p + 0x10))[*(int*) (p + 8) * 0xe0 + 0xc1] = v;
}
