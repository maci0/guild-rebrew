/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */
extern char str_s_s_s[];
void io_FormatTextBuffer(void*, int, ...);

/* ADDRESS: GOLDDETL 0x00571680 */
/* ADDRESS: GOLDDE 0x005830f0 */
void d2_FormatWorkerFullName(void* record, void* output)
{
	if (*(int*) ((char*) record + 0x2c) != 0) {
		if (*(int*) ((char*) record + 0x38) == 0) {
			io_FormatTextBuffer(
				output,
				(int) str_s_s_s,
				*(int*) ((char*) record + 0x2c) + 0x253,
				(char*) record + 4,
				(char*) record + 0x14
			);
		}
		else {
			io_FormatTextBuffer(
				output,
				(int) str_s_s_s,
				*(int*) ((char*) record + 0x2c) + 0x27b,
				(char*) record + 4,
				(char*) record + 0x14
			);
		}
	}
	else {
		io_FormatTextBuffer(output, (int) str_s_s, (char*) record + 4, (char*) record + 0x14);
	}
}
