#include "Develop/DieGildeAddOn/game/game_data.h"

int d2_ShowPrivilegMessage(void*, int, int);
void io_FormatTextBuffer(void*, int, ...);

/* ADDRESS: GOLDDETL 0x004e33d0 */
/* ADDRESS: GOLDDE 0x004f5200 */
int gm_CheckPrivRank3Building(unsigned char* entity, int* request)
{
	char buf[0x100];

	if (*request != 3 && *request != 1) {
		return 1;
	}
	if (entity[0xd] > 3) {
		return 4;
	}
	if (entity[0xd] < 3) {
		return 1;
	}
	if (*request == 3 && entity[2] == 6) {
		io_FormatTextBuffer(buf, 0x1d5f, (entity[9] != 0 ? 0x11e : 0x114) + entity[0xd]);
		d2_ShowPrivilegMessage(buf, 0, 0x657c7);
		return 2;
	}
	if (*request == 1 && entity[2] == 6) {
		io_FormatTextBuffer((char*) request + 0x14, (int) "%s", 0x1d5e);
	}
	return 2;
}
