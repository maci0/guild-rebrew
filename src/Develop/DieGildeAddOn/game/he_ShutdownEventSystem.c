#include "Develop/DieGildeAddOn/game/game_data.h"

/* ADDRESS: GOLDDE 0x0052bc00 */
int __cdecl he_ShutdownEventSystem(void)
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
