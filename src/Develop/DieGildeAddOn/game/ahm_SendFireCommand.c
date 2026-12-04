#include "Develop/DieGildeAddOn/game/game_data.h"
#include <string.h>

int __cdecl cm_RequestAhmCommand(int*);

/* ADDRESS: GOLDDE 0x004dafe0 */
int __cdecl ahm_SendFireCommand(char* obj)
{
	int buf[6];

	if (ahm_CheckFlag(obj) == 0) {
		return -1;
	}
	memset(buf, 0, sizeof(buf));
	buf[0] = 0x46697245;
	buf[1] = *(int*) (obj + 4);
	return cm_RequestAhmCommand(buf);
}
