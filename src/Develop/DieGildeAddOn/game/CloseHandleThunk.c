#include <windows.h>

/* ADDRESS: GOLDTL 0x005386b0 */
BOOL CloseHandleThunk(HANDLE h)
{
	return CloseHandle(h);
}
