#include "Develop/DieGildeAddOn/game/game_data.h"
int msx_FindWaveDriverIndex(char*);

/* ADDRESS: GOLD 0x0042c240 */
/* ADDRESS: GOLDDE 0x00425530 */
/* ADDRESS: GOLDTL 0x0042b180 */
int msx_FindFreeStreamSlot(char* context)
{
	int wave_driver_index;
	int stream_slot_index;

	wave_driver_index = msx_FindWaveDriverIndex(context);
	if (wave_driver_index >= 0 && *(int*) (context + 0x14) < *(int*) (context + 0x18)) {
		for (stream_slot_index = 0; stream_slot_index < *(int*) (context + 0x18); stream_slot_index++) {
			if (msx_StreamHandles[wave_driver_index][stream_slot_index] == 0) {
				return stream_slot_index;
			}
		}
	}
	return -1;
}
