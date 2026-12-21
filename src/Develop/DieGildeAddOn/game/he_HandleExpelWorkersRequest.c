/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"

#include "Develop/DieGildeAddOn/game/spiel.h"
/* clang-format on */
void io_FormatTextBuffer(void*, int, ...);

/* ADDRESS: GOLDDETL 0x004e6310 */
/* ADDRESS: GOLDDE 0x004f8140 */
int he_HandleExpelWorkersRequest(unsigned char* entity, int* context)
{
	int result;

	result = 2;
	if ((*context == 3 || *context == 1) && entity[0x166] != 0 && entity[0x166] <= 0x1b) {
		if (*context == 3 && entity[2] == 6) {
			return d2_ShowExpelWorkersDialog(entity, context);
		}
		if (*context == 1 && entity[2] == 6) {
			io_FormatTextBuffer((char*) context + 0x14, (int) "%s", 0x1e23);
			return 2;
		}
	}
	else {
		result = 1;
	}
	return result;
}
