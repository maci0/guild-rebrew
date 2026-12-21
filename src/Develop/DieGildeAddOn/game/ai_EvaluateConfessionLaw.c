/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_law_record.h"

#include "Develop/DieGildeAddOn/game/game_law.h"
/* clang-format on */

/* ADDRESS: GOLDTL 0x004907c0 */
/* ADDRESS: GOLDDETL 0x0047f670 */
/* ADDRESS: GOLDDE 0x00491200 */
int ai_EvaluateConfessionLaw(char* entity, int unused, int* out)
{
	GM_LAW_ENTRY st;

	gm_GetLawEntry(2, &st);
	if (entity[0xc] == 0 && st.value == 1) {
		if (*(float*) (entity + 0x1d0) < 0.4f) {
			*out = 2;
		}
		else {
			*out = 0;
		}
		return 1;
	}
	if (entity[0xc] == 1 && st.value == 0) {
		if (*(float*) (entity + 0x1d0) < 0.4f) {
			*out = 2;
		}
		else {
			*out = 1;
		}
		return 1;
	}
	if (st.value == 2 && *(float*) (entity + 0x1d0) > 0.8f) {
		*out = (entity[0xc] != 0);
		return 1;
	}
	return 0;
}
