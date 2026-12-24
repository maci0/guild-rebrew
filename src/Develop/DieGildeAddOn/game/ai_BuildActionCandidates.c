#include "Develop/DieGildeAddOn/game/entity_candidate.h"
#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/DieGildeAddOn/game/game_data.h"

#include <stdlib.h>
#include <string.h>

typedef struct {
	int basis_x;
	int entity_id_feld;
	unsigned char role_id;
	char pad9[0xf];
} Rec18;
/* SIZE 0x18 */

/* Read through the pointer only. */
ENTITY_CANDIDATE_RING ai_CandidateRing = {ai_ActionCandidates, 1};
ENTITY_CANDIDATE_RING* const ai_CandidateRingPtr = &ai_CandidateRing;
extern int g_664440[];
extern unsigned int gm_EntityCandidateCount;

int amt_GetRoleTemplate(int idx, Rec18* out);
int amt_CollectOfficeSlotsByGroup(int group, int max, Rec18* out);
int amt_CollectOfficeCandidates(int k, int max, char** out);
char* gm_LookupEntityRecordById(int entity_id_feld);
float gm_CalcEntityFavor(unsigned int entityId, unsigned int targetId, unsigned int flags);
int gm_RandomMod(int n);

typedef struct AI_TURN_ENTITY AI_TURN_ENTITY;

/* ADDRESS: GOLDTL 0x004a3530 */
/* ADDRESS: GOLDDETL 0x00491f60 */
/* ADDRESS: GOLDDE 0x004a3af0 */
void ai_BuildActionCandidates(AI_TURN_ENTITY* subjectArg)
{
	ENTITY_SLOT* subjekt;
	char* entity_zeiger;
	int kandidaten_zahl;
	int amts_gruppe;
	int j;
	int i;
	int zaehler;
	int erfolg_flag;
	int kandidaten[10];
	Rec18 out[6];
	Rec18 r;
	int teiler;
	int* pv;
	char* q;
	unsigned int klasse;

	subjekt = (ENTITY_SLOT*) subjectArg;
	kandidaten_zahl = 0;
	gm_EntityCandidateCount = 0;
	memset(ai_ActionCandidates, 0, 0x180);
	if (0 == subjekt->f_166.u8) {
		zaehler = amt_CollectOfficeSlotsByGroup(1, 6, out);
		for (i = 0; i < zaehler; i++) {
			if (amt_GetRoleLevel(out[i].role_id) >= 3) {
				continue;
			}
			entity_zeiger = gm_LookupEntityRecordById(out[i].entity_id_feld);
			if (!entity_zeiger || entity_zeiger == ((char*) subjekt)) {
				continue;
			}
			ai_ActionCandidates[kandidaten_zahl].flags = 0x40;
			ai_ActionCandidates[kandidaten_zahl].score =
				gm_CalcEntityFavor(*(unsigned short*) entity_zeiger, subjekt->entity_index.u16, 1);
			ai_ActionCandidates[kandidaten_zahl].entity = entity_zeiger;
			kandidaten_zahl++;
		}
		zaehler = amt_CollectOfficeSlotsByGroup(2, 6, out);
		for (i = 0; i < zaehler; i++) {
			if (amt_GetRoleLevel(out[i].role_id) >= 3) {
				continue;
			}
			entity_zeiger = gm_LookupEntityRecordById(out[i].entity_id_feld);
			if (!entity_zeiger || entity_zeiger == ((char*) subjekt)) {
				continue;
			}
			ai_ActionCandidates[kandidaten_zahl].flags = 0x40;
			ai_ActionCandidates[kandidaten_zahl].score =
				gm_CalcEntityFavor(*(unsigned short*) entity_zeiger, subjekt->entity_index.u16, 1);
			ai_ActionCandidates[kandidaten_zahl].entity = entity_zeiger;
			kandidaten_zahl++;
		}
		zaehler = amt_CollectOfficeSlotsByGroup(3, 6, out);
		for (i = 0; i < zaehler; i++) {
			if (amt_GetRoleLevel(out[i].role_id) >= 3) {
				continue;
			}
			entity_zeiger = gm_LookupEntityRecordById(out[i].entity_id_feld);
			if (!entity_zeiger || entity_zeiger == ((char*) subjekt)) {
				continue;
			}
			ai_ActionCandidates[kandidaten_zahl].flags = 0x40;
			ai_ActionCandidates[kandidaten_zahl].score =
				gm_CalcEntityFavor(*(unsigned short*) entity_zeiger, subjekt->entity_index.u16, 1);
			ai_ActionCandidates[kandidaten_zahl].entity = entity_zeiger;
			kandidaten_zahl++;
		}
	}
	else {
		kandidaten[0] = 0;
		kandidaten[1] = 0;
		kandidaten[2] = 0;
		kandidaten[3] = 0;
		kandidaten[4] = 0;
		kandidaten[5] = 0;
		kandidaten[6] = 0;
		klasse = amt_GetRoleLevel(subjekt->f_166.u8);
		amt_GetRoleTemplate(subjekt->f_166.u8, &r);
		amts_gruppe = r.entity_id_feld;
		if (amts_gruppe > 0 && amts_gruppe < 4) {
			if (amts_gruppe == 1) {
				kandidaten[0] = 2;
				kandidaten[1] = 3;
			}
			else if (amts_gruppe == 2) {
				kandidaten[0] = 1;
				kandidaten[1] = 3;
			}
			else {
				kandidaten[0] = 1;
				kandidaten[1] = 2;
			}
			if (klasse == 3) {
				kandidaten[2] = 4;
				kandidaten[3] = 5;
			}
		}
		else if (amts_gruppe > 3 && amts_gruppe < 6) {
			kandidaten[0] = (amts_gruppe == 4) + 4;
			if (klasse == 6) {
				kandidaten[2] = klasse;
			}
			else if (klasse == 4) {
				kandidaten[4] = 1;
				kandidaten[5] = 2;
				kandidaten[6] = 3;
			}
		}
		else if (klasse == 7) {
			kandidaten[4] = 4;
			kandidaten[5] = 5;
		}
		zaehler = amt_CollectOfficeSlotsByGroup(amts_gruppe, 6, out);
		for (i = 0; i < zaehler && kandidaten_zahl < 32; i++) {
			entity_zeiger = gm_LookupEntityRecordById(out[i].entity_id_feld);
			if (!entity_zeiger || entity_zeiger == ((char*) subjekt)) {
				continue;
			}
			ai_ActionCandidates[kandidaten_zahl].flags = 0x10;
			ai_ActionCandidates[kandidaten_zahl].score =
				gm_CalcEntityFavor(*(unsigned short*) entity_zeiger, subjekt->entity_index.u16, 1);
			ai_ActionCandidates[kandidaten_zahl].entity = entity_zeiger;
			kandidaten_zahl++;
		}
		zaehler = amt_CollectOfficeSlotsByGroup(kandidaten[0], 6, out);
		for (i = 0; i < zaehler && kandidaten_zahl < 32; i++) {
			entity_zeiger = gm_LookupEntityRecordById(out[i].entity_id_feld);
			if (!entity_zeiger || entity_zeiger == ((char*) subjekt)) {
				continue;
			}
			ai_ActionCandidates[kandidaten_zahl].flags = 1;
			ai_ActionCandidates[kandidaten_zahl].score =
				gm_CalcEntityFavor(*(unsigned short*) entity_zeiger, subjekt->entity_index.u16, 1);
			ai_ActionCandidates[kandidaten_zahl].entity = entity_zeiger;
			kandidaten_zahl++;
		}
		zaehler = amt_CollectOfficeSlotsByGroup(kandidaten[1], 6, out);
		for (i = 0; i < zaehler && kandidaten_zahl < 32; i++) {
			entity_zeiger = gm_LookupEntityRecordById(out[i].entity_id_feld);
			if (!entity_zeiger || entity_zeiger == ((char*) subjekt)) {
				continue;
			}
			ai_ActionCandidates[kandidaten_zahl].flags = 1;
			ai_ActionCandidates[kandidaten_zahl].score =
				gm_CalcEntityFavor(*(unsigned short*) entity_zeiger, subjekt->entity_index.u16, 1);
			ai_ActionCandidates[kandidaten_zahl].entity = entity_zeiger;
			kandidaten_zahl++;
		}
		if (klasse == 3 || klasse == 6) {
			zaehler = amt_CollectOfficeSlotsByGroup(kandidaten[2], 6, out);
			for (i = 0; i < zaehler && kandidaten_zahl < 32; i++) {
				if (abs(amt_GetRoleLevel(out[i].role_id) - klasse) > 1) {
					continue;
				}
				entity_zeiger = gm_LookupEntityRecordById(out[i].entity_id_feld);
				if (!entity_zeiger || entity_zeiger == ((char*) subjekt)) {
					continue;
				}
				ai_ActionCandidates[kandidaten_zahl].flags = 0x40;
				ai_ActionCandidates[kandidaten_zahl].score =
					gm_CalcEntityFavor(*(unsigned short*) entity_zeiger, subjekt->entity_index.u16, 1);
				ai_ActionCandidates[kandidaten_zahl].entity = entity_zeiger;
				kandidaten_zahl++;
			}
			zaehler = amt_CollectOfficeSlotsByGroup(kandidaten[3], 6, out);
			for (i = 0; i < zaehler && kandidaten_zahl < 32; i++) {
				if (abs(amt_GetRoleLevel(out[i].role_id) - klasse) > 1) {
					continue;
				}
				entity_zeiger = gm_LookupEntityRecordById(out[i].entity_id_feld);
				if (!entity_zeiger || entity_zeiger == ((char*) subjekt)) {
					continue;
				}
				ai_ActionCandidates[kandidaten_zahl].flags = 0x40;
				ai_ActionCandidates[kandidaten_zahl].score =
					gm_CalcEntityFavor(*(unsigned short*) entity_zeiger, subjekt->entity_index.u16, 1);
				ai_ActionCandidates[kandidaten_zahl].entity = entity_zeiger;
				kandidaten_zahl++;
			}
		}
		if (klasse == 4 || klasse == 7) {
			zaehler = amt_CollectOfficeSlotsByGroup(kandidaten[4], 6, out);
			for (i = 0; i < zaehler && kandidaten_zahl < 32; i++) {
				if (abs(amt_GetRoleLevel(out[i].role_id) - klasse) > 1) {
					continue;
				}
				entity_zeiger = gm_LookupEntityRecordById(out[i].entity_id_feld);
				if (!entity_zeiger || entity_zeiger == ((char*) subjekt)) {
					continue;
				}
				ai_ActionCandidates[kandidaten_zahl].flags = 0x80;
				ai_ActionCandidates[kandidaten_zahl].score =
					gm_CalcEntityFavor(*(unsigned short*) entity_zeiger, subjekt->entity_index.u16, 1);
				ai_ActionCandidates[kandidaten_zahl].entity = entity_zeiger;
				kandidaten_zahl++;
			}
			zaehler = amt_CollectOfficeSlotsByGroup(kandidaten[5], 6, out);
			for (i = 0; i < zaehler && kandidaten_zahl < 32; i++) {
				if (abs(amt_GetRoleLevel(out[i].role_id) - klasse) > 1) {
					continue;
				}
				entity_zeiger = gm_LookupEntityRecordById(out[i].entity_id_feld);
				if (!entity_zeiger || entity_zeiger == ((char*) subjekt)) {
					continue;
				}
				ai_ActionCandidates[kandidaten_zahl].flags = 0x80;
				ai_ActionCandidates[kandidaten_zahl].score =
					gm_CalcEntityFavor(*(unsigned short*) entity_zeiger, subjekt->entity_index.u16, 1);
				ai_ActionCandidates[kandidaten_zahl].entity = entity_zeiger;
				kandidaten_zahl++;
			}
			zaehler = amt_CollectOfficeSlotsByGroup(kandidaten[6], 6, out);
			for (i = 0; i < zaehler && kandidaten_zahl < 32; i++) {
				if (abs(amt_GetRoleLevel(out[i].role_id) - klasse) > 1) {
					continue;
				}
				entity_zeiger = gm_LookupEntityRecordById(out[i].entity_id_feld);
				if (!entity_zeiger || entity_zeiger == ((char*) subjekt)) {
					continue;
				}
				ai_ActionCandidates[kandidaten_zahl].flags = 0x80;
				ai_ActionCandidates[kandidaten_zahl].score =
					gm_CalcEntityFavor(*(unsigned short*) entity_zeiger, subjekt->entity_index.u16, 1);
				ai_ActionCandidates[kandidaten_zahl].entity = entity_zeiger;
				kandidaten_zahl++;
			}
		}
	}
	if (subjekt->f_168) {
		int anzahl;

		anzahl = amt_CollectOfficeCandidates(subjekt->f_168, 6, (char**) &kandidaten[4]);
		for (i = 0; i < anzahl; i++) {
			if ((char*) kandidaten[4 + i] == ((char*) subjekt)) {
				continue;
			}

			for (j = 0; j < kandidaten_zahl; j++) {
				if ((char*) kandidaten[4 + i] == ai_ActionCandidates[j].entity) {
					ai_ActionCandidates[j].flags |= 2;

					break;
				}
			}
			if (j < kandidaten_zahl) {
				continue;
			}
			if (kandidaten_zahl >= 32) {
				continue;
			}
			ai_ActionCandidates[kandidaten_zahl].flags = 2;
			ai_ActionCandidates[kandidaten_zahl].score =
				gm_CalcEntityFavor(*(unsigned short*) entity_zeiger, subjekt->entity_index.u16, 1);
			ai_ActionCandidates[kandidaten_zahl].entity = (char*) kandidaten[4 + i];
			kandidaten_zahl++;
		}
	}
	if (subjekt->f_168 || subjekt->entity_state.u8 == 5) {
		for (i = 0; i < 0x300; i++) {
			int flags;

			flags = 0;
			q = (char*) &((ENTITY_SLOT*) gm_EntitySlotTable)[i];
			if (subjekt == &((ENTITY_SLOT*) gm_EntitySlotTable)[i]) {
				continue;
			}
			if (((ENTITY_SLOT*) q)->entity_index.u16 == 0xffff) {
				continue;
			}
			if ((((ENTITY_SLOT*) gm_EntitySlotTable)[i].entity_state.u8 == 6 ||
				 ((ENTITY_SLOT*) gm_EntitySlotTable)[i].entity_state.u8 == 7 ||
				 ((ENTITY_SLOT*) gm_EntitySlotTable)[i].entity_state.u8 == 5) &&
				subjekt->entity_state.u8 == 5) {
				flags = 1;
			}
			if (((ENTITY_SLOT*) gm_EntitySlotTable)[i].f_168 == subjekt->f_168) {
				flags |= 4;
			}
			if (!flags) {
				continue;
			}

			for (j = 0; j < kandidaten_zahl; j++) {
				if (q == ai_ActionCandidates[j].entity) {
					ai_ActionCandidates[j].flags |= flags;

					break;
				}
			}
			if (j < kandidaten_zahl) {
				continue;
			}
			if (kandidaten_zahl >= 32) {
				continue;
			}
			ai_ActionCandidates[kandidaten_zahl].flags = flags;
			ai_ActionCandidates[kandidaten_zahl].score =
				gm_CalcEntityFavor(*(unsigned short*) q, subjekt->entity_index.u16, 1);
			ai_ActionCandidates[kandidaten_zahl].entity = q;
			kandidaten_zahl++;
		}
	}
	erfolg_flag = (4 - gm_DifficultyLevel) * 5;
	for (i = 0; i < kandidaten_zahl; i++) {
		if (*(unsigned char*) (ai_ActionCandidates[i].entity + 2) == 6 ||
			*(unsigned char*) (ai_ActionCandidates[i].entity + 2) == 7) {
			ai_ActionCandidates[i].score += (float) erfolg_flag;
		}
	}
	gm_EntityCandidateCount = kandidaten_zahl;
	if (kandidaten_zahl > 3) {
		teiler = 0xb;
		pv = &ai_SmallPrimeSteps[10];
		while (teiler) {
			if (*pv < kandidaten_zahl) {
				break;
			}
			teiler--;
			pv--;
		}
		ai_CandidateRingPtr->cur = &ai_ActionCandidates[gm_RandomMod(kandidaten_zahl) & 0xffff];
		ai_CandidateRingPtr->step = ai_SmallPrimeSteps[gm_RandomMod(teiler) & 0xffff];
		if (ai_CandidateRingPtr->step > 1) {
			if ((int) gm_EntityCandidateCount % ai_CandidateRingPtr->step == 0) {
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
