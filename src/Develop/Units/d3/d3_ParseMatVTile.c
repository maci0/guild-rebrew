#include "Develop/DieGildeAddOn/game/game_data.h"
extern const char str_space[];
/* d3_ParseMatVTile -- store the current value into the record's 0xd0 slot. */

char* strtok(char* s, const char* delim);
double atof(const char* s);

/* ADDRESS: GOLD 0x0044ea20 */
/* ADDRESS: GOLDTL 0x0044d290 */
/* ADDRESS: GOLDDETL 0x00443040 */
/* ADDRESS: GOLDDE 0x0044ea10 */
void d3_ParseMatVTile(int unused, int ctx)
{
	char* base;
	float value;

	value = (float) atof(strtok(0, str_space));
	base = *(char**) (ctx + 0x10);
	*(float*) (base + *(int*) (ctx + 8) * 0xe0 + 0xd0) = value;
}
