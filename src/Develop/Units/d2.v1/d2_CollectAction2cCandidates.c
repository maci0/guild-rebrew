/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_timestamp.h"


#include "Develop/DieGildeAddOn/game/he_action_record.h"
/* clang-format on */
#pragma pack(push, 2)
/* SIZE 0xe */

#pragma pack(pop)

/* SIZE 0x38 */
typedef struct {
	unsigned short* house;
	char pad4[0x28];
	int role;
	int value;
	int task;
} Action2cCandidate;

/* clang-format off */
#include "Develop/client_types.h"
/* clang-format on */

HE_ACTION_RECORD* he_StartHandlungSearch(int, int, int);
HE_ACTION_RECORD* he_fn_Handlung(void);
unsigned short* gm_LookupEntityRecordById(int);
int d2_BuildPersonStatusDesc(Action2cCandidate* s);
int gm_MatchesTargetFilter(unsigned short, unsigned short, unsigned char*, int);

/* ADDRESS: GOLDDETL 0x005ad5c0 */
/* ADDRESS: GOLDDE 0x005bf7c0 */
int d2_CollectAction2cCandidates(unsigned short* who, unsigned int max, Action2cCandidate* out, int kind)
{
	int result;
	int mindays;
	unsigned short* ps[6];
	int role[6];
	HE_ACTION_RECORD* t;
	Action2cCandidate* o;
	unsigned short* p;
	int found;
	int n;
	int i;
	int k;

	mindays = 200;
	result = 0;
	if (max == 0) {
		for (t = he_StartHandlungSearch(1, 0, 0x2c); t != 0; t = he_fn_Handlung()) {
			found = 0;
			if ((p = gm_LookupEntityRecordById(t->f_ac.s32)) == 0) {
				continue;
			}
			if (p == who) {
				found = 1;
			}
			if ((p = gm_LookupEntityRecordById(t->f_b0)) == 0) {
				continue;
			}
			if (p == who) {
				found = 1;
			}
			if ((p = gm_LookupEntityRecordById(t->f_b4.s32)) == 0) {
				continue;
			}
			if (p == who) {
				found = 1;
			}
			if ((p = gm_LookupEntityRecordById(t->f_b8)) == 0) {
				continue;
			}
			if (p == who) {
				found = 1;
			}
			if ((p = gm_LookupEntityRecordById(t->f_bc)) == 0) {
				continue;
			}
			n = 5;
			if (p == who) {
				found = 1;
			}
			if ((p = gm_LookupEntityRecordById(t->f_c0)) != 0) {
				n = 6;
				if (p == who) {
					found = 1;
				}
			}
			if (found) {
				result += n;
			}
		}
		return result;
	}
	for (t = he_StartHandlungSearch(1, 0, 0x2c); t != 0; t = he_fn_Handlung()) {
		found = 0;
		if (*(int*) (((char*) t) + 0xc5) - (*(GAME_TIMESTAMP*) &gm_GameTime).unit_0 > mindays) {
			continue;
		}
		if ((ps[0] = gm_LookupEntityRecordById(t->f_ac.s32)) == 0) {
			continue;
		}
		role[0] = 0;
		if (ps[0] == who) {
			found = 1;
		}
		if ((ps[1] = gm_LookupEntityRecordById(t->f_b0)) == 0) {
			continue;
		}
		role[1] = 1;
		if (ps[1] == who) {
			found = 1;
		}
		if ((ps[2] = gm_LookupEntityRecordById(t->f_b4.s32)) == 0) {
			continue;
		}
		role[2] = 2;
		if (ps[2] == who) {
			found = 1;
		}
		if ((ps[3] = gm_LookupEntityRecordById(t->f_b8)) == 0) {
			continue;
		}
		role[3] = 3;
		if (ps[3] == who) {
			found = 1;
		}
		if ((ps[4] = gm_LookupEntityRecordById(t->f_bc)) == 0) {
			continue;
		}
		role[4] = 3;
		if (ps[4] == who) {
			found = 1;
		}
		if ((ps[5] = gm_LookupEntityRecordById(t->f_c0)) != 0) {
			role[5] = 4;
			if (ps[5] == who) {
				found = 1;
			}
		}
		if (!found) {
			continue;
		}
		mindays = *(int*) (((char*) t) + 0xc5) - (*(GAME_TIMESTAMP*) &gm_GameTime).unit_0;
		o = out;
		for (i = 0, k = 0; i < 6 && (unsigned int) i < max; i++) {
			if (ps[i] != 0) {
				o->house = ps[i];
				o->role = role[i];
				o->task = t->serial;
				d2_BuildPersonStatusDesc(o);
				o->value = gm_MatchesTargetFilter(*who, *o->house, (unsigned char*) kind, 0);
				k++;
				o++;
			}
		}
		result = k;
	}
	return result;
}
