#include "Develop/DieGildeAddOn/game/client_method_registry.h"
#include "Develop/DieGildeAddOn/game/game_law.h"
#include "Develop/DieGildeAddOn/game/game_law_record.h"

/* ADDRESS: GOLD 0x0049d4a0 */
/* ADDRESS: GOLDTL 0x0049cee0 */
/* ADDRESS: GOLDDE 0x0048b920 */
int ai_ScoreBeleidigen(float* o1, float* o2, int method_index, char* entity, int skip, int a6, int a7)
{
	GM_LAW_ENTRY st;

	if (skip) {
		*o1 = -1.0e30f;
		*o2 = -1.0e30f;
		return 0;
	}
	*o1 = 0;
	*o2 = 0;
	gm_GetLawEntry(4, &st);
	if (st.value) {
		return ai_ComputeActionScore(o1, o2, method_index, entity, &st);
	}
	return ai_ComputeBaseActionScore(o1, o2, method_index, entity, 0, (void*) a6, (void*) a7);
}
