#include "Develop/DieGildeAddOn/game/game_data.h"

int d2_ShowPrivilegMessage(void*, int, int);
void io_FormatTextBuffer(void*, int, ...);

/* ADDRESS: GOLDDETL 0x004e5a80 */
/* ADDRESS: GOLDDE 0x004f78b0 */
int gm_HandleRank8Privilege(unsigned char* entity, int* context)
{
	char buf[0x100];

	if (*context != 3 && *context != 1) {
		return 1;
	}
	if (entity[0xd] > 8) {
		return 4;
	}
	if (entity[0xd] < 8) {
		return 1;
	}
	if (*context == 3 && entity[2] == 6) {
		io_FormatTextBuffer(buf, 0x1e04, (entity[9] != 0 ? 0x11e : 0x114) + entity[0xd]);
		d2_ShowPrivilegMessage(buf, 0, 0x657c7);
		return 2;
	}
	if (*context == 1 && entity[2] == 6) {
		io_FormatTextBuffer((char*) context + 0x14, (int) "%s", 0x1e03);
	}
	return 2;
}
