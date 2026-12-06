#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/DieGildeAddOn/game/game_law.h"
#include "Develop/DieGildeAddOn/game/game_law_record.h"
char* gm_LookupEntityRecordById(int id);
float gm_CalcEntityFavor(unsigned int a0, unsigned int a1, unsigned int a2);

/* ADDRESS: GOLDTL 0x00493ce0 */
/* ADDRESS: GOLDDE 0x00482b30 */
int ai_ChooseProzessSentence(unsigned short* home, char* p)
{
	GM_LAW_ENTRY st;
	int r;
	float f;
	float d;
	char* q;

	r = gm_CalcProzessBasePenalty(p);
	gm_GetLawEntry(0, &st);
	f = (5.0f - st.value) * 0.1f + 0.7f;
	q = gm_LookupEntityRecordById(*(int*) (p + 0x18));
	d = gm_CalcEntityFavor(((ENTITY_SLOT*) q)->entity_index.u16, *home, 1);
	if (!(d > f * 66.666f)) {
		if (d > f * 33.333f) {
			r += 1;
		} else {
			r += 2;
		}
	}
	if (r == 5) {
		if (!q[0x166]) {
			r = 4;
		}
	} else if (r == 7) {
		if ((unsigned char) q[0xd] < 2) {
			r = 6;
		}
	}
	r = r > 0 ? r : 0;
	if (r >= 9) {
		r = 9;
	}
	return r;
}
