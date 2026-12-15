#include "Develop/DieGildeAddOn/game/client_method_registry.h"
#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/DieGildeAddOn/game/studium_method_records.h"
typedef struct Blk24 {
	unsigned char kind;
	char pad1[3];
	int a;
	int b;
	int c;
	int d;
	float f;
} Blk24;
/* SIZE 0x18 */

typedef struct Share {
	int amount;
	int kind;
	int goal;
} Share;
/* SIZE 0xc */

typedef struct Rec6 {
	unsigned char c[6];
} Rec6;
/* SIZE 0x6 */

#define MAXV(a, b) (((a) > (b)) ? (a) : (b))

extern unsigned char gm_ActiveTownIndex;

ENTITY_SLOT* gm_LookupEntityRecordById(int id);
int gm_IsNpcEntityState(unsigned char* p);
void gm_CalcStudiumOffers(char* e, Share* out);
Rec6 gm_GetStatRecord(int idx);
unsigned short gm_RandomMod(int n);
int gm_GetSeasonTreasury(char* e, unsigned char b);

/* r[] is block-scoped so it shares the slot of the Rec6 return temporary.
 * `p[8] > 0` on the unsigned byte gives the reference's jbe. */
/* ADDRESS: GOLDDE 0x0048f850 */
int ai_StartStudium(int a1, char* actor, int a3, Blk24* o1, Blk24* o2)
{
	Share sh[3];
	Rec6 s;
	ENTITY_SLOT* p;
	unsigned char* best;
	int i;
	int k;
	STUDIUM_REQUEST* study_request;
	STUDIUM_DETAILS* study_details;

	if (a3 != 0) {
		return 0;
	}
	if (a1 != 0) {
		return 0;
	}
	if (actor[2] != 5) {
		p = gm_LookupEntityRecordById(*(int*) (actor + 0x5c));
		if (p != 0) {
			if (p->entity_state.u8 == 5 || p->entity_state.u8 == 6 || p->entity_state.u8 == 7) {
				return 0;
			}
			if (p->gender.u8 == 0 && gm_IsNpcEntityState((unsigned char*) p) != 0) {
				return 0;
			}
		}
	}
	best = 0;
	for (i = 0; i < 5; i++) {
		p = gm_LookupEntityRecordById(((int*) (actor + 0x68))[i]);
		if (p != 0 && p->health.u8 > 0 && p->age.u8 != 0 && !(p->f_1c8.s32 & 0x10000)) {
			if (best == 0 || p->profession_type > ((ENTITY_SLOT*) best)->profession_type) {
				best = p;
			}
		}
	}
	if (best == 0) {
		return 0;
	}
	gm_CalcStudiumOffers(actor, sh);
	s = gm_GetStatRecord(best[0x164]);
	{
		float r[3];

		for (i = 0; i < 3; i++) {
			r[i] = best[0x80 + sh[i].kind] / MAXV((float) s.c[sh[i].kind], 1.0f) +
				   best[0x80 + sh[i].goal] / MAXV((float) s.c[sh[i].goal], 1.0f);
		}
		if (gm_RandomMod(2) != 0) {
			k = r[0] > r[1] ? 0 : 1;
			if (!(r[k] > r[2])) {
				k = 2;
			}
		}
		else {
			k = r[0] < r[1] ? 0 : 1;
			if (!(r[k] < r[2])) {
				k = 2;
			}
		}
	}
	if (gm_GetSeasonTreasury(actor, gm_ActiveTownIndex) < sh[k].amount * 10) {
		return 0;
	}
	study_request = (STUDIUM_REQUEST*) o1;
	study_details = (STUDIUM_DETAILS*) o2;
	study_request->kind = 7;
	study_request->student_entity_id = ((ENTITY_SLOT*) best)->entity_id.s32;
	study_request->amount = sh[k].amount;
	study_details->kind = 0xe;
	study_details->stat_id = sh[k].kind;
	study_details->goal_stat_id = sh[k].goal;
	return 0x3b;
}
