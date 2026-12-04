


#include "Develop/DieGildeAddOn/game/game_data.h"
extern char g_68b82c[];

int strcmpi(char*, char*);

/* ADDRESS: GOLDDE 0x004c07a0 */
char d3_CollectEscapePointsCallback(char* name, char** arr)
{
	if (strcmpi(name, g_68b82c) == 0) {
		arr[g_772f10] = name;
		g_772f10++;
	}
	return 1;
}
