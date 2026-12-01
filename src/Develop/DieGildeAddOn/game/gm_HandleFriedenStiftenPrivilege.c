extern char str_fmt_s[];
void __cdecl io_FormatTextBuffer(void* buffer, int format, ...);
void __cdecl gm_HandleFriedenStiften(void* rec, void* ctx);

/* ADDRESS: GOLD 0x004f7400 */
/* ADDRESS: GOLDTL 0x004f97f0 */
/* ADDRESS: GOLDDE 0x004e55d0 */
int __cdecl gm_HandleFriedenStiftenPrivilege(char* rec, int* ctx)
{
	int action;

	action = *ctx;
	if (action == 3 || action == 1) {
		if (*(char*) (rec + 2) == 6) {
			io_FormatTextBuffer(&ctx[5], (int) &str_fmt_s, 0x1de3);
		}
		if (*(char*) (rec + 0x166) != 0x1b) {
			return 1;
		}
		if (*(unsigned int*) (rec + 0x1c8) & 0x200) {
			return 9;
		}
		if (*ctx == 3) {
			gm_HandleFriedenStiften(rec, ctx);
		}
		return 2;
	}
	if (action == 4 || action == 2) {
		if (!(*(unsigned int*) (rec + 0x1c8) & 0x100) || !ctx[0x87]) {
			return 1;
		}
		if (*(char*) (*(int*) (ctx + 0x87) + 0x166) != 0x1b) {
			return 1;
		}
		if (action == 4) {
			gm_HandleFriedenStiften(rec, ctx);
			return 10;
		}
		if (*(char*) (rec + 2) == 6) {
			io_FormatTextBuffer(&ctx[5], (int) &str_fmt_s, 0x1de3);
		}
		return 10;
	}
	return 1;
}
