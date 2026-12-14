#include "Develop/Units/Msx/msx.h"
int atexit(void (*)(void));

/* GOLDDE 0x005cb2d0 is the Miles MSS_auto_cleanup registrar (push callback;
 * call atexit; xor eax,eax; ret), recorded as LIBRARY in library_mss32.h.
 * No game ADDRESS anchor here: the game body is msx_ShutdownMilesAtexit,
 * registered by that library registrar. Kept unanchored pending retire. */
int msx_RegisterAILShutdown(void)
{
	atexit(msx_ShutdownMilesAtexit);
	return 0;
}
