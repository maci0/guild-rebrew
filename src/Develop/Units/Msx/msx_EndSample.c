#include "Develop/DieGildeAddOn/game/game_data.h"
__declspec(dllimport) void __stdcall AIL_end_sample(int);

int msx_FindSampleHandleIndex(int);
typedef void(__stdcall* AIL_END_SAMPLE_FN)(int);

/* ADDRESS: GOLDDETL 0x00425080 */
/* ADDRESS: GOLDTL 0x0042a880 */
/* ADDRESS: GOLD 0x0042bd90 */
/* ADDRESS: GOLDDE 0x0042bd90 */
int msx_EndSample(int sampleHandle)
{
	int r = 0;

	if (*&msx_Initialized != 0) {
		if (msx_FindSampleHandleIndex(sampleHandle) >= 0) {
			AIL_end_sample(sampleHandle);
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
