#include "Develop/DieGildeAddOn/game/game_data.h"
int __cdecl sb_LoadSampleBank(void);

int __cdecl sb_LoadSampleBankIfAllowed(void)
{
	if (cut_SkipMode != 0) {
		return 0;
	}
	return sb_LoadSampleBank();
}
