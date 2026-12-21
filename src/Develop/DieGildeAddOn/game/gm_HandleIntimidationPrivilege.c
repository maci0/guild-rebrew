#include "Develop/DieGildeAddOn/game/game_data.h"
void io_FormatTextBuffer(void*, int, int);

/* ADDRESS: GOLDDETL 0x004e34b0 */
/* ADDRESS: GOLDDE 0x004f52e0 */
int gm_HandleIntimidationPrivilege(void* entity, void* command)
{
	int kind;

	kind = *(int*) command;
	if (kind != 3 && kind != 1) {
		return 1;
	}
	if (*(unsigned char*) ((char*) entity + 0xd) < 3) {
		return 1;
	}
	if (kind == 3) {
		gm_RunIntimidationAction(entity, command);
		return 2;
	}
	if (kind == 1 && *((char*) entity + 2) == 6) {
		io_FormatTextBuffer((char*) command + 0x14, (int) "%s", 0x1d60);
	}
	return 2;
}
