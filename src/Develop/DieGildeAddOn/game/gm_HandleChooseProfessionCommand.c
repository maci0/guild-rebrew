/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */
int d2_RunProfessionSelectDialog(void*, void*);
void io_FormatTextBuffer(void*, int, int);

/* ADDRESS: GOLDDETL 0x004e31c0 */
/* ADDRESS: GOLDDE 0x004f4ff0 */
int gm_HandleChooseProfessionCommand(void* entity, void* context)
{
	int result;

	result = 2;
	if (*(int*) context != 3 && *(int*) context != 1) {
		return 1;
	}
	if (*((char*) entity + 2) != 6 && *((char*) entity + 2) != 5) {
		return 1;
	}
	if (*(int*) context == 3 && *((char*) entity + 2) == 6) {
		result = d2_RunProfessionSelectDialog(entity, context) | 2;
	}
	else if (*(int*) context == 1 && *((char*) entity + 2) == 6) {
		io_FormatTextBuffer((char*) context + 0x14, (int) "%s", 0x1d35);
	}
	return result;
}
