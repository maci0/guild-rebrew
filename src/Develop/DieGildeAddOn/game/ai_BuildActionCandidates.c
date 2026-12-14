#include <stdlib.h>
#include <string.h>
#include "Develop/DieGildeAddOn/game/entity_candidate.h"
#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/DieGildeAddOn/game/game_data.h"

typedef struct
{
	int x0;
	int id;
	unsigned char x8;
	char pad9[0xf];
} Rec18;
/* SIZE 0x18 */

extern int ai_SmallPrimeSteps[];
extern int g_664440[];
extern unsigned int gm_EntityCandidateCount;

int amt_GetRoleTemplate(int idx, Rec18* out);
int amt_CollectOfficeSlotsByGroup(int group, int max, Rec18* out);
int amt_CollectOfficeCandidates(int k, int max, char** out);
char* gm_LookupEntityRecordById(int id);
float gm_CalcEntityFavor(unsigned int a0, unsigned int a1, unsigned int a2);
int gm_RandomMod(int n);

typedef struct AI_TURN_ENTITY AI_TURN_ENTITY;

/* ADDRESS: GOLDTL 0x004a3530 */
/* ADDRESS: GOLDDE 0x00491f60 */
void ai_BuildActionCandidates(AI_TURN_ENTITY* subjectArg)
{
	ENTITY_SLOT* subjectEnt;
	char* e;
	int n;
	int x10;
	int j;
	int i;
	int cls;
	int cnt;
	int flag;
	int grp;
	int arr[8];
	Rec18 out[6];
	Rec18 r;
	int divisor;
	int* pv;
	char* q;

	subjectEnt = (ENTITY_SLOT*) subjectArg;
	n = 0;
	gm_EntityCandidateCount = 0;
	memset(ai_ActionCandidates, 0, 0x180);
	if (0 == subjectEnt->f_166.u8) {
		cnt = amt_CollectOfficeSlotsByGroup(1, 6, out);
		for (i = 0; i < cnt; i++) {
			if (amt_GetRoleLevel(out[i].x8) >= 3) {
				continue;
			}
			e = gm_LookupEntityRecordById(out[i].id);
			if (!e || e == ((char*) subjectEnt)) {
				continue;
			}
			ai_ActionCandidates[n].flags = 0x40;
			ai_ActionCandidates[n].score = gm_CalcEntityFavor(*(unsigned short*) e, subjectEnt->entity_index.u16, 1);
			ai_ActionCandidates[n].entity = e;
			n++;
		}
		cnt = amt_CollectOfficeSlotsByGroup(2, 6, out);
		for (i = 0; i < cnt; i++) {
			if (amt_GetRoleLevel(out[i].x8) >= 3) {
				continue;
			}
			e = gm_LookupEntityRecordById(out[i].id);
			if (!e || e == ((char*) subjectEnt)) {
				continue;
			}
			ai_ActionCandidates[n].flags = 0x40;
			ai_ActionCandidates[n].score = gm_CalcEntityFavor(*(unsigned short*) e, subjectEnt->entity_index.u16, 1);
			ai_ActionCandidates[n].entity = e;
			n++;
		}
		cnt = amt_CollectOfficeSlotsByGroup(3, 6, out);
		for (i = 0; i < cnt; i++) {
			if (amt_GetRoleLevel(out[i].x8) >= 3) {
				continue;
			}
			e = gm_LookupEntityRecordById(out[i].id);
			if (!e || e == ((char*) subjectEnt)) {
				continue;
			}
			ai_ActionCandidates[n].flags = 0x40;
			ai_ActionCandidates[n].score = gm_CalcEntityFavor(*(unsigned short*) e, subjectEnt->entity_index.u16, 1);
			ai_ActionCandidates[n].entity = e;
			n++;
		}
	}
	else {
		flag = 0;
		grp = 0;
		arr[0] = 0;
		arr[1] = 0;
		arr[2] = 0;
		arr[3] = 0;
		arr[4] = 0;
		cls = amt_GetRoleLevel(subjectEnt->f_166.u8);
		amt_GetRoleTemplate(subjectEnt->f_166.u8, &r);
		x10 = r.id;
		if (x10 > 0 && x10 < 4) {
			grp = 3;
			if (x10 == 1) {
				flag = 2;
			}
			else {
				flag = 1;
				if (x10 != 2) {
					grp = 2;
				}
			}
			if (cls == grp) {
				arr[0] = 4;
				arr[1] = 5;
			}
		}
		else if (x10 > 3 && x10 < 6) {
			flag = (x10 == 4) + 4;
			if (cls == 6) {
				arr[0] = 6;
			}
			else if (cls == 4) {
				arr[2] = 1;
				arr[3] = 2;
				arr[4] = 3;
			}
		}
		else if (cls == 7) {
			arr[2] = 4;
			arr[3] = 5;
		}
		cnt = amt_CollectOfficeSlotsByGroup(x10, 6, out);
		for (i = 0; i < cnt; i++) {
			if (n >= 32) {
				break;
			}
			e = gm_LookupEntityRecordById(out[i].id);
			if (!e || e == ((char*) subjectEnt)) {
				continue;
			}
			ai_ActionCandidates[n].flags = 0x10;
			ai_ActionCandidates[n].score = gm_CalcEntityFavor(*(unsigned short*) e, subjectEnt->entity_index.u16, 1);
			ai_ActionCandidates[n].entity = e;
			n++;
		}
		cnt = amt_CollectOfficeSlotsByGroup(flag, 6, out);
		for (i = 0; i < cnt; i++) {
			if (n >= 32) {
				break;
			}
			e = gm_LookupEntityRecordById(out[i].id);
			if (!e || e == ((char*) subjectEnt)) {
				continue;
			}
			ai_ActionCandidates[n].flags = 1;
			ai_ActionCandidates[n].score = gm_CalcEntityFavor(*(unsigned short*) e, subjectEnt->entity_index.u16, 1);
			ai_ActionCandidates[n].entity = e;
			n++;
		}
		cnt = amt_CollectOfficeSlotsByGroup(grp, 6, out);
		for (i = 0; i < cnt; i++) {
			if (n >= 32) {
				break;
			}
			e = gm_LookupEntityRecordById(out[i].id);
			if (!e || e == ((char*) subjectEnt)) {
				continue;
			}
			ai_ActionCandidates[n].flags = 1;
			ai_ActionCandidates[n].score = gm_CalcEntityFavor(*(unsigned short*) e, subjectEnt->entity_index.u16, 1);
			ai_ActionCandidates[n].entity = e;
			n++;
		}
		if (cls == 3 || cls == 6) {
			cnt = amt_CollectOfficeSlotsByGroup(arr[0], 6, out);
			for (i = 0; i < cnt; i++) {
				if (n >= 32) {
					break;
				}
				if (abs(amt_GetRoleLevel(out[i].x8) - cls) > 1) {
					continue;
				}
				e = gm_LookupEntityRecordById(out[i].id);
				if (!e || e == ((char*) subjectEnt)) {
					continue;
				}
				ai_ActionCandidates[n].flags = 0x40;
				ai_ActionCandidates[n].score =
					gm_CalcEntityFavor(*(unsigned short*) e, subjectEnt->entity_index.u16, 1);
				ai_ActionCandidates[n].entity = e;
				n++;
			}
			cnt = amt_CollectOfficeSlotsByGroup(arr[1], 6, out);
			for (i = 0; i < cnt; i++) {
				if (n >= 32) {
					break;
				}
				if (abs(amt_GetRoleLevel(out[i].x8) - cls) > 1) {
					continue;
				}
				e = gm_LookupEntityRecordById(out[i].id);
				if (!e || e == ((char*) subjectEnt)) {
					continue;
				}
				ai_ActionCandidates[n].flags = 0x40;
				ai_ActionCandidates[n].score =
					gm_CalcEntityFavor(*(unsigned short*) e, subjectEnt->entity_index.u16, 1);
				ai_ActionCandidates[n].entity = e;
				n++;
			}
		}
		if (cls == 4 || cls == 7) {
			cnt = amt_CollectOfficeSlotsByGroup(arr[2], 6, out);
			for (i = 0; i < cnt; i++) {
				if (n >= 32) {
					break;
				}
				if (abs(amt_GetRoleLevel(out[i].x8) - cls) > 1) {
					continue;
				}
				e = gm_LookupEntityRecordById(out[i].id);
				if (!e || e == ((char*) subjectEnt)) {
					continue;
				}
				ai_ActionCandidates[n].flags = 0x80;
				ai_ActionCandidates[n].score =
					gm_CalcEntityFavor(*(unsigned short*) e, subjectEnt->entity_index.u16, 1);
				ai_ActionCandidates[n].entity = e;
				n++;
			}
			cnt = amt_CollectOfficeSlotsByGroup(arr[3], 6, out);
			for (i = 0; i < cnt; i++) {
				if (n >= 32) {
					break;
				}
				if (abs(amt_GetRoleLevel(out[i].x8) - cls) > 1) {
					continue;
				}
				e = gm_LookupEntityRecordById(out[i].id);
				if (!e || e == ((char*) subjectEnt)) {
					continue;
				}
				ai_ActionCandidates[n].flags = 0x80;
				ai_ActionCandidates[n].score =
					gm_CalcEntityFavor(*(unsigned short*) e, subjectEnt->entity_index.u16, 1);
				ai_ActionCandidates[n].entity = e;
				n++;
			}
			cnt = amt_CollectOfficeSlotsByGroup(arr[4], 6, out);
			for (i = 0; i < cnt; i++) {
				if (n >= 32) {
					break;
				}
				if (abs(amt_GetRoleLevel(out[i].x8) - cls) > 1) {
					continue;
				}
				e = gm_LookupEntityRecordById(out[i].id);
				if (!e || e == ((char*) subjectEnt)) {
					continue;
				}
				ai_ActionCandidates[n].flags = 0x80;
				ai_ActionCandidates[n].score =
					gm_CalcEntityFavor(*(unsigned short*) e, subjectEnt->entity_index.u16, 1);
				ai_ActionCandidates[n].entity = e;
				n++;
			}
		}
	}
	if (subjectEnt->f_168) {
		cnt = amt_CollectOfficeCandidates(subjectEnt->f_168, 6, (char**) &arr[2]);
		for (i = 0; i < cnt; i++) {
			if ((char*) arr[2 + i] == ((char*) subjectEnt)) {
				continue;
			}

			for (j = 0; j < n; j++) {
				if (ai_ActionCandidates[j].entity == (char*) arr[2 + i]) {
					ai_ActionCandidates[j].flags |= 2;

					break;
				}
			}
			if (j < n) {
				continue;
			}
			if (n >= 32) {
				continue;
			}
			ai_ActionCandidates[n].flags = 2;
			ai_ActionCandidates[n].score = gm_CalcEntityFavor(*(unsigned short*) e, subjectEnt->entity_index.u16, 1);
			ai_ActionCandidates[n].entity = (char*) arr[2 + i];
			n++;
		}
	}
	if (subjectEnt->f_168 || subjectEnt->entity_state.u8 == 5) {
		for (e = gm_EntitySlotTable + 2; (int) e < (int) (gm_EntitySlotTable + 0x65402); e += 0x21c) {
			if (((char*) subjectEnt) == e - 2) {
				continue;
			}
			if (*(unsigned short*) (e - 2) == 0xffff) {
				continue;
			}
			flag = 0;
			if ((*(unsigned char*) e == 6 || *(unsigned char*) e == 7 || *(unsigned char*) e == 5) &&
				subjectEnt->entity_state.u8 == 5) {
				flag = 1;
			}
			if (*(unsigned char*) (e + 0x166) == subjectEnt->f_168) {
				flag |= 4;
			}
			if (!flag) {
				continue;
			}

			for (j = 0; j < n; j++) {
				if (ai_ActionCandidates[j].entity == e - 2) {
					ai_ActionCandidates[j].flags |= flag;

					break;
				}
			}
			if (j < n) {
				continue;
			}
			if (n >= 32) {
				continue;
			}
			ai_ActionCandidates[n].flags = flag;
			ai_ActionCandidates[n].score =
				gm_CalcEntityFavor(*(unsigned short*) (e - 2), subjectEnt->entity_index.u16, 1);
			ai_ActionCandidates[n].entity = e - 2;
			n++;
		}
	}
	flag = (4 - gm_DifficultyLevel) * 5;
	for (i = 0; i < n; i++) {
		if (*(unsigned char*) (ai_ActionCandidates[i].entity + 2) == 6 ||
			*(unsigned char*) (ai_ActionCandidates[i].entity + 2) == 7) {
			ai_ActionCandidates[i].score += (float) flag;
		}
	}
	gm_EntityCandidateCount = n;
	if (n > 3) {
		divisor = 0xb;
		pv = g_664440;
		while (divisor) {
			if (*pv < n) {
				break;
			}
			divisor--;
			pv--;
		}
		ai_CandidateRingPtr->cur = &ai_ActionCandidates[gm_RandomMod(n) & 0xffff];
		ai_CandidateRingPtr->step = ai_SmallPrimeSteps[gm_RandomMod(divisor) & 0xffff];
		if (ai_CandidateRingPtr->step > 1) {
			if (gm_EntityCandidateCount % ai_CandidateRingPtr->step == 0) {
				ai_CandidateRingPtr->step += ((unsigned short) gm_RandomMod(2) != 0) ? 1 : -1;
				return;
			}
			return;
		}
		return;
	}
	ai_CandidateRingPtr->cur = &ai_ActionCandidates[0];
	ai_CandidateRingPtr->step = 1;
	return;
}
