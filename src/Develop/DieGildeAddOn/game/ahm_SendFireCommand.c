/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
#include <string.h>

#include "Develop/DieGildeAddOn/game/alchemy_command_tags.h"
/* clang-format on */
int cm_RequestAhmCommand(int*);

/* ADDRESS: GOLDDETL 0x004dafe0 */
/* ADDRESS: GOLDDE 0x004ece10 */
int ahm_SendFireCommand(char* obj)
{
	int buf[6];

	if (ahm_CheckFlag(obj) == 0) {
		return -1;
	}
	memset(buf, 0, sizeof(buf));
	buf[0] = ahm_FIRE;
	buf[1] = *(int*) (obj + 4);
	return cm_RequestAhmCommand(buf);
}
