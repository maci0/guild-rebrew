#include "Develop/DieGildeAddOn/command/command.h"
/* ADDRESS: GOLDTL 0x004c48f0 */
/* ADDRESS: GOLDDE 0x004c3f80 */
/* ADDRESS: GOLDDETL 0x004b2300 */
int gm_GetGameSpeedSetting(void)
{
#if defined(REBREW_GOLD)
	return *(int*) cm_GameSpeedSetting;
#else
	return *(int*) cm_GameSpeedSetting;
#endif
}
