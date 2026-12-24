#include "Develop/DieGildeAddOn/game/game_data.h"
__declspec(dllimport) int __stdcall AIL_set_stream_volume(int, int);

int msx_FindStreamIndex(int);
typedef int(__stdcall* f)(int, int);

/* ADDRESS: GOLDDETL 0x00425340 */
/* ADDRESS: GOLDTL 0x0042ae10 */
/* ADDRESS: GOLD 0x0042c050 */
/* ADDRESS: GOLDDE 0x0042c050 */
int msx_SetStreamVolume(int streamHandle, int volume)
{
	int r = 0;

	if (*&msx_Initialized != 0) {
		if (msx_FindStreamIndex(streamHandle) >= 0) {
			AIL_set_stream_volume(streamHandle, volume);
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
