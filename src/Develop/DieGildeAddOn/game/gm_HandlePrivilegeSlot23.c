/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d2.v1/d2_gui.h"
#include <string.h>
/* clang-format on */
extern void io_FormatTextBuffer(char* buf, int id, ...);

/* ADDRESS: GOLD 0x004f6270 */
/* ADDRESS: GOLDTL 0x004f8660 */
/* ADDRESS: GOLDDETL 0x004e4440 */
/* ADDRESS: GOLDDE 0x004f6270 */
int gm_HandlePrivilegeSlot23(char* obj, int* msg)
{
	if (*msg != 3 && *msg != 1) {
		return 1;
	}
	if (obj[0x169] != 0x1c) {
		return 1;
	}
	if (*msg == 3 && obj[2] == 6) {
		char buf[0x200];

		memset(buf, 0, sizeof buf);
		io_FormatTextBuffer(buf, 0x1da4, obj[9] ? 0x297 : 0x26f);
		d2_ShowPrivilegMessage(buf, 0, 0x657c7);
		return 2;
	}
	if (*msg == 1 && obj[2] == 6) {
		io_FormatTextBuffer((char*) msg + 0x14, (int) &str_fmt_s, 0x1da3);
	}
	return 2;
}
