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

#include "Develop/client_types.h"
/* clang-format on */
extern pos14_7f4c00 gm_GameTime;

unsigned short gm_RandomMod(int n);

/* ADDRESS: GOLD 0x00491b10 */
/* ADDRESS: GOLDTL 0x004910e0 */
/* ADDRESS: GOLDDETL 0x0047ff90 */
/* ADDRESS: GOLDDE 0x00491b20 */
int ai_EvaluateLaw0x0c(Ent* entity, int unused, int* out)
{
	GM_LAW_ENTRY st;
	int range;
	int difference;

	range = gm_MapEntityStatRange(entity->job);
	if ((*(int*) &gm_GameTime) < 4) {
		return 0;
	}
	gm_GetLawEntry(0xc, &st);
	difference = st.maximum - st.minimum;
	if (range == 8) {
		if (st.value > (int) (difference * 0.33f + st.minimum)) {
			*out = st.minimum + gm_RandomMod(3);
			return 1;
		}
	}
	else {
		if (st.value < (int) (difference * 0.66f + st.minimum)) {
			*out = st.maximum - gm_RandomMod(3);
			return 1;
		}
	}
	return 0;
}
