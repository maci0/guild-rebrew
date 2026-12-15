#include "msx.h"

#include <windows.h>

/* Guarded MSX channel lookup under the global lock: returns 1 when the handle
 * is idle (state 4), and also 1 when the subsystem is not initialised.
 * Native function spans 0x004201a0..0x004201f4 (85 bytes); inventory rows
 * 0x4201a0 (15) and 0x4201af (70) are one function split at the jne target. */
/* ADDRESS: GOLDTL 0x004201a0 */
int msx_IsStreamIdle(void* track)
{
	int stream_handle;

	if (msx_TrackDriver == 0) {
		return 1;
	}
	EnterCriticalSection(&msx_TrackLock);
	stream_handle = ((Chan_14cc460*) track)->handle;
	if (stream_handle != 0) {
		if (msx_GetStreamStatus(stream_handle) == 4) {
			LeaveCriticalSection(&msx_TrackLock);
			return 1;
		}
	}
	LeaveCriticalSection(&msx_TrackLock);
	return 0;
}
