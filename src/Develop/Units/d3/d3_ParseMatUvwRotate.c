#include "Develop/DieGildeAddOn/game/game_data.h"
extern const char str_space[];
/* d3_ParseMatUvwRotate -- store the current value into the record's 0xdc slot. */

char* strtok(char* s, const char* delim);
double atof(const char* s);

/* ADDRESS: GOLD 0x0044eae0 */
/* ADDRESS: GOLDTL 0x0044d350 */
/* ADDRESS: GOLDDETL 0x00443100 */
/* ADDRESS: GOLDDE 0x0044ead0 */
void d3_ParseMatUvwRotate(int unused, int ctx)
{
	char* base;
	float value;

	value = (float) atof(strtok(0, str_space));
	base = *(char**) (ctx + 0x10);
	*(float*) (base + *(int*) (ctx + 8) * 0xe0 + 0xdc) = value;
}
