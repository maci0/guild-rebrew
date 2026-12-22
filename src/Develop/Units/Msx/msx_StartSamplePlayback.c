#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/Msx/msx.h"
__declspec(dllimport) void __stdcall AIL_start_sample(int);

typedef void(__stdcall* MSX_START_SAMPLE_PROC)(int);

/* Inferred name: validates and starts an allocated sample handle. */
/* ADDRESS: GOLD 0x0042bd30 */
/* ADDRESS: GOLDDE 0x0042bd30 */
int msx_StartSamplePlayback(int sampleHandle)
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
