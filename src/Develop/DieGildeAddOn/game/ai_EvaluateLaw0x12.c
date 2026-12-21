/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/game/game_law_record.h"

#include "Develop/DieGildeAddOn/game/game_law.h"
/* clang-format on */

/* ADDRESS: GOLD 0x004920b0 */
/* ADDRESS: GOLDTL 0x00491680 */
/* ADDRESS: GOLDDETL 0x00480530 */
/* ADDRESS: GOLDDE 0x004920c0 */
int ai_EvaluateLaw0x12(char* entity, int unused, int* out)
{
	GM_LAW_ENTRY st;
	float w;
	float y;
	float z;
	int job;

	job = gm_MapEntityStatRange(*(unsigned char*) (entity + 0x164));
	w = (*(float*) (entity + 0x100) - 2.0);
	y = (*(float*) (entity + 0xf4) - 2.0) * *(float*) (entity + 0xfc);
	z = (*(float*) (entity + 0x10c) - 2.0) * *(float*) (entity + 0x114);
	if (job == 5 || job == 6) {
		w = w * 1.5f;
	}
	else if (job == 7) {
		w = w * 0.9f;
	}
	gm_GetLawEntry(0x12, &st);
	if (w < 0.5f && st.value == 0) {
		if (!(y > z)) {
			return 0;
		}
		*out = 1;
		return 1;
	}
	if (!(w > 0.5) || st.value != 1 || !(z > y)) {
		return 0;
	}
	*out = 0;
	return st.value;
}
