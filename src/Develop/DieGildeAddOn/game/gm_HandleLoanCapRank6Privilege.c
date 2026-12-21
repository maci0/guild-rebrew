/* Owned (both targets) by src/Develop/DieGildeAddOn/game/gm_HandleSkill3Rank4Privilege.c. */
/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */

void io_FormatTextBuffer(void*, int, int);
void d2_ShowPrivilegMessage(void*, int, int);

/* ADDRESS: GOLDDETL 0x004e3ab0 */
/* ADDRESS: GOLDDE 0x004f58e0 */
int gm_HandleLoanCapRank6Privilege(void* entity, void* context)
{
	char buf[0x200];
	int n;

	if (*(int*) context != 3 && *(int*) context != 1) {
		return 1;
	}
	if (*(unsigned char*) ((char*) entity + 0xd) < 6) {
		return 1;
	}
	if (*(int*) context == 3 && *((char*) entity + 2) == 6) {
		n = (*((char*) entity + 9) ? 0x11e : 0x114) + (*(unsigned char*) ((char*) entity + 0xd) & 0xff);
		io_FormatTextBuffer(buf, 0x1d93, n);
		d2_ShowPrivilegMessage(buf, 1, 0x657c7);
		return 2;
	}
	else if (*(int*) context == 1 && *((char*) entity + 2) == 6) {
		io_FormatTextBuffer((char*) context + 0x14, (int) "%s", 0x1d92);
	}
	return 2;
}
