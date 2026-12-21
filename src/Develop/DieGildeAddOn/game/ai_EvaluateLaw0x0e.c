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

/* ADDRESS: GOLD 0x00491ca0 */
/* ADDRESS: GOLDTL 0x00491270 */
/* ADDRESS: GOLDDETL 0x00480120 */
/* ADDRESS: GOLDDE 0x00491cb0 */
int ai_EvaluateLaw0x0e(Ent* entity, int unused, int* out)
{
	GM_LAW_ENTRY st;
	int r;
	int d;

	r = gm_MapEntityStatRange(entity->job);
	if ((*(int*) &gm_GameTime) < 4) {
		return 0;
	}
	gm_GetLawEntry(0xe, &st);
	d = st.maximum - st.minimum;
	if (r == 9) {
		if (st.value < (int) (d * 0.55f + st.minimum)) {
			*out = st.maximum - gm_RandomMod(6);
			return 1;
		}
	}
	else {
		if (st.value > (int) (d * 0.45f + st.minimum)) {
			*out = st.minimum + gm_RandomMod(6);
			return 1;
		}
	}
	return 0;
}
