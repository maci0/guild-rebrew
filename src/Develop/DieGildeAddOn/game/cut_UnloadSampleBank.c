#include "Develop/DieGildeAddOn/game/game_data.h"


int sb_ReleaseSampleBank(void);

/* ADDRESS: GOLDDE 0x004d1480 */
int cut_UnloadSampleBank(void)
{
	if (*&cut_SkipMode != 0) {
		return 0;
	}
	return sb_ReleaseSampleBank();
}
