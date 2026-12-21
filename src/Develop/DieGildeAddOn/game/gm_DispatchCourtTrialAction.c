/* clang-format off */
#include "Develop/Units/d2.v1/client_dialog_helpers.h"
/* clang-format on */

void io_FormatTextBuffer(void*, int, ...);

/* ADDRESS: GOLD 0x004f75e0 */
/* ADDRESS: GOLDTL 0x004f99d0 */
/* ADDRESS: GOLDDETL 0x004e57b0 */
/* ADDRESS: GOLDDE 0x004f75e0 */
int gm_DispatchCourtTrialAction(char* e, int* s)
{
	char* p;

	if (*s == 3 || *s == 1) {
		if (e[2] == 6) {
			io_FormatTextBuffer((char*) s + 0x14, (int) "%s", 0x1dec);
		}
		if (e[0x166] != 0x12 && e[0x166] != 0x16) {
			return 1;
		}
		if (*(int*) (e + 0x1c8) & 0x200) {
			return 9;
		}
		if (*s == 3) {
			d2_RunBeweiseSichtenAltDialog(e, s);
		}
		return 2;
	}
	if (*s == 4 || *s == 2) {
		if ((*(int*) (e + 0x1c8) & 0x100) == 0 || (p = *(char**) ((char*) s + 0x21c)) == 0) {
			return 1;
		}
		if (p[0x166] != 0x12 && p[0x166] != 0x16) {
			return 1;
		}
		if (*s == 4) {
			d2_RunBeweiseSichtenAltDialog(e, s);
			return 10;
		}
		if (e[2] == 6) {
			io_FormatTextBuffer((char*) s + 0x14, (int) "%s", 0x1dec);
		}
		return 10;
	}
	return 1;
}
