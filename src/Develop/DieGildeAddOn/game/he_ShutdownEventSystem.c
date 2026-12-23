#include "Develop/DieGildeAddOn/game/game_data.h"

#if defined(REBREW_GOLD)
/* The Gold linker folded equal functions. */
#define he_EventShutdownPostFreeNoop am_RunBuergermeisterUpgrade
#define he_EventShutdownPreCoreNoop am_RunBuergermeisterUpgrade
#define he_ShutdownCoreActionHandlers am_RunBuergermeisterUpgrade
#endif

/* ADDRESS: GOLDDETL 0x0052bc00 */
/* ADDRESS: GOLDDE 0x0053d5d0 */
int he_ShutdownEventSystem(void)
{
	he_FreeAllActions();
	if (he_EventShutdownPostFreeNoop() != 0) {
		return 1;
	}
	if (he_EventShutdownPreCoreNoop() != 0) {
		return 1;
	}
	return he_ShutdownCoreActionHandlers() != 0;
}
