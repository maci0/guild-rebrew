/* clang-format off */
#include "Develop/DieGildeAddOn/game/spiel.h"
/* clang-format on */

/* ADDRESS: GOLDDETL 0x004a2b20 */
/* ADDRESS: GOLDDE 0x004b46c0 */
void gm_HasMissionOfficeWithinLimit(char* entity, int holder, int* spec)
{
	ai_FilterCandidateLimit(holder, (unsigned char) entity[0x166] == spec[5], spec[6]);
}
