#include "Develop/DieGildeAddOn/game/game_data.h"

void sbs_FreeSampleBank(int);
void sbs_UnloadSoundBanks(int);
void m_FreeTracked(int);

/* ADDRESS: GOLDTL 0x00425810 */
int sbs_DestroySB(void)
{
	int r = 0;

	if ((int) sbs_BankManager != r) {
		sbs_FreeSampleBank(r);
		sbs_UnloadSoundBanks(r);
		m_FreeTracked((int) sbs_BankManager);
		sbs_BankManager = (char*) r;
		sbs_BankCount = r;
	}
	else {
		r = -1;
	}
	return r;
}
