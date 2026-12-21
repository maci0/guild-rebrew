/* clang-format off */
#include "Develop/DieGildeAddOn/game/spiel.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */

void io_FormatTextBuffer(void*, int, int);

/* ADDRESS: GOLDDETL 0x004e3240 */
/* ADDRESS: GOLDDE 0x004f5070 */
int he_HandleMedicusRequest(void* entity, void* request)
{
	int mode;

	mode = *(int*) request;
	if (mode == 3 || mode == 1) {
		if ((*((char*) entity + 0x1c8) & 0x40) == 0) {
			if ((double) *(int*) ((char*) entity + 0x24) < -20.0 ||
				(*(int*) ((char*) entity + 0x2c) & 0xfffffff0) != 0) {
				if (mode == 3) {
					return d2_ShowMedicusDialog(entity, request);
				}
				if (mode == 1 && *((char*) entity + 2) == 6) {
					io_FormatTextBuffer((char*) request + 0x14, (int) "%s", 0x1d3a);
				}
				return 2;
			}
		}
	}
	return 1;
}
