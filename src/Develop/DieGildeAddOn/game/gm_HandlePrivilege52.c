/* Owned (both targets) by src/Develop/DieGildeAddOn/game/gm_HandleSkill3Rank4Privilege.c. */
/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */

int d2_ShowPrivilegMessage(void*, int, int);
void io_FormatTextBuffer(void*, int, ...);

/* ADDRESS: GOLD 0x004f7d70 */
/* ADDRESS: GOLDTL 0x004fa160 */
/* ADDRESS: GOLDDETL 0x004e5f40 */
/* ADDRESS: GOLDDE 0x004f7d70 */
int gm_HandlePrivilege52(void* entity, void* request)
{
	char buf[0x100];

	if (*(int*) request != 3 && *(int*) request != 1) {
		return 1;
	}
	if ((*(unsigned int*) ((char*) entity + 0x1cc) & 0x800) == 0) {
		return 1;
	}
	if (*(int*) request == 3 && *((char*) entity + 2) == 6) {
		io_FormatTextBuffer(buf, 0x1e14, 0x278 + (*((char*) entity + 9) != 0 ? 0x28 : 0), 0x16b9);
		d2_ShowPrivilegMessage(buf, 0, 0x657c7);
		return 2;
	}
	if (*(int*) request == 1 && *((char*) entity + 2) == 6) {
		io_FormatTextBuffer((char*) request + 0x14, (int) "%s", 0x1e13);
	}
	return 2;
}
