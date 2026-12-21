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

#define MAXV(a, b) (((a) > (b)) ? (a) : (b))
#define MINV(a, b) (((a) < (b)) ? (a) : (b))

/* ADDRESS: GOLDTL 0x00491000 */
/* ADDRESS: GOLDDETL 0x0047feb0 */
/* ADDRESS: GOLDDE 0x00491a40 */
int ai_EvaluateLaw0x0b(Ent* e, int unused, int* out)
{
	GM_LAW_ENTRY st;
	int r;
	int d;
	int x;
	int c;

	r = gm_MapEntityStatRange(e->job);
	gm_GetLawEntry(0xb, &st);
	d = st.maximum - st.minimum;
	if (r == 7) {
		x = ((e->mood - 2.0) * d + st.minimum);
		c = MINV(MAXV(st.minimum, x), st.maximum);
		if (c > st.value) {
			*out = c;
			return 1;
		}
	}
	else {
		x = ((3.0f - e->mood) * d + st.minimum);
		c = MINV(MAXV(st.minimum, x), st.maximum);
		if (c < st.value) {
			*out = c;
			return 1;
		}
	}
	return 0;
}
