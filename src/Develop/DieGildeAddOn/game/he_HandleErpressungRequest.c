#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d2.v1/d2_gui.h"
void io_FormatTextBuffer(void*, int, int);

/* ADDRESS: GOLDDETL 0x004e3360 */
/* ADDRESS: GOLDDE 0x004f5190 */
int he_HandleErpressungRequest(void* entity, void* request)
{
	int mode;

	mode = *(int*) request;
	if (mode != 3 && mode != 1) {
		return 1;
	}
	if (*(int*) ((char*) entity + 0x1c8) & 0x100) {
		return 1;
	}
	if (mode == 3) {
		d2_RunErpressungDialog(entity, request);
		return 2;
	}
	if (mode == 1 && *((char*) entity + 2) == 6) {
		io_FormatTextBuffer((char*) request + 0x14, (int) "%s", 0x1d54);
	}
	return 2;
}
