/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */

void io_FormatTextBuffer(void*, int, ...);
int amt_HandleOfficeSupport(char*, int*);

/* ADDRESS: GOLD 0x004f7a60 */
/* ADDRESS: GOLDTL 0x004f9e50 */
/* ADDRESS: GOLDDETL 0x004e5c30 */
/* ADDRESS: GOLDDE 0x004f7a60 */
int gm_HandleOfficeSupportPrivilege(char* e, int* s)
{
	int r;
	char* p;

	r = 0;
	((char*) s)[0x14] = 0;
	if (*s == 3 || *s == 1) {
		if ((*(int*) (e + 0x1cc) & 0x800) == 0) {
			return 1;
		}
		if (e[2] == 6) {
			io_FormatTextBuffer((char*) s + 0x14, (int) "%s", 0x1e07);
		}
		if (*(int*) (e + 0x1c8) & 0x200) {
			return 9;
		}
		if (*(int*) (e + 0x1cc) & 0x80000) {
			return 1;
		}
		if (*s == 3) {
			r = amt_HandleOfficeSupport(e, s);
		}
		return r | 2;
	}
	if (*s == 4 || *s == 2) {
		if ((*(int*) (e + 0x1c8) & 0x100) == 0 || (p = *(char**) ((char*) s + 0x21c)) == 0) {
			return 1;
		}
		if ((*(int*) (p + 0x1cc) & 0x800) == 0) {
			return 1;
		}
		if (*(int*) (p + 0x1cc) & 0x80000) {
			return 1;
		}
		if (*s == 4) {
			r = amt_HandleOfficeSupport(e, s);
		}
		else if (e[2] == 6) {
			io_FormatTextBuffer((char*) s + 0x14, (int) "%s", 0x1e07);
		}
		return r | 10;
	}
	return 1;
}
