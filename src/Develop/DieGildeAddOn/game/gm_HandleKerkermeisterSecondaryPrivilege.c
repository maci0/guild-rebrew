/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
#include <string.h>
/* clang-format on */

#pragma intrinsic(memset)

void io_FormatTextBuffer(void*, int, ...);
void d2_ShowPrivilegMessage(void*, int, char*);

/* ADDRESS: GOLDTL 0x004f8d90 */
/* ADDRESS: GOLDDETL 0x004e4b70 */
/* ADDRESS: GOLDDE 0x004f69a0 */
int gm_HandleKerkermeisterSecondaryPrivilege(char* entity, int* command)
{
	char buf[0x400];
	char sep;

	if (*command != 3 && *command != 1) {
		return 1;
	}
	if (*(unsigned char*) (entity + 0x166) != 0x11) {
		return 1;
	}
	sep = 6;
	if (*command == 3) {
		if (*(unsigned char*) (entity + 2) == sep) {
			memset(buf, 0, 0x400);
			io_FormatTextBuffer(buf, 0x1dbe, *(unsigned char*) (entity + 9) ? 0x28c : 0x264);
			d2_ShowPrivilegMessage(buf, 1, (char*) 0x657c7);
			return 2;
		}
	}
	if (*command == 1) {
		if (*(unsigned char*) (entity + 2) == sep) {
			io_FormatTextBuffer((char*) command + 0x14, (int) str_fmt_s, 0x1dbd);
		}
	}
	return 2;
}
