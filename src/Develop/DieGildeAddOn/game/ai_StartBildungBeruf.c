#include "Develop/DieGildeAddOn/game/client_method_registry.h"
typedef struct {
	unsigned char values[6];
} AI_STAT_RECORD;

typedef struct {
	unsigned char mode;
	unsigned char pad0[3];
	int f1;
	int f2;
	int f3;
	int f4;
	int f5;
} AI_METHOD_OUT;

#include "Develop/DieGildeAddOn/game/client_method_selector.h"
AI_STAT_RECORD gm_GetStatRecord(int id);
int he_StartHandlungSearch(int a, ...);
unsigned short gm_RandomMod(int a);
int gm_GetCitySkillAverage(int a);
int gm_CheckPrivilege(int a, char* obj, int* frame);
int gm_QueryEntities(int container_id, int arg_count, int filter_kind, int filter_word_2);

/* ADDRESS: GOLD 0x00496600 */
/* ADDRESS: GOLDTL 0x00495fe0 */
/* ADDRESS: GOLDDETL 0x00484a80 */
/* ADDRESS: GOLDDE 0x00496610 */
int ai_StartBildungBeruf(int unused, char* obj, int busy, int* action_request, int* secondary_request)
{
	struct { int second, best, score; } indices;
	union {
		struct {
			AI_METHOD_OUT extra, action;
		} msg;
		struct {
			unsigned int values[6];
			float ratios[6];
		} arr;
	} u;
	int sel;
	int best_is_eligible;
	int best_skill_score;
	struct { AI_STAT_RECORD stats; unsigned int prices[5]; } skills;
	unsigned int loop;
	int kind;
	int r;
	float bonus;

	struct { int privileges[5]; int eligible[5]; } checks;
	int frame[0x88];

	(void) unused;
	best_skill_score = 0;

	indices.score = 0;

	checks.privileges[0] = 0x3a;
	checks.privileges[1] = 0x1a;
	checks.privileges[2] = 0x17;
	checks.privileges[3] = 0x18;
	checks.privileges[4] = 0x19;
	if (busy != 0) {
		return 0;
	}
	if (obj[0x164] == 0) {
		u.msg.action.mode = 0xe;
		u.msg.action.f1 = 0;
		u.msg.action.f2 = 0;

		u.msg.extra.mode = 0;
		u.msg.extra.f1 = 0;
		u.msg.extra.f2 = 0;
		r = ai_SelectBestMethod(5, *(unsigned short*) obj, 0, &u.msg.action, &u.msg.extra);
		if (r != 0) {
			*(AI_METHOD_OUT*) action_request = u.msg.action;
			*(AI_METHOD_OUT*) secondary_request = u.msg.extra;
		}
		return r;
	}

	skills.stats = gm_GetStatRecord((unsigned char) obj[0x164]);
	if (*(int*) (obj + 0x170) == 0 && obj[2] != 3) {
		u.msg.action.mode = 0;
		u.msg.action.f1 = 0;
		u.msg.action.f2 = 0;
		u.msg.action.f5 = 0x3f28f5c3;

		u.msg.extra.mode = 0;
		u.msg.extra.f1 = 0;
		u.msg.extra.f2 = 0;
		r = ai_SelectBestMethod(4, *(unsigned short*) obj, 1, &u.msg.action, &u.msg.extra);
		if (r != 0) {
			*(AI_METHOD_OUT*) action_request = u.msg.action;
			*(AI_METHOD_OUT*) secondary_request = u.msg.extra;
		}
		return r;
	}
	r = he_StartHandlungSearch(2, 2, *(unsigned short*) obj, 0, 0x60);
	if (r != 0) {
		return 0;
	}
	indices.best = (unsigned short) gm_RandomMod(5);
	indices.second = (unsigned short) gm_RandomMod(5);
	for (loop = 0; loop < 5; loop++) {
		for (kind = 0; kind < 0x88; kind++) {
			frame[kind] = 0;
		}
		frame[0] = 1;
		if ((int) skills.stats.values[loop] > best_skill_score) {
			if (best_skill_score > 0) {
				indices.second = indices.best;
				indices.score = best_skill_score;
			}
			indices.best = loop;
			best_skill_score = skills.stats.values[loop];
		}
		else if ((int) skills.stats.values[loop] > indices.score) {
			indices.second = loop;
			indices.score = skills.stats.values[loop];
		}
		checks.eligible[loop] = 1;
		u.arr.values[loop] = gm_GetCitySkillAverage(loop) & 0xff;
		if (u.arr.values[loop] == 0) {
			u.arr.values[loop] = 0xfc;
		}
		r = gm_CheckPrivilege(checks.privileges[loop], obj, frame);
		if ((r & 2) != 0) {
			bonus = -1.0f;
		}
		else {
			bonus = 0.0f;
		}
		if ((unsigned char) obj[loop + 0x80] < 0x2a) {
			skills.prices[loop] = 1;
		}
		else if ((unsigned char) obj[loop + 0x80] < 0x54) {
			skills.prices[loop] = 2;
		}
		else if ((unsigned char) obj[loop + 0x80] < 0x7e) {
			skills.prices[loop] = 4;
		}
		else if ((unsigned char) obj[loop + 0x80] < 0xa8) {
			skills.prices[loop] = 6;
		}
		else if ((unsigned char) obj[loop + 0x80] < 0xd2) {
			skills.prices[loop] = 9;
		}
		else {
			skills.prices[loop] = 0xc;
		}
		skills.prices[loop] = (skills.prices[loop] + bonus);
		if (skills.prices[loop] > *(unsigned int*) (obj + 0x194)) {
			checks.eligible[loop] = 0;
		}
		else if ((float) (unsigned char) obj[loop + 0x80] == 252.0f) {
			checks.eligible[loop] = 0;
		}
		else {
			u.arr.ratios[loop] = (float) (unsigned char) obj[loop + 0x80] / (float) u.arr.values[loop];
		}
	}
	sel = indices.best;
	best_is_eligible = checks.eligible[sel];
	r = checks.eligible[indices.second] + best_is_eligible;
	if (r == 0) {
		u.msg.action.mode = 0xf;
		u.msg.action.f1 = 0;
		u.msg.action.f2 = 0;
		u.msg.extra.mode = 0;
		u.msg.extra.f1 = 0;
		u.msg.extra.f2 = 0;
		r = ai_SelectBestMethod(5, *(unsigned short*) obj, 0, &u.msg.action, &u.msg.extra);
		if (r != 0) {
			*(AI_METHOD_OUT*) action_request = u.msg.action;
			*(AI_METHOD_OUT*) secondary_request = u.msg.extra;
		}
		return r;
	}
	if (r != 0) {
		if (r == 2) {
			if (gm_RandomMod(r) == 0) {
				sel = indices.second;
			}
		}
		else {
			if (best_is_eligible == 0) {
				sel = indices.second;
			}
		}
		if (obj[2] == 3) {
			if (sel == 4 && (obj[0x1e8] & 4) == 0) {
				return 0;
			}
			else if (sel == 3 && (obj[0x1e8] & 8) == 0) {
				return 0;
			}
			else if (sel == 2 && (obj[0x1e8] & 2) == 0) {
				return 0;
			}
		}
		else if (sel > 1) {
			if (sel == 4) {
				kind = 0x15;
			}
			else {
				kind = (sel == 3) ? 0x17 : 0x14;
			}
			r = gm_QueryEntities(*(int*) (*(int*) (obj + 0x170) + 0x5d), 1, 0, kind);
			if (r == 0) {
				u.msg.action.mode = 2;
				u.msg.action.f1 = kind;
				u.msg.action.f2 = 1;
				u.msg.action.f5 = 0x3ee147ae;

				u.msg.extra.mode = 4;
				u.msg.extra.f1 = *(int*) (*(int*) (obj + 0x170) + 1);
				u.msg.extra.f2 = 1;
				r = ai_SelectBestMethod(5, *(unsigned short*) obj, 1, &u.msg.action, &u.msg.extra);
				if (r != 0) {
					*(AI_METHOD_OUT*) action_request = u.msg.action;
					*(AI_METHOD_OUT*) secondary_request = u.msg.extra;
				}
				return r;
			}
		}
	}
	*(unsigned char*) action_request = 0xe;
	action_request[1] = sel;
	action_request[4] = skills.prices[sel];
	return 5;
}
