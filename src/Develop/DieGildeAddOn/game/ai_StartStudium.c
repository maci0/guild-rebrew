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

typedef struct STUDIUM_OFFER {
	int tuition_cost;
	int stat_id;
	int goal_stat_id;
} STUDIUM_OFFER;
/* SIZE 0xc */

typedef struct STUDIUM_STAT_VALUES {
	unsigned char values[6];
} STUDIUM_STAT_VALUES;
/* SIZE 0x6 */

#define MAXV(a, b) (((a) > (b)) ? (a) : (b))

extern unsigned char gm_ActiveTownIndex;

ENTITY_SLOT* gm_LookupEntityRecordById(int id);
int gm_IsNpcEntityState(unsigned char* p);
void gm_CalcStudiumOffers(char* actor_entity, STUDIUM_OFFER* offers);
STUDIUM_STAT_VALUES gm_GetStatRecord(int idx);
unsigned short gm_RandomMod(int n);
int gm_GetSeasonTreasury(char* e, unsigned char b);

/* The block-scoped r shares the stat-record return slot. The unsigned p[8]
 * test matches the reference's jbe. */
/* ADDRESS: GOLDDETL 0x0048f850 */
/* ADDRESS: GOLDDE 0x004a13e0 */
int ai_StartStudium(
	int parent_method,
	char* actor,
	int selection_mode,
	Blk24* study_request_buffer,
	Blk24* study_details_buffer
)
{
	STUDIUM_OFFER offers[3];
	STUDIUM_STAT_VALUES stat_values;
	ENTITY_SLOT* p;
	unsigned char* best_student;
	int i;
	int selected_offer_index;
	STUDIUM_REQUEST* study_request;
	STUDIUM_DETAILS* study_details;

	if (selection_mode != 0) {
		return 0;
	}
	if (parent_method != 0) {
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
	best_student = 0;
	for (i = 0; i < 5; i++) {
		p = gm_LookupEntityRecordById(((int*) (actor + 0x68))[i]);
		if (p != 0 && p->health.u8 > 0 && p->occupation_code.u8 != 0 && !(p->f_1c8.s32 & 0x10000)) {
			if (best_student == 0 || p->profession_type > ((ENTITY_SLOT*) best_student)->profession_type) {
				best_student = (unsigned char*) p;
			}
		}
	}
	if (best_student == 0) {
		return 0;
	}
	gm_CalcStudiumOffers(actor, offers);
	stat_values = gm_GetStatRecord(best_student[0x164]);
	{
		float r[3];

		for (i = 0; i < 3; i++) {
			r[i] = best_student[0x80 + offers[i].stat_id] / MAXV((float) stat_values.values[offers[i].stat_id], 1.0f) +
				   best_student[0x80 + offers[i].goal_stat_id] /
					   MAXV((float) stat_values.values[offers[i].goal_stat_id], 1.0f);
		}
		if (gm_RandomMod(2) != 0) {
			selected_offer_index = r[0] > r[1] ? 0 : 1;
			if (!(r[selected_offer_index] > r[2])) {
				selected_offer_index = 2;
			}
		}
		else {
			selected_offer_index = r[0] < r[1] ? 0 : 1;
			if (!(r[selected_offer_index] < r[2])) {
				selected_offer_index = 2;
			}
		}
	}
	if (gm_GetSeasonTreasury(actor, gm_ActiveTownIndex) < offers[selected_offer_index].tuition_cost * 10) {
		return 0;
	}
	study_request = (STUDIUM_REQUEST*) study_request_buffer;
	study_details = (STUDIUM_DETAILS*) study_details_buffer;
	study_request->kind = 7;
	study_request->student_entity_id = ((ENTITY_SLOT*) best_student)->entity_id.s32;
	study_request->tuition_cost = offers[selected_offer_index].tuition_cost;
	study_details->kind = 0xe;
	study_details->stat_id = offers[selected_offer_index].stat_id;
	study_details->goal_stat_id = offers[selected_offer_index].goal_stat_id;
	return 0x3b;
}
