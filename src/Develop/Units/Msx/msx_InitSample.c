#include "Develop/DieGildeAddOn/game/game_data.h"
__declspec(dllimport) void __stdcall AIL_init_sample(int);

int msx_FindSampleHandleIndex(int);
typedef void(__stdcall* AIL_INIT_SAMPLE_FN)(int);

/* ADDRESS: GOLDDETL 0x00424ff0 */
/* ADDRESS: GOLDTL 0x0042a7c0 */
/* ADDRESS: GOLD 0x0042bd00 */
/* ADDRESS: GOLDDE 0x0042bd00 */
int msx_InitSample(int sampleHandle)
{
	int r = 0;

	if (*&msx_Initialized != 0) {
		if (msx_FindSampleHandleIndex(sampleHandle) >= 0) {
			AIL_init_sample(sampleHandle);
		}
		else {
			r = -1;
		}
	}
	else {
		r = -1;
	}
	return r;
}
