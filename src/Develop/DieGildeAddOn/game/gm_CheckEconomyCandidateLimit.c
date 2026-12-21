/* clang-format off */
#include "Develop/client_types.h"
#include "Develop/DieGildeAddOn/game/spiel.h"
/* clang-format on */
extern pos14_7f4c00 gm_GameTime;

double gm_GetCityStatsSummary(float*);

/* ADDRESS: GOLDDETL 0x004a3220 */
/* ADDRESS: GOLDDE 0x004b4dc0 */
int gm_CheckEconomyCandidateLimit(int entity, int cmd, char* spec)
{
	float buf[10];

	if ((*(int*) &gm_GameTime) < 10) {
		return 0;
	}
	gm_GetCityStatsSummary(buf);
	if (*(int*) (spec + 0x14) < buf[6]) {
		return ai_FilterCandidateLimit(cmd, 0, *(int*) (spec + 0x18));
	}
	return ai_FilterCandidateLimit(cmd, 1, *(int*) (spec + 0x18));
}
