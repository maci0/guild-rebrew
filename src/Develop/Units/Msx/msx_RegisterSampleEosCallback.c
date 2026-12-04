#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/Msx/msx.h"
typedef int (__stdcall* f)(int, int);

int __cdecl msx_RegisterSampleEosCallback(int sampleHandle, int callback)
{
	int result = 0;

	if (msx_Initialized != 0) {
		if (msx_FindSampleHandleIndex(sampleHandle) >= 0) {
			(*(f*) 0x00662400)(sampleHandle, callback);
		} else {
			result = -1;
		}
	} else {
		result = -1;
	}
	return result;
}
