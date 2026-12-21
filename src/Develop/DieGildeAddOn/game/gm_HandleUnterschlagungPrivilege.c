/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d2.v1/d2_gui.h"
/* clang-format on */

void io_FormatTextBuffer(void*, int, ...);

/* ADDRESS: GOLD 0x004f6b40 */
/* ADDRESS: GOLDTL 0x004f8f30 */
/* ADDRESS: GOLDDETL 0x004e4d10 */
/* ADDRESS: GOLDDE 0x004f6b40 */
int gm_HandleUnterschlagungPrivilege(char* e, int* s)
{
	int r;
	char* p;

	r = 0;
	if (*s == 3 || *s == 1) {
		if (e[2] == 6) {
			io_FormatTextBuffer((char*) s + 0x14, (int) "%s", 0x1dc1);
		}
		if (e[0x166] != 0xe) {
			return 1;
		}
		if (*(int*) (e + 0x1c8) & 0x200) {
			return 9;
		}
		if (*(int*) (e + 0x1c8) & 0x400000) {
			return 1;
		}
		if (*s == 3) {
			r = d2_RunUnterschlagungDialog(e, s);
		}
		return r | 2;
	}
	if (*s == 4 || *s == 2) {
		if ((*(int*) (e + 0x1c8) & 0x100) == 0 || (p = *(char**) ((char*) s + 0x21c)) == 0) {
			return 1;
		}
		if (p[0x166] != 0xe) {
			return 1;
		}
		if (*(int*) (p + 0x1c8) & 0x400000) {
			return 1;
		}
		if (*s == 4) {
			r = d2_RunUnterschlagungDialog(e, s);
		}
		else if (e[2] == 6) {
			io_FormatTextBuffer((char*) s + 0x14, (int) "%s", 0x1dc1);
		}
		return r | 10;
	}
	return 1;
}
