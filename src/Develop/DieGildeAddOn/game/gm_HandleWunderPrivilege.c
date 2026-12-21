#include "Develop/DieGildeAddOn/game/game_data.h"
void io_FormatTextBuffer(void* buffer, int format, ...);
void gm_HandleWunder(void* rec, void* ctx);

/* ADDRESS: GOLD 0x004f76e0 */
/* ADDRESS: GOLDTL 0x004f9ad0 */
/* ADDRESS: GOLDDETL 0x004e58b0 */
/* ADDRESS: GOLDDE 0x004f76e0 */
int gm_HandleWunderPrivilege(char* rec, int* ctx)
{
	int action;

	action = *ctx;
	if (action == 3 || action == 1) {
		if (rec[2] == 6) {
			io_FormatTextBuffer(&ctx[5], (int) &str_fmt_s, 0x1df5);
		}
		if (rec[0x166] != 0x1a) {
			return 1;
		}
		if (*(unsigned int*) (rec + 0x1c8) & 0x200) {
			return 9;
		}
		if (*ctx == 3) {
			gm_HandleWunder(rec, ctx);
		}
		return 2;
	}
	if (action == 4 || action == 2) {
		if (!(*(unsigned int*) (rec + 0x1c8) & 0x100) || !ctx[0x87]) {
			return 1;
		}
		if (*(char*) (ctx[0x87] + 0x166) != 0x1a) {
			return 1;
		}
		if (action == 4) {
			gm_HandleWunder(rec, ctx);
			return 10;
		}
		if (rec[2] == 6) {
			io_FormatTextBuffer(&ctx[5], (int) &str_fmt_s, 0x1df5);
		}
		return 10;
	}
	return 1;
}
