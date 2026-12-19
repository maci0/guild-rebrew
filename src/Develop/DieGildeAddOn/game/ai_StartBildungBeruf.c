#include "Develop/DieGildeAddOn/game/client_method_registry.h"
typedef struct {
	unsigned int x;
	unsigned short y;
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
int* gm_GetStatRecord(AI_STAT_RECORD* out, int id);
int he_StartHandlungSearch(int a, ...);
int gm_RandomMod(unsigned short a);
int gm_GetCitySkillAverage(int a);
int gm_CheckPrivilege(int a, char* obj, int* frame);
extern float flt_0_0;
extern float flt_252_0;
int gm_QueryEntities(int container_id, int arg_count, int filter_kind, int filter_word_2);

/* ADDRESS: GOLD 0x00496600 */
/* ADDRESS: GOLDTL 0x00495fe0 */
/* ADDRESS: GOLDDETL 0x00484a80 */
int ai_StartBildungBeruf(int unused, char* obj, int busy, int* action_request, int* secondary_request)
{
	int second_best_skill_index;
	int idx1;
	int second_best_skill_score;
	union {
		AI_METHOD_OUT msg;
		unsigned int values[5];
	} extra;
	union {
		AI_METHOD_OUT msg;
		float ratios[5];
	} action;
	int best_skill_score;
	AI_STAT_RECORD sel;
	AI_STAT_RECORD attributes;
	unsigned int costs[5];
	unsigned int loop;
	int kind;
	int r;
	float bonus;

	int privilege_ids[5];
	int skill_is_eligible[5];
	int frame[0x87];

	(void) unused;
	best_skill_score = 0;

	second_best_skill_score = 0;

	privilege_ids[0] = 0x3a;
	privilege_ids[1] = 0x1a;
	privilege_ids[2] = 0x17;
	privilege_ids[3] = 0x18;
	privilege_ids[4] = 0x19;
	if (busy != 0) {
		return 0;
	}
	if (obj[0x164] == 0) {
		action.msg.mode = 0xe;
		action.msg.f1 = 0;
		action.msg.f2 = 0;

		extra.msg.mode = 0;
		extra.msg.f1 = 0;
		extra.msg.f2 = 0;
		r = ai_SelectBestMethod(5, *(unsigned short*) obj, 0, &action.msg, &extra.msg);
		if (r != 0) {
			for (loop = 0; loop < 6; loop++) {
				action_request[loop] = ((int*) &action.msg)[loop];
			}
			for (loop = 0; loop < 6; loop++) {
				secondary_request[loop] = ((int*) &extra.msg)[loop];
			}
		}
		return r;
	}

	kind = (int) gm_GetStatRecord(&sel, (unsigned char) obj[0x164]);
	attributes.x = ((int*) kind)[0];
	attributes.y = *(unsigned short*) (((int*) kind) + 1);
	if (*(int*) (obj + 0x170) == 0 && obj[2] != 3) {
		action.msg.mode = 0;
		action.msg.f1 = 0;
		action.msg.f2 = 0;
		action.msg.f5 = 0x3f28f5c3;

		extra.msg.mode = 0;
		extra.msg.f1 = 0;
		extra.msg.f2 = 0;
		r = ai_SelectBestMethod(4, *(unsigned short*) obj, 1, &action.msg, &extra.msg);
		if (r != 0) {
			for (loop = 0; loop < 6; loop++) {
				action_request[loop] = ((int*) &action.msg)[loop];
			}
			for (loop = 0; loop < 6; loop++) {
				secondary_request[loop] = ((int*) &extra.msg)[loop];
			}
		}
		return r;
	}
	r = he_StartHandlungSearch(2, 2, *(unsigned short*) obj, 0, 0x60);
	if (r != 0) {
		return 0;
	}
	idx1 = (unsigned short) gm_RandomMod(5);
	second_best_skill_index = (unsigned short) gm_RandomMod(5);
	for (loop = 0; loop < 5; loop++) {
		for (kind = 0; kind < 0x88; kind++) {
			frame[kind] = 0;
		}
		frame[0] = 1;
		if ((int) ((unsigned char*) &attributes.x)[loop] > best_skill_score) {
			if (best_skill_score > 0) {
				second_best_skill_index = idx1;
				second_best_skill_score = best_skill_score;
			}
			idx1 = loop;
			best_skill_score = ((unsigned char*) &attributes.x)[loop];
		}
		else if ((int) ((unsigned char*) &attributes.x)[loop] > second_best_skill_score) {
			second_best_skill_index = loop;
			second_best_skill_score = ((unsigned char*) &attributes.x)[loop];
		}
		skill_is_eligible[loop] = 1;
		extra.values[loop] = gm_GetCitySkillAverage(loop) & 0xff;
		if (extra.values[loop] == 0) {
			extra.values[loop] = 0xfc;
		}
		r = gm_CheckPrivilege(privilege_ids[loop], obj, frame);
		if ((r & 2) != 0) {
			bonus = -1.0f;
		}
		else {
			bonus = 0.0f;
		}
		if ((unsigned char) obj[loop + 0x80] < 0x2a) {
			costs[loop] = 1;
		}
		else if ((unsigned char) obj[loop + 0x80] < 0x54) {
			costs[loop] = 2;
		}
		else if ((unsigned char) obj[loop + 0x80] < 0x7e) {
			costs[loop] = 4;
		}
		else if ((unsigned char) obj[loop + 0x80] < 0xa8) {
			costs[loop] = 6;
		}
		else if ((unsigned char) obj[loop + 0x80] < 0xd2) {
			costs[loop] = 9;
		}
		else {
			costs[loop] = 0xc;
		}
		costs[loop] = (costs[loop] + bonus);
		if (costs[loop] > *(unsigned int*) (obj + 0x194)) {
			skill_is_eligible[loop] = 0;
		}
		else if ((float) (unsigned char) obj[loop + 0x80] == 252.0f) {
			skill_is_eligible[loop] = 0;
		}
		else {
			action.ratios[loop] = (float) (unsigned char) obj[loop + 0x80] / (float) extra.values[loop];
		}
	}
	r = skill_is_eligible[second_best_skill_index] + skill_is_eligible[idx1];
	if (r == 0) {
		action.msg.mode = 0xf;
		action.msg.f1 = 0;
		action.msg.f2 = 0;
		extra.msg.mode = 0;
		extra.msg.f1 = 0;
		extra.msg.f2 = 0;
		r = ai_SelectBestMethod(5, *(unsigned short*) obj, 0, &action.msg, &extra.msg);
		if (r != 0) {
			for (loop = 0; loop < 6; loop++) {
				action_request[loop] = ((int*) &action.msg)[loop];
			}
			for (loop = 0; loop < 6; loop++) {
				secondary_request[loop] = ((int*) &extra.msg)[loop];
			}
		}
		return r;
	}
	if (r != 0) {
		if ((r == 2 ? (short) gm_RandomMod(r) : skill_is_eligible[idx1]) == 0) {
			idx1 = second_best_skill_index;
		}
		if (obj[2] == 3) {
			if (idx1 == 4 && (obj[0x1e8] & 4) == 0) {
				return 0;
			}
			else if (idx1 == 3 && (obj[0x1e8] & 8) == 0) {
				return 0;
			}
			else if (idx1 == 2 && (obj[0x1e8] & 2) == 0) {
				return 0;
			}
		}
		else if (idx1 > 1) {
			if (idx1 == 4) {
				kind = 0x15;
			}
			else {
				kind = (idx1 == 3) ? 0x17 : 0x14;
			}
			r = gm_QueryEntities(*(int*) (*(int*) (obj + 0x170) + 0x5d), 1, 0, kind);
			if (r == 0) {
				action.msg.mode = 2;
				action.msg.f1 = kind;
				action.msg.f2 = 1;
				action.msg.f5 = 0x3ee147ae;

				extra.msg.mode = 4;
				extra.msg.f1 = *(int*) (*(int*) (obj + 0x170) + 1);
				extra.msg.f2 = 1;
				r = ai_SelectBestMethod(5, *(unsigned short*) obj, 1, &action.msg, &extra.msg);
				if (r != 0) {
					for (loop = 0; loop < 6; loop++) {
						action_request[loop] = ((int*) &action.msg)[loop];
					}
					for (loop = 0; loop < 6; loop++) {
						secondary_request[loop] = ((int*) &extra.msg)[loop];
					}
				}
				return r;
			}
		}
	}
	*(unsigned char*) action_request = 0xe;
	action_request[1] = idx1;
	action_request[4] = costs[idx1];
	return 5;
}
