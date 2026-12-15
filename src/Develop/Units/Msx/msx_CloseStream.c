typedef void(__stdcall* MSX_CLOSE_STREAM_FN)(int);
#include "Develop/DieGildeAddOn/game/game_data.h"
extern MSX_CLOSE_STREAM_FN imp_AIL_close_stream;

int msx_FindStreamDriverIndex(int);
int msx_FindStreamIndex(int);

/* ADDRESS: GOLDDE 0x00425210 */
/* ADDRESS: GOLD 0x0042bf20 */
/* ADDRESS: GOLDTL 0x0042ac40 */
int msx_CloseStream(int streamId)
{
	int r = 0;
	int i;
	int j;

	if (msx_Initialized != 0 && (i = msx_FindStreamDriverIndex(streamId)) >= 0 &&
		(j = msx_FindStreamIndex(streamId)) >= 0) {
		imp_AIL_close_stream(streamId);
		msx_WaveDrivers[i][5]--;
		msx_StreamHandles[i][j] = r;
	}
	else {
		r = -1;
	}
	return r;
}
