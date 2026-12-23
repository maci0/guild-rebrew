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
	int klasse;
	int zaehler;
	int erfolg_flag;
	int gruppe;
	int kandidaten[8];
	Rec18 out[6];
	Rec18 r;
	int teiler;
	int* pv;
	char* q;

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
		gruppe = 0;
		erfolg_flag = 0;
		kandidaten[0] = 0;
		kandidaten[1] = 0;
		kandidaten[2] = 0;
		kandidaten[3] = 0;
		kandidaten[4] = 0;
		klasse = amt_GetRoleLevel(subjekt->f_166.u8);
		amt_GetRoleTemplate(subjekt->f_166.u8, &r);
		amts_gruppe = r.entity_id_feld;
		if (amts_gruppe > 0 && amts_gruppe < 4) {
			gruppe = 3;
			if (amts_gruppe == 1) {
				erfolg_flag = 2;
			}
			else {
				erfolg_flag = 1;
				if (amts_gruppe != 2) {
					gruppe = 2;
				}
			}
			if (klasse == 3) {
				kandidaten[0] = 4;
				kandidaten[1] = 5;
			}
		}
		else if (amts_gruppe > 3 && amts_gruppe < 6) {
			erfolg_flag = (amts_gruppe == 4) + 4;
			if (klasse == 6) {
				kandidaten[0] = 6;
			}
			else if (klasse == 4) {
				kandidaten[2] = 1;
				kandidaten[3] = 2;
				kandidaten[4] = 3;
			}
		}
		else if (klasse == 7) {
			kandidaten[2] = 4;
			kandidaten[3] = 5;
		}
		zaehler = amt_CollectOfficeSlotsByGroup(amts_gruppe, 6, out);
		for (i = 0; i < zaehler; i++) {
			if (kandidaten_zahl >= 32) {
				break;
			}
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
		zaehler = amt_CollectOfficeSlotsByGroup(erfolg_flag, 6, out);
		for (i = 0; i < zaehler; i++) {
			if (kandidaten_zahl >= 32) {
				break;
			}
			entity_zeiger = gm_LookupEntityRecordById(out[i].entity_id_feld);
			if (!entity_zeiger || ((char*) subjekt) == entity_zeiger) {
				continue;
			}
			ai_ActionCandidates[kandidaten_zahl].flags = 1;
			ai_ActionCandidates[kandidaten_zahl].score =
				gm_CalcEntityFavor(*(unsigned short*) entity_zeiger, subjekt->entity_index.u16, 1);
			ai_ActionCandidates[kandidaten_zahl].entity = entity_zeiger;
			kandidaten_zahl++;
		}
		zaehler = amt_CollectOfficeSlotsByGroup(gruppe, 6, out);
		for (i = 0; i < zaehler; i++) {
			if (kandidaten_zahl >= 32) {
				break;
			}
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
			zaehler = amt_CollectOfficeSlotsByGroup(kandidaten[0], 6, out);
			for (i = 0; i < zaehler; i++) {
				if (kandidaten_zahl >= 32) {
					break;
				}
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
			zaehler = amt_CollectOfficeSlotsByGroup(kandidaten[1], 6, out);
			for (i = 0; i < zaehler; i++) {
				if (kandidaten_zahl >= 32) {
					break;
				}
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
			zaehler = amt_CollectOfficeSlotsByGroup(kandidaten[2], 6, out);
			for (i = 0; i < zaehler; i++) {
				if (kandidaten_zahl >= 32) {
					break;
				}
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
			zaehler = amt_CollectOfficeSlotsByGroup(kandidaten[3], 6, out);
			for (i = 0; i < zaehler; i++) {
				if (kandidaten_zahl >= 32) {
					break;
				}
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
			zaehler = amt_CollectOfficeSlotsByGroup(kandidaten[4], 6, out);
			for (i = 0; i < zaehler; i++) {
				if (kandidaten_zahl >= 32) {
					break;
				}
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
		zaehler = amt_CollectOfficeCandidates(subjekt->f_168, 6, (char**) &kandidaten[2]);
		for (i = 0; i < zaehler; i++) {
			if ((char*) kandidaten[2 + i] == ((char*) subjekt)) {
				continue;
			}

			for (j = 0; j < kandidaten_zahl; j++) {
				if ((char*) kandidaten[2 + i] == ai_ActionCandidates[j].entity) {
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
			ai_ActionCandidates[kandidaten_zahl].entity = (char*) kandidaten[2 + i];
			kandidaten_zahl++;
		}
	}
	if (subjekt->f_168 || subjekt->entity_state.u8 == 5) {
		for (entity_zeiger = gm_EntitySlotTable + 2; (int) entity_zeiger < (int) (gm_EntitySlotTable + 0x65402);
			 entity_zeiger += 0x21c) {
			if (((char*) subjekt) == entity_zeiger - 2) {
				continue;
			}
			if (*(unsigned short*) (entity_zeiger - 2) == 0xffff) {
				continue;
			}
			erfolg_flag = 0;
			if ((*(unsigned char*) entity_zeiger == 6 || *(unsigned char*) entity_zeiger == 7 ||
				 *(unsigned char*) entity_zeiger == 5) &&
				subjekt->entity_state.u8 == 5) {
				erfolg_flag = 1;
			}
			if (subjekt->f_168 == *(unsigned char*) (entity_zeiger + 0x166)) {
				erfolg_flag |= 4;
			}
			if (!erfolg_flag) {
				continue;
			}

			for (j = 0; j < kandidaten_zahl; j++) {
				if (entity_zeiger - 2 == ai_ActionCandidates[j].entity) {
					ai_ActionCandidates[j].flags |= erfolg_flag;

					break;
				}
			}
			if (j < kandidaten_zahl) {
				continue;
			}
			if (kandidaten_zahl >= 32) {
				continue;
			}
			ai_ActionCandidates[kandidaten_zahl].flags = erfolg_flag;
			ai_ActionCandidates[kandidaten_zahl].score =
				gm_CalcEntityFavor(*(unsigned short*) (entity_zeiger - 2), subjekt->entity_index.u16, 1);
			ai_ActionCandidates[kandidaten_zahl].entity = entity_zeiger - 2;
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
		pv = g_664440;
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
