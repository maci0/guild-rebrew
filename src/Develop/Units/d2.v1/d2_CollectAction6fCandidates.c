/* clang-format off */
#include <string.h>

#include "Develop/DieGildeAddOn/game/he_action_record.h"
/* clang-format on */
typedef struct {
	unsigned short* house;
	char pad4[0x28];
	int role;
	int value;
	int task;
} Action6fCandidate;
/* SIZE 0x38 */

HE_ACTION_RECORD* he_StartHandlungSearch(int, int, int);
HE_ACTION_RECORD* he_fn_Handlung(void);
unsigned short* gm_LookupEntityRecordById(int);
int d2_BuildPersonStatusDesc(Action6fCandidate*);
int gm_MatchesTargetFilter(unsigned short, unsigned short, unsigned char*, int);

/* ADDRESS: GOLDTL 0x005cba60 */
/* ADDRESS: GOLDDETL 0x005ad4f0 */
/* ADDRESS: GOLDDE 0x005bf6f0 */
int d2_CollectAction6fCandidates(unsigned short* who, unsigned int max, Action6fCandidate* out, int kind)
{
	unsigned short* ps[4];
	HE_ACTION_RECORD* t;
	unsigned short* q;
	int count;
	int i;

	count = 0;
	t = he_StartHandlungSearch(1, 0, 0x6f);
	while (t != 0 && count < 4) {
		if (t->f_ac.s32 == *(int*) (who + 2)) {
			q = gm_LookupEntityRecordById(t->f_b0);
			if (q != 0) {
				ps[count] = q;
				count++;
				t = he_fn_Handlung();
				continue;
			}
		}
		t = he_fn_Handlung();
	}

	if (max != 0) {
		memset(out, 0, max * 0x38);
		for (i = 0; i < (max < (unsigned int) count ? max : count); i++, out++) {
			out->house = ps[i];
			d2_BuildPersonStatusDesc(out);
			out->value = gm_MatchesTargetFilter(*who, *out->house, (unsigned char*) kind, 0);
		}
	}
	return count;
}
