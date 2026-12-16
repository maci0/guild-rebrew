#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/m_alloc/m_alloc.h"

int sbs_FreeSampleBank(char* set_name);
int sbs_UnloadSoundBanks(char* sample_name);

/* ADDRESS: GOLDTL 0x00425810 */
int sbs_DestroySB(void)
{
	int result = 0;

	if (sbs_BankManager != 0) {
		sbs_FreeSampleBank(0);
		sbs_UnloadSoundBanks(0);
		m_FreeTracked(sbs_BankManager);
		sbs_BankManager = 0;
		sbs_BankCount = result;
	}
	else {
		result = -1;
	}
	return result;
}
