extern char str_fmt_s[];
void __cdecl io_FormatTextBuffer(void* buffer, int format, ...);
#include "Develop/Units/d2.v1/client_dialog_helpers.h"

/* ADDRESS: GOLD 0x004f74f0 */
/* ADDRESS: GOLDTL 0x004f98e0 */
/* ADDRESS: GOLDDE 0x004e56c0 */
int __cdecl gm_HandleAbbittePrivilege(char* rec, int* ctx)
{
	int action;

	action = *ctx;
	if (action == 3 || action == 1) {
		if (*(char*) (rec + 2) == 6) {
			io_FormatTextBuffer(&ctx[5], (int) &str_fmt_s, 0x1de9);
		}
		if (*(char*) (rec + 0x166) != 0x18) {
			return 1;
		}
		if (*(unsigned int*) (rec + 0x1c8) & 0x200) {
			return 9;
		}
		if (*ctx == 3) {
			gm_HandleAbbitte(rec, ctx);
		}
		return 2;
	}
	if (action == 4 || action == 2) {
		if (!(*(unsigned int*) (rec + 0x1c8) & 0x100) || !ctx[0x87]) {
			return 1;
		}
		if (*(char*) (*(int*) (ctx + 0x87) + 0x166) != 0x18) {
			return 1;
		}
		if (action == 4) {
			gm_HandleAbbitte(rec, ctx);
			return 10;
		}
		if (*(char*) (rec + 2) == 6) {
			io_FormatTextBuffer(&ctx[5], (int) &str_fmt_s, 0x1de9);
		}
		return 10;
	}
	return 1;
}
