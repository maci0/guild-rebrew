/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */
#if defined(REBREW_GOLD)
extern int cut_SkipMode;
#endif

int sb_ReleaseSampleBank(void);
#if defined(REBREW_GOLD)
#endif

/* ADDRESS: GOLD 0x004e3290 */
/* ADDRESS: GOLDDETL 0x004d1480 */
/* ADDRESS: GOLDDE 0x004e3290 */
int cut_UnloadSampleBank(void)
{
	if (*&cut_SkipMode != 0) {
		return 0;
	}
	return sb_ReleaseSampleBank();
}
