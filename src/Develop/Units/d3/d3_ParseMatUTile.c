/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */

extern const char str_space[];

char* strtok(char* s, const char* delim);
double atof(const char* s);

/* ADDRESS: GOLDDETL 0x00443000 */
/* ADDRESS: GOLD 0x0044e9e0 */
/* ADDRESS: GOLDDE 0x0044e9d0 */
void d3_ParseMatUTile(int unused, char* ctx)
{
	*(float*) (*(int*) (ctx + 0x10) + *(int*) (ctx + 8) * 0xe0 + 0xcc) = (float) atof(strtok(0, str_space));
}
