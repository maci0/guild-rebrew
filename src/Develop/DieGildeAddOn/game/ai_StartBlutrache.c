/* Select a placement candidate for an entity and fill the caller's packet
 * with the chosen node's keys. Gold and TL name the building tables and the
 * candidate collector differently, so each edition keeps its own body. */
#include "Develop/DieGildeAddOn/game/building_prototype.h"
#include "Develop/DieGildeAddOn/game/entity_record.h"
#include "Develop/DieGildeAddOn/game/entity.h"
int __cdecl gm_CheckStatLevel(int, int);
int __cdecl gm_CountBuildingExtensions(char*);
int __cdecl gm_RandomMod(unsigned short);

#if defined(REBREW_GOLD)
extern unsigned char* g_entity_ptr;
extern char* g_entity_type_table;
unsigned short* __cdecl gm_QueryEntities(int, int, ...);
int __cdecl amt_GetRoleLevel(int);
int __cdecl ai_SelectRankedCandidates(char*, int, char**, int, float, unsigned short*);
int __cdecl ai_GatherEligibleEntities(char*, int, char*, float, float, int, unsigned short*);
typedef struct GOLD_ACTION_PROTO { unsigned char kind; unsigned char unknown01[0x24c]; } GOLD_ACTION_PROTO;

/* ADDRESS: GOLD 0x4ab3e0 */
int __cdecl ai_StartBlutrache(int action, char* actor, int busy, char* first, char* second)
{
    unsigned char* entry;
    unsigned char* best;
    char* target;
    char* candidate;
    char* selected[4];
    unsigned short ids[4];
    unsigned short target_id;
    int level;
    int score;
    int best_score;
    int total;
    int count;
    int chosen;
    int i;
    level = gm_CheckStatLevel(*(unsigned short*) actor, 0xe);
    ids[0] = 0xffff; ids[1] = 0xffff; ids[2] = 0xffff; ids[3] = 0xffff;
    best = 0;
    best_score = 0;
    candidate = 0;
    selected[0] = 0; selected[1] = 0; selected[2] = 0; selected[3] = 0;
    if ((actor[0x1cc] & 8) || *(int*) (actor + 0x194) < 5 ||
        (action != 0x44 && action != 0) || busy || !level || actor[2] == 3) return 0;
    entry = g_entity_ptr;
    for (i = 0x100; i != 0; i--, entry += 0xa9) {
        if (*entry && *(unsigned short*) (entry + 0x27) == *(unsigned short*) actor &&
            ((GOLD_ACTION_PROTO*) g_entity_type_table)[*entry].kind == 0x1f &&
            gm_QueryEntities(*(int*) (entry + 0x5d), 2, 6, 0, 0x27c)) {
            if (!best) {
                best = entry;
                best_score = gm_CountBuildingExtensions((char*) entry);
            } else {
                score = gm_CountBuildingExtensions((char*) entry);
                if (score > best_score) { best = entry; best_score = score; }
            }
        }
    }
    if (!best || !best_score) return 0;
    candidate = (char*) 0xf00500;
    if (!ai_SelectRankedCandidates(actor, 1, &candidate, 0,
            (float) (gm_RandomMod(0x20) & 0xffff) + 25.0f, &target_id)) return 0;
    target = (char*) g_slot_table + target_id * 0x21c;
    total = amt_GetRoleLevel((unsigned char) target[0x166]) / 3 + 2;
    if (total + 2 > *(int*) (actor + 0x194)) return 0;
    count = ai_GatherEligibleEntities(actor, 4, candidate, 25.0f, 75.0f, best_score, ids);
    if (!count) return 0;
    i = 0;
    chosen = 0;
    for (; i < count; i++) {
        level = amt_GetRoleLevel((unsigned char) ((char*) g_slot_table)[ids[i] * 0x21c + 0x166]) / 3 + 2;
        if (level + total >= *(int*) (actor + 0x194)) {
            selected[chosen++] = (char*) g_slot_table + ids[i] * 0x21c;
            total += level;
        }
    }
    if (!chosen) return 0;
    *(int*) (first + 4) = *(int*) (target + 4);
    *(int*) (first + 0xc) = *(int*) (selected[0] + 4);
    if (chosen > 1) *(int*) (first + 8) = *(int*) (selected[1] + 4);
    if (chosen > 2) *(int*) (second + 0xc) = *(int*) (selected[2] + 4);
    if (chosen > 3) *(int*) (second + 8) = *(int*) (selected[3] + 4);
    *(int*) (first + 0x10) = total;
    *first = 7;
    return 0x44;
}
#else
extern unsigned char* lpGebaeudePROT;
extern unsigned char* lpGebaeudeINST;
int __cdecl gm_QueryEntities(int, int, int, int, int);
int __cdecl ai_SelectRankedCandidates(int*, int, int*, int, float, unsigned short*);
int __cdecl ai_CollectEligibleEntities(int*, int, int, float, float, int, unsigned short*);
int __cdecl amt_GetRoleLevel(unsigned char);

/* ADDRESS: GOLDTL 0x004ab500 */
/* ADDRESS: GOLDDE 0x00499840 */
unsigned int __cdecl ai_StartBlutrache(unsigned int a0, unsigned short* entity, int a2,
                                  char* packet, int a4)
{
	unsigned int v8;
	unsigned short v9[4];
	int v10[4];
	unsigned short* v12;
	unsigned char* v11;
	int v5;
	int v6;
	int v7;
	int v1;
	unsigned int* v4;

	v5 = gm_CheckStatLevel((int) *entity, 0xe);
	v9[0] = 0xffff;
	v9[1] = 0xffff;
	v9[2] = 0xffff;
	v9[3] = 0xffff;
	v12 = 0;
	v6 = 0;
	v4 = 0;
	v10[0] = 0;
	v10[1] = 0;
	v10[2] = 0;
	v10[3] = 0;
	if ((*(unsigned char*) ((char*) entity + 0x1cc) & 8) == 0 &&
	    *(int*) ((char*) entity + 0x194) >= 5 && (a0 == 0x44 || a0 == 0) &&
	    a2 == 0 && v5 != 0 && *(char*) ((char*) entity + 2) != 3) {
		a0 = 0x100;
		v11 = lpGebaeudeINST;
		do {
			if (*v11 != 0 && *(unsigned short*) (v11 + 0x27) == *entity &&
			    *(unsigned char*) ((unsigned char*)&((BUILDING_PROTOTYPE*)lpGebaeudePROT)
			                       [(unsigned int) *v11]) == 0x1f &&
			    gm_QueryEntities(*(int*) (v11 + 0x5d), 2, 6, 0, 0x27c) != 0) {
				if (v12 == 0) {
					v12 = (unsigned short*) v11;
					v6 = gm_CountBuildingExtensions((char*) v11);
				} else {
					v5 = gm_CountBuildingExtensions((char*) v11);
					if (v5 > v6) {
						v6 = v5;
						v12 = (unsigned short*) v11;
					}
				}
			}
			v11 += 0xa9;
		} while (--a0);
		if (v12 != 0 && v6 != 0) {
			v4 = (unsigned int*) 0xf00500;

			if (ai_SelectRankedCandidates((int*) entity, 1, (int*) &v4, 0,
			                 (float) (gm_RandomMod(0x20) & 0xffff) + 25.0f,
			                 (unsigned short*) &v8) != 0) {
				a2 = (int) (((char*)&((ENTITY_RECORD*)gm_EntitySlotTable)[v8 & 0xffff]));
				v5 = amt_GetRoleLevel(*(unsigned char*) (a2 + 0x166)) / 3 + 2;
				if (v5 + 2 <= *(int*) ((char*) entity + 0x194) &&
				    (a0 = ai_CollectEligibleEntities((int*) entity, 4, (int) v4, 25.0f,
				                       75.0f, v6, v9)) != 0) {
					v7 = 0;
					v6 = 0;
					if ((int) a0 > 0) {
						do {
							v1 = *(unsigned char*) (
							    ((char*)&((ENTITY_RECORD*)gm_EntitySlotTable)[(unsigned int)v9[v7]]) + 0x166);
							v1 = amt_GetRoleLevel((unsigned char) v1) / 3 +
							     2 + v5;
							if (v1 >= *(int*) ((char*) entity + 0x194)) {
								v5 = v1;
								v10[v6] = (int) ((char*)&((ENTITY_RECORD*)gm_EntitySlotTable)
								                 [(unsigned int)v9[v7]]);
								v6 += 1;
							}
							v7 += 1;
						} while (v7 < (int) a0);
						if (v6 != 0) {
							*(unsigned int*) (packet + 4) =
							    *(unsigned int*) (a2 + 4);
							*(unsigned int*) (packet + 0xc) =
							    *(unsigned int*) (v10[0] + 4);
							if (v6 > 1)
								*(unsigned int*) (packet + 8) =
								    *(unsigned int*) (v10[1] + 4);
							if (v6 > 2)
								*(unsigned int*) (a4 + 0xc) =
								    *(unsigned int*) (v10[2] + 4);
							if (v6 > 3)
								*(unsigned int*) (a4 + 8) =
								    *(unsigned int*) (v10[3] + 4);
							*(int*) (packet + 0x10) = v5;
							*packet = 7;
							return 0x44;
						}
					}
				}
			}
		}
	}
	return 0;
}
#endif
