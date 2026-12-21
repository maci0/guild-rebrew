/* cm_ChkOfficeCandidateGold -- amt_ValidateOfficeCandidate(arg+0x10) == 0. */
#include "Develop/DieGildeAddOn/game/game_data.h"

/* ADDRESS: GOLD 0x004c6780 */
/* ADDRESS: GOLDDE 0x004c6780 */
int cm_ChkOfficeCandidateGold(void* cmd)
{
	return amt_ValidateOfficeCandidate((int*) ((char*) cmd + 0x10)) == 0;
}
