#include "Develop/DieGildeAddOn/game/game_data.h"

/* ADDRESS: GOLDTL 0x004c7310 */
/* ADDRESS: GOLDDETL 0x004b4b00 */
int cm_ValidateOfficeCandidateCmd(char* p)
{
	return amt_ValidateOfficeCandidate((int*) (p + 0x10)) == 0;
}
