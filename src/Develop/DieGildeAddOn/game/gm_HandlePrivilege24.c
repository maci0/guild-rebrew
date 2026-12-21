/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */
void* memset(void*, int, unsigned int);
int io_FormatTextBuffer(void*, int, int);
int d2_ShowPrivilegMessage(void*, int, int);

/* ADDRESS: GOLDTL 0x004f8730 */
/* ADDRESS: GOLD 0x004f6340 */
/* ADDRESS: GOLDDETL 0x004e4510 */
/* ADDRESS: GOLDDE 0x004f6340 */
int gm_HandlePrivilege24(char* dx, int* si)
{
	unsigned char buf[0x200];

	if (si[0] != 3 && si[0] != 1) {
		return 1;
	}
	if (dx[0x169] != 0x1d) {
		return 1;
	}
	if (si[0] == 3 && dx[2] == 6) {
		memset(buf, 0, 0x200);
		io_FormatTextBuffer(buf, 0x1da6, dx[9] ? 0x298 : 0x270);
		d2_ShowPrivilegMessage(buf, 0, 0x657c7);
	}
	else if (si[0] == 1 && dx[2] == 6) {
		io_FormatTextBuffer(si + 5, (int) str_fmt_s, 0x1da5);
	}
	return 2;
}
