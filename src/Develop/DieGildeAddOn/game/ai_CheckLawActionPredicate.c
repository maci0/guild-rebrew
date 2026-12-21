#include "Develop/DieGildeAddOn/game/game_law.h"
#include "Develop/DieGildeAddOn/game/game_law_record.h"

/* ADDRESS: GOLDTL 0x004a8b70 */
/* ADDRESS: GOLDDETL 0x00496ec0 */
/* ADDRESS: GOLDDE 0x004a8a50 */
int ai_CheckLawActionPredicate(int unused1, int actor, char* ctx, int unused4, char* out)
{
	GM_LAW_ENTRY st;

	if (gm_GetLawEntry(*(int*) (ctx + 4), &st) && st.check(actor, st.id, (int*) &ctx)) {
		if ((int) ctx != st.value && (int) ctx >= st.minimum && (int) ctx <= st.maximum) {
			out[0] = 0x11;
			*(int*) (out + 4) = st.id;
			*(int*) (out + 8) = (int) ctx;
			return 1;
		}
	}
	return 0;
}
