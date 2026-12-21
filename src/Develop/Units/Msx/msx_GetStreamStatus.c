#include "Develop/Units/Msx/msx.h"
typedef int(__stdcall* MSX_STREAM_STATUS_FN)(int);
extern MSX_STREAM_STATUS_FN imp_AIL_stream_status;

#include "Develop/DieGildeAddOn/game/game_data.h"

/* ADDRESS: GOLDDETL 0x00425400 */
/* ADDRESS: GOLD 0x0042c110 */
/* ADDRESS: GOLDTL 0x0042af10 */
/* ADDRESS: GOLDDE 0x0042c110 */
int msx_GetStreamStatus(int streamIdArg)
{
	if (msx_Initialized != 0) {
		if (msx_FindStreamIndex(streamIdArg) >= 0) {
			return imp_AIL_stream_status(streamIdArg);
		}
	}
	return -1;
}
