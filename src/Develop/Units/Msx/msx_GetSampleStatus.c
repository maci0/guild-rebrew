#include "Develop/Units/Msx/msx.h"
typedef int (__stdcall* MSX_SAMPLE_STATUS_FN)(int);
extern MSX_SAMPLE_STATUS_FN imp_AIL_sample_status;


#include "Develop/DieGildeAddOn/game/game_data.h"


/* ADDRESS: GOLDDE 0x00425170 */
int msx_GetSampleStatus(int sampleHandle)
{
	int r = -1;

	if (msx_Initialized != 0 && msx_FindSampleHandleIndex(sampleHandle) >= 0) {
		r = imp_AIL_sample_status(sampleHandle);
	}
	return r;
}
