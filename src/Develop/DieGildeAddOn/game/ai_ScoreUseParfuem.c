#include "Develop/DieGildeAddOn/game/client_method_registry.h"
#include "Develop/DieGildeAddOn/game/game_law.h"
#include "Develop/DieGildeAddOn/game/game_law_record.h"

/* ADDRESS: GOLD 0x0049c0c0 */
/* ADDRESS: GOLDTL 0x0049bb00 */
/* ADDRESS: GOLDDE 0x0048a540 */
int ai_ScoreUseParfuem(float* o1, float* o2, int idx, char* entity, int extra_a, int extra_b, char* p)
{
	GM_LAW_ENTRY st;

	*o1 = 0;
	*o2 = 0;
	if (*(int*) (p + 0x10) < 0x1c || *(int*) (p + 0x10) > 0x22) {
		return 0;
	}
	gm_GetLawEntry(0x11, &st);
	if (st.value) {
		return ai_ComputeActionScore(o1, o2, idx, entity, &st);
	}
	return ai_ComputeBaseActionScore(o1, o2, idx, entity, extra_a, (void*) extra_b, p);
}
