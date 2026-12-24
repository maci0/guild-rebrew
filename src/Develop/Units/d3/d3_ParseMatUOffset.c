#include "Develop/DieGildeAddOn/game/game_data.h"
extern const char str_space[];
/* d3_ParseMatUOffset -- store the current value into the record's 0xd4 slot. */

char* strtok(char* s, const char* delim);
double atof(const char* s);

/* ADDRESS: GOLD 0x0044ea60 */
/* ADDRESS: GOLDTL 0x0044d2d0 */
/* ADDRESS: GOLDDETL 0x00443080 */
/* ADDRESS: GOLDDE 0x0044ea50 */
void d3_ParseMatUOffset(int unused, int ctx)
{
	char* base;
	float value;

	value = (float) atof(strtok(0, str_space));
	base = *(char**) (ctx + 0x10);
	*(float*) (base + *(int*) (ctx + 8) * 0xe0 + 0xd4) = value;
}
