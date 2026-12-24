/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */

extern const char str_space[];

char* strtok(char* s, const char* delim);
int atoi(const char* s);

/* ADDRESS: GOLDDETL 0x00442fc0 */
void d3_ParseMatScrollY(int unused, char* ctx)
{
	char v;

	v = atoi(strtok(0, str_space));
	*(char*) (*(int*) (ctx + 0x10) + *(int*) (ctx + 8) * 0xe0 + 0xc8) = v;
}
