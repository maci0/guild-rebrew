/* clang-format off */
#include <stdlib.h>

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

#define MAXF(a, b) (((a) > (b)) ? (a) : (b))
#define MINF(a, b) (((a) < (b)) ? (a) : (b))

/* ADDRESS: GOLD 0x00491be0 */
/* ADDRESS: GOLDTL 0x004911b0 */
/* ADDRESS: GOLDDETL 0x00480060 */
/* ADDRESS: GOLDDE 0x00491bf0 */
int ai_EvaluateLaw0x0d(Ent* e, int unused, int* out)
{
	GM_LAW_ENTRY st;
	float v;
	int d;
	int x;

	v = MAXF(MINF((3.0f - e->mood) * (*(float*) ((char*) e + 0x1c) * (1.0f / 700.0f)), 1.0f), 0.0f);
	gm_GetLawEntry(0xd, &st);
	d = st.maximum - st.minimum;
	x = (d * v + st.minimum);
	if (abs(x - st.value) > 3) {
		*out = x;
		return 1;
	}
	return 0;
}
