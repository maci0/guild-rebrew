#include "Develop/DieGildeAddOn/game/game_data.h"
__declspec(dllimport) void __stdcall AIL_start_stream(int);

int msx_FindStreamIndex(int);
typedef void(__stdcall* MSX_START_STREAM_FN)(int);

/* ADDRESS: GOLDDETL 0x004252d0 */
/* ADDRESS: GOLDTL 0x0042ad60 */
/* ADDRESS: GOLD 0x0042bfe0 */
/* ADDRESS: GOLDDE 0x0042bfe0 */
int msx_StartStream(int streamHandle)
{
	int result = 0;

	if (*&msx_Initialized != 0) {
		if (msx_FindStreamIndex(streamHandle) >= 0) {
			AIL_start_stream(streamHandle);
		}
		else {
			result = -1;
		}
	}
	else {
		result = -1;
	}
	return result;
}
