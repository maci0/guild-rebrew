__declspec(dllimport) void __stdcall AIL_resume_sample(int);
#include "Develop/DieGildeAddOn/game/game_data.h"
int msx_FindSampleHandleIndex(int sample_handle);

/* ADDRESS: GOLDTL 0x0042a850 */
/* ADDRESS: GOLDDETL 0x00425050 */
/* ADDRESS: GOLD 0x0042bd60 */
/* ADDRESS: GOLDDE 0x0042bd60 */
int msx_ResumeSample(int sample_handle)
{
	int resume_result = 0;

	if (msx_Initialized != 0) {
		if (msx_FindSampleHandleIndex(sample_handle) >= 0) {
			AIL_resume_sample(sample_handle);
		}
		else {
			resume_result = -1;
		}
	}
	else {
		resume_result = -1;
	}
	return resume_result;
}
