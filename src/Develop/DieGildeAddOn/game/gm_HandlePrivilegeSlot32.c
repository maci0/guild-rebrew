/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
#include <string.h>
/* clang-format on */

void io_FormatTextBuffer(char* out, int a, int b);
void d2_ShowPrivilegMessage(void* buf, int a, int b);

/* ADDRESS: GOLD 0x004f6a70 */
/* ADDRESS: GOLDTL 0x004f8e60 */
/* ADDRESS: GOLDDETL 0x004e4c40 */
/* ADDRESS: GOLDDE 0x004f6a70 */
int gm_HandlePrivilegeSlot32(char* a1, int* a2)
{
	char buf[0x400];

	if (a2[0] != 3 && a2[0] != 1) {
		return 1;
	}
	if (*(unsigned char*) (a1 + 0x166) != 0xe && *(unsigned char*) (a1 + 0x166) != 0xa) {
		return 1;
	}
	if (a2[0] == 3) {
		if (*(unsigned char*) (a1 + 2) == 6) {
			memset(buf, 0, sizeof(buf));
			io_FormatTextBuffer(buf, 0x1dc0, *(unsigned short*) a1);
			d2_ShowPrivilegMessage(buf, 1, 0x657c7);
			return 2;
		}
	}
	if (a2[0] == 1) {
		if (*(unsigned char*) (a1 + 2) == 6) {
			io_FormatTextBuffer((char*) a2 + 0x14, (int) &str_fmt_s, 0x1dbf);
			return 2;
		}
	}
	return 2;
}
