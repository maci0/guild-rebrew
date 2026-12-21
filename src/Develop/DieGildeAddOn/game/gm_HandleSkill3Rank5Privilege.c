#include "Develop/DieGildeAddOn/game/game_data.h"

int d2_ShowPrivilegMessage(void*, int, int);
void io_FormatTextBuffer(void*, int, ...);

/* ADDRESS: GOLDDETL 0x004e3900 */
/* ADDRESS: GOLDDE 0x004f5730 */
int gm_HandleSkill3Rank5Privilege(unsigned char* obj, int* request)
{
	char buf[0x200];

	if (*request != 3 && *request != 1) {
		return 1;
	}
	if (obj[0xd] < 5) {
		return 1;
	}
	if (*request == 3 && obj[2] == 6) {
		io_FormatTextBuffer(buf, 0x1d8d, (obj[9] != 0 ? 0x11e : 0x114) + obj[0xd]);
		d2_ShowPrivilegMessage(buf, 0, 0x657c7);
		return 2;
	}
	if (*request == 1 && obj[2] == 6) {
		io_FormatTextBuffer((char*) request + 0x14, (int) "%s", 0x1d8c);
	}
	return 2;
}
