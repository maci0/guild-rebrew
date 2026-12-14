#include "Develop/DieGildeAddOn/game/game_data.h"
__declspec(dllimport) void __stdcall AIL_start_sample(int);

int msx_FindSampleHandleIndex(int);
typedef void(__stdcall* MSX_START_SAMPLE_FN)(int);

/* ADDRESS: GOLDDE 0x00425020 */
int msx_StartSample(int a1)
{
	int r = 0;

	if (*&msx_Initialized != 0) {
		if (msx_FindSampleHandleIndex(a1) >= 0) {
			AIL_start_sample(a1);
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
