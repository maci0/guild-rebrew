/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */

void io_FormatTextBuffer(void*, int, int);
void d2_ShowPrivilegMessage(void*, int, int);

/* ADDRESS: GOLDDETL 0x004e3750 */
/* ADDRESS: GOLDDE 0x004f5580 */
int gm_CheckPrivRank4Credit(void* entity, void* params)
{
	char buf[0x200];
	int n;

	if (*(int*) params != 3 && *(int*) params != 1) {
		return 1;
	}
	if (*(unsigned char*) ((char*) entity + 0xd) >= 6) {
		return 4;
	}
	if (*(unsigned char*) ((char*) entity + 0xd) < 4) {
		return 1;
	}
	if (*(int*) params == 3 && *((char*) entity + 2) == 6) {
		n = (*((char*) entity + 9) ? 0x11e : 0x114) + (*(unsigned char*) ((char*) entity + 0xd) & 0xff);
		io_FormatTextBuffer(buf, 0x1d89, n);
		d2_ShowPrivilegMessage(buf, 1, 0x657c7);
		return 2;
	}
	else if (*(int*) params == 1 && *((char*) entity + 2) == 6) {
		io_FormatTextBuffer((char*) params + 0x14, (int) "%s", 0x1d88);
	}
	return 2;
}
