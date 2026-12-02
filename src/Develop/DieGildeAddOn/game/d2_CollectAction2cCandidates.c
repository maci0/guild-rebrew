#include "Develop/DieGildeAddOn/game/game_timestamp.h"


#pragma pack(push, 2)
// SIZE 0xe






#pragma pack(pop)

// SIZE 0x38
typedef struct {
	unsigned short* house;
	char pad4[0x28];
	int role;
	int value;
	int task;
} Action2cCandidate;

#include "Develop/client_types.h"
extern pos14_7f4c00 gm_GameTime;

char* __cdecl he_StartHandlungSearch(int, int, int);
char* __cdecl he_fn_Handlung(void);
unsigned short* __cdecl gm_LookupEntityRecordById(int);
int __cdecl d2_BuildPersonStatusDesc(Action2cCandidate* s);
int __cdecl gm_MatchesTargetFilter(unsigned short, unsigned short, unsigned char*, int);

/* ADDRESS: GOLDDE 0x005ad5c0 */
int __cdecl d2_CollectAction2cCandidates(unsigned short* who, unsigned int max, Action2cCandidate* out, int kind)
{
	int result;
	int mindays;
	unsigned short* ps[6];
	int role[6];
	char* t;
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
			if ((p = gm_LookupEntityRecordById(*(int*) (t + 0xac))) == 0) {
				continue;
			}
			if (p == who) {
				found = 1;
			}
			if ((p = gm_LookupEntityRecordById(*(int*) (t + 0xb0))) == 0) {
				continue;
			}
			if (p == who) {
				found = 1;
			}
			if ((p = gm_LookupEntityRecordById(*(int*) (t + 0xb4))) == 0) {
				continue;
			}
			if (p == who) {
				found = 1;
			}
			if ((p = gm_LookupEntityRecordById(*(int*) (t + 0xb8))) == 0) {
				continue;
			}
			if (p == who) {
				found = 1;
			}
			if ((p = gm_LookupEntityRecordById(*(int*) (t + 0xbc))) == 0) {
				continue;
			}
			n = 5;
			if (p == who) {
				found = 1;
			}
			if ((p = gm_LookupEntityRecordById(*(int*) (t + 0xc0))) != 0) {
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
		if (*(int*) (t + 0xc5) - (*(GAME_TIMESTAMP*)&gm_GameTime).unit_0 > mindays) {
			continue;
		}
		if ((ps[0] = gm_LookupEntityRecordById(*(int*) (t + 0xac))) == 0) {
			continue;
		}
		role[0] = 0;
		if (ps[0] == who) {
			found = 1;
		}
		if ((ps[1] = gm_LookupEntityRecordById(*(int*) (t + 0xb0))) == 0) {
			continue;
		}
		role[1] = 1;
		if (ps[1] == who) {
			found = 1;
		}
		if ((ps[2] = gm_LookupEntityRecordById(*(int*) (t + 0xb4))) == 0) {
			continue;
		}
		role[2] = 2;
		if (ps[2] == who) {
			found = 1;
		}
		if ((ps[3] = gm_LookupEntityRecordById(*(int*) (t + 0xb8))) == 0) {
			continue;
		}
		role[3] = 3;
		if (ps[3] == who) {
			found = 1;
		}
		if ((ps[4] = gm_LookupEntityRecordById(*(int*) (t + 0xbc))) == 0) {
			continue;
		}
		role[4] = 3;
		if (ps[4] == who) {
			found = 1;
		}
		if ((ps[5] = gm_LookupEntityRecordById(*(int*) (t + 0xc0))) != 0) {
			role[5] = 4;
			if (ps[5] == who) {
				found = 1;
			}
		}
		if (!found) {
			continue;
		}
		mindays = *(int*) (t + 0xc5) - (*(GAME_TIMESTAMP*)&gm_GameTime).unit_0;
		o = out;
		for (i = 0, k = 0; i < 6 && (unsigned int) i < max; i++) {
			if (ps[i] != 0) {
				o->house = ps[i];
				o->role = role[i];
				o->task = *(int*) (t + 4);
				d2_BuildPersonStatusDesc(o);
				o->value = gm_MatchesTargetFilter(*who, *o->house, kind, 0);
				k++;
				o++;
			}
		}
		result = k;
	}
	return result;
}
