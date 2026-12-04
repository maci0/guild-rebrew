#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Unassigned/unassigned.h"
__declspec(dllimport) void __stdcall AIL_start_sample(int);


typedef void (__stdcall* MSX_START_SAMPLE_PROC)(int);

/* Inferred name: validates and starts an allocated sample handle. */
int __cdecl msx_StartSamplePlayback(int a1)
{
	int r = 0;

	if (*&msx_Initialized != 0) {
		if (msx_FindSampleIndex(a1) >= 0) {
			AIL_start_sample(a1);
		} else {
			r = -1;
		}
	} else {
		r = -1;
	}
	return r;
}
