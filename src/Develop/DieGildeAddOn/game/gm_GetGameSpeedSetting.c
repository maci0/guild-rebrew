#include "Develop/DieGildeAddOn/command/command.h"
/* ADDRESS: GOLDTL 0x004c48f0 */
int __cdecl gm_GetGameSpeedSetting(void)
{
#if defined(REBREW_GOLD)
	return *(int*) cm_GameSpeedSetting;
#else
	return *(int*) cm_GameSpeedSetting;
#endif
}
