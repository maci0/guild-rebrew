/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d2.v1/d2_gui.h"
#include <string.h>
/* clang-format on */

void io_FormatTextBuffer(void* p, ...);

/* ADDRESS: GOLDDETL 0x004e4280 */
/* ADDRESS: GOLDDE 0x004f60b0 */
int gm_HandleOffice0x0bPrivilege(char* entity, int* command)
{
	char buf[512];

	if (*command != 3 && *command != 1) {
		return 1;
	}
	if (entity[0x166] != 0xb) {
		return 1;
	}
	if (*command == 3 && entity[2] == 6) {
		memset(buf, 0, sizeof(buf));
		io_FormatTextBuffer(buf, 0x1da0, entity[9] != 0 ? 0x286 : 0x25e);
		d2_ShowPrivilegMessage(buf, 0, 0x657c7);
		return 2;
	}
	if (*command == 1 && entity[2] == 6) {
		io_FormatTextBuffer(command + 5, "%s", 0x1d9f);
	}
	return 2;
}
