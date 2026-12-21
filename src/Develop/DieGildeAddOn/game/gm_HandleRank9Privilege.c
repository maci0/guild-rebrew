#include "Develop/DieGildeAddOn/game/game_data.h"

int d2_ShowPrivilegMessage(void*, int, int);
void io_FormatTextBuffer(void*, int, ...);

/* ADDRESS: GOLDDETL 0x004e5b60 */
/* ADDRESS: GOLDDE 0x004f7990 */
int gm_HandleRank9Privilege(unsigned char* entity, int* command)
{
	char buf[0x100];

	if (*command != 3 && *command != 1) {
		return 1;
	}
	if (entity[0xd] < 9) {
		return 1;
	}
	if (*command == 3 && entity[2] == 6) {
		io_FormatTextBuffer(buf, 0x1e06, (entity[9] != 0 ? 0x11e : 0x114) + entity[0xd]);
		d2_ShowPrivilegMessage(buf, 0, 0x657c7);
		return 2;
	}
	if (*command == 1 && entity[2] == 6) {
		io_FormatTextBuffer((char*) command + 0x14, (int) "%s", 0x1e05);
	}
	return 2;
}
