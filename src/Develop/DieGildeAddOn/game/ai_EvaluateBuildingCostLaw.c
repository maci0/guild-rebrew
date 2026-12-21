/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_law.h"
#include "Develop/DieGildeAddOn/game/game_law_record.h"
/* clang-format on */

/* ADDRESS: GOLD 0x004915e0 */
/* ADDRESS: GOLDTL 0x00490bb0 */
/* ADDRESS: GOLDDETL 0x0047fa60 */
/* ADDRESS: GOLDDE 0x004915f0 */
int ai_EvaluateBuildingCostLaw(char* e, int unused, int* out)
{
	GM_LAW_ENTRY info;
	int n;
	int level;

	n = ((*(float*) (e + 0xac) - 2.0f) * 5.0f);
	if (n < 4) {
		level = n;
	}
	else {
		level = 4;
	}
	gm_GetLawEntry(6, &info);
	if (level != info.value) {
		*out = level;
		return 1;
	}
	return 0;
}
