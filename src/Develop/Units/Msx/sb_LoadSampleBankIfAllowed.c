#include "Develop/DieGildeAddOn/game/game_data.h"
int sb_LoadSampleBank(void);

int sb_LoadSampleBankIfAllowed(void)
{
	if (cut_SkipMode != 0) {
		return 0;
	}
	return sb_LoadSampleBank();
}
