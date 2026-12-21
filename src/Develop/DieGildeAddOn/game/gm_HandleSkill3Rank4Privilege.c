/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */

void io_FormatTextBuffer(void*, int, int);
void d2_ShowPrivilegMessage(void*, int, int);

/* ADDRESS: GOLDDETL 0x004e3670 */
/* ADDRESS: GOLDDE 0x004f54a0 */
int gm_HandleSkill3Rank4Privilege(void* entity, void* request)
{
	char buf[0x200];
	int n;

	if (*(int*) request != 3 && *(int*) request != 1) {
		return 1;
	}
	if (*(unsigned char*) ((char*) entity + 0xd) > 4) {
		return 4;
	}
	if (*(unsigned char*) ((char*) entity + 0xd) < 4) {
		return 1;
	}
	if (*(int*) request == 3 && *((char*) entity + 2) == 6) {
		n = (*((char*) entity + 9) ? 0x11e : 0x114) + (*(unsigned char*) ((char*) entity + 0xd) & 0xff);
		io_FormatTextBuffer(buf, 0x1d87, n);
		d2_ShowPrivilegMessage(buf, 0, 0x657c7);
		return 2;
	}
	else if (*(int*) request == 1 && *((char*) entity + 2) == 6) {
		io_FormatTextBuffer((char*) request + 0x14, (int) "%s", 0x1d86);
	}
	return 2;
}
