#include "Develop/DieGildeAddOn/game/game_data.h"
__declspec(dllimport) void __stdcall AIL_start_sample(int);

int msx_FindSampleHandleIndex(int);
typedef void(__stdcall* MSX_START_SAMPLE_FN)(int);

/* ADDRESS: GOLDDETL 0x00425020 */
/* ADDRESS: GOLDTL 0x0042a7f0 */
int msx_StartSample(int sampleHandle)
{
	int result = 0;

	if (*&msx_Initialized != 0) {
		if (msx_FindSampleHandleIndex(sampleHandle) >= 0) {
			AIL_start_sample(sampleHandle);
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
