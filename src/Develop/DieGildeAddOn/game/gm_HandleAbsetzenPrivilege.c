/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */

void io_FormatTextBuffer(void*, int, ...);
int d2_ShowAbsetzenDialog(char*, int*);

/* ADDRESS: GOLD 0x004f5c30 */
/* ADDRESS: GOLDTL 0x004f8020 */
/* ADDRESS: GOLDDETL 0x004e3e00 */
/* ADDRESS: GOLDDE 0x004f5c30 */
int gm_HandleAbsetzenPrivilege(char* e, int* s)
{
	int r;
	char* p;

	r = 0;
	((char*) s)[0x14] = 0;
	if (*s == 3 || *s == 1) {
		if (e[0x166] == 0) {
			return 1;
		}
		if (e[2] == 6) {
			io_FormatTextBuffer((char*) s + 0x14, (int) "%s", 0x1d98);
		}
		if (*(int*) (e + 0x1c8) & 0x200) {
			return 9;
		}
		if (*(int*) (e + 0x1c8) & 0x200000) {
			return 1;
		}
		if (*s == 3) {
			r = d2_ShowAbsetzenDialog(e, s);
		}
		return r | 2;
	}
	if (*s == 4 || *s == 2) {
		if ((*(int*) (e + 0x1c8) & 0x100) == 0 || (p = *(char**) ((char*) s + 0x21c)) == 0) {
			return 1;
		}
		if (p[0x166] == 0) {
			return 1;
		}
		if (*(int*) (p + 0x1c8) & 0x200000) {
			return 1;
		}
		if (*s == 4) {
			r = d2_ShowAbsetzenDialog(e, s);
		}
		else if (e[2] == 6) {
			io_FormatTextBuffer((char*) s + 0x14, (int) "%s", 0x1d98);
		}
		return r | 10;
	}
	return 1;
}
