#include "Develop/DieGildeAddOn/game/game_data.h"


int sb_LoadLocalizedSampleBank(void);

/* ADDRESS: GOLDDE 0x004d1460 */
int sb_LoadLocalizedSampleBankIfAllowed(void)
{
	if (*&cut_SkipMode != 0) {
		return 0;
	}
	return sb_LoadLocalizedSampleBank();
}
