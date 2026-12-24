#include "Develop/DieGildeAddOn/game/game_data.h"
extern const char str_space[];

char* strtok(char* s, const char* delim);
int atoi(const char* s);

/* ADDRESS: GOLDDETL 0x00443310 */
/* ADDRESS: GOLDDE 0x0044ece0 */
void d3_ParseMeshTimeIndex(int unused, char* out)
{
	char* p;

	p = strtok(0, str_space);
	*(int*) (out + 4) = atoi(p);
}
