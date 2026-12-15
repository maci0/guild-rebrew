#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/Msx/msx.h"
typedef void(__stdcall* AIL_LAST_ERROR_FN)(void);
__declspec(dllimport) int __stdcall AIL_set_sample_file(int, int, int);
extern AIL_LAST_ERROR_FN imp_AIL_last_error;

/* ADDRESS: GOLDTL 0x0042a580 */
int msx_SetSampleFile(int sampleHandle, int fileData)
{
	int result = 0;

	if (msx_Initialized != 0) {
		if (msx_FindSampleHandleIndex(sampleHandle) >= 0) {
			if (AIL_set_sample_file(sampleHandle, fileData, 0) == 0) {
				result = -1;
			}
			imp_AIL_last_error();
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
