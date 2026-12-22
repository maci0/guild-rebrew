/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */
void io_FormatTextBuffer(void* out, int id, ...);
void d2_ShowPrivilegMessage(void* buf, int a, char* b);

/* ADDRESS: GOLDTL 0x004fa090 */
/* ADDRESS: GOLDDETL 0x004e5e70 */
/* ADDRESS: GOLDDE 0x004f7ca0 */
/* ADDRESS: GOLD 0x004f7ca0 */
int gm_HandlePrivilege51(char* a0, int* a1)
{
	char buf[0x100];
	int* pa;
	int flags;
	char kind;

	pa = a1;
	if (*pa != 3 && *pa != 1) {
		return 1;
	}
	flags = *(int*) (a0 + 0x1cc);
	if (!(flags & 0x800)) {
		return 1;
	}
	kind = 6;
	if (*pa == 3) {
		if (*(unsigned char*) (a0 + 2) == kind) {
			io_FormatTextBuffer(buf, 0x1e12, *(unsigned char*) (a0 + 9) ? 0x2a0 : 0x278);
			d2_ShowPrivilegMessage(buf, 0, (char*) 0x657c7);
			return 2;
		}
	}
	if (*pa == 1) {
		if (*(unsigned char*) (a0 + 2) == kind) {
			io_FormatTextBuffer((char*) pa + 0x14, (int) &str_fmt_s, 0x1e11);
		}
	}
	return 2;
}
