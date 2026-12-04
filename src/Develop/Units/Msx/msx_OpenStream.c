#include "Develop/DieGildeAddOn/game/game_data.h"

int __cdecl msx_FindWaveDriverIndex(int*);
int __cdecl msx_FindFreeStreamSlot(int*);
typedef int (__stdcall* AILOpenStreamFn)(int, int, int);
typedef void (__stdcall* AILLastErrorFn)(void);
extern AILOpenStreamFn imp_AIL_open_stream;
extern AILLastErrorFn imp_AIL_last_error;

/* ADDRESS: GOLDDE 0x004251a0 */
int __cdecl msx_OpenStream(int* device, int filename, int* outHandle)
{
	int r = 0;
	int i;
	int j;

	if (msx_Initialized != 0 && (i = msx_FindWaveDriverIndex(device)) >= 0 && (j = msx_FindFreeStreamSlot(device)) >= 0) {
		*outHandle = imp_AIL_open_stream(*device, filename, r);
		if (*outHandle != 0) {
			msx_StreamHandles[i][j] = *outHandle;
			device[5]++;
		} else {
			imp_AIL_last_error();
			r = -1;
		}
	} else {
		r = -1;
	}
	return r;
}
