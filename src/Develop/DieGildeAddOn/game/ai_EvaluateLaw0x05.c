/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_law_record.h"
/* clang-format on */

typedef struct Ent {
	char pad0[0xac];
	float mood;
	char padb0[0x164 - 0xb0];
	unsigned char job;
} Ent;
/* SIZE 0x165 */

/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_law.h"
#include "Develop/DieGildeAddOn/game/spiel.h"
/* clang-format on */

/* ADDRESS: GOLDTL 0x00490b20 */
/* ADDRESS: GOLDDETL 0x0047f9d0 */
/* ADDRESS: GOLDDE 0x00491560 */
int ai_EvaluateLaw0x05(Ent* entity, int unused, int* out)
{
	GM_LAW_ENTRY st;
	int target;
	int clamped;
	int jobCategory;

	target = ((3.0f - entity->mood) * 5.0f);
	if (target < 4) {
		clamped = target;
	}
	else {
		clamped = 4;
	}
	jobCategory = gm_MapEntityStatRange(entity->job);
	if ((jobCategory == 8 || jobCategory == 9) && clamped > 1) {
		clamped = 1;
	}
	gm_GetLawEntry(5, &st);
	if (clamped != st.value) {
		*out = clamped;
		return 1;
	}
	return 0;
}
