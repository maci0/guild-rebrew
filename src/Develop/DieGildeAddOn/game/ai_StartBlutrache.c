/* Select a placement candidate for an entity and fill the caller's packet
 * with the chosen node's keys. Gold and TL name the building tables and the
 * candidate collector differently, so each edition keeps its own body. */
#include "Develop/DieGildeAddOn/game/building_prototype.h"
#include "Develop/DieGildeAddOn/game/entity_record.h"
#include "Develop/DieGildeAddOn/game/entity.h"
#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/DieGildeAddOn/game/object_instance.h"
int __cdecl gm_CheckStatLevel(int, int);
int __cdecl gm_CountBuildingExtensions(char*);
int __cdecl gm_RandomMod(unsigned short);

#if defined(REBREW_GOLD)
extern unsigned char* g_entity_ptr;
extern char* g_entity_type_table;
OBJECT_INSTANCE* __cdecl gm_QueryEntities(int, int, ...);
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
    struct { int total; int cost; } budget;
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
    budget.total = amt_GetRoleLevel((unsigned char) target[0x166]) / 3 + 2;
    if (budget.total + 2 > *(int*) (actor + 0x194)) return 0;
    count = ai_GatherEligibleEntities(actor, 4, candidate, 25.0f, 75.0f, best_score, ids);
    if (!count) return 0;
    i = 0;
    chosen = 0;
    for (; i < count; i++) {
        budget.cost = amt_GetRoleLevel((unsigned char) ((char*) g_slot_table)[ids[i] * 0x21c + 0x166]) / 3 + 2;
        if (budget.cost + budget.total >= *(int*) (actor + 0x194)) {
            selected[chosen++] = (char*) g_slot_table + ids[i] * 0x21c;
            budget.total += budget.cost;
        }
    }
    if (!chosen) return 0;
    *(int*) (first + 4) = ((ENTITY_SLOT*) target)->entity_id.s32;
    *(int*) (first + 0xc) = *(int*) (selected[0] + 4);
    if (chosen > 1) *(int*) (first + 8) = *(int*) (selected[1] + 4);
    if (chosen > 2) *(int*) (second + 0xc) = *(int*) (selected[2] + 4);
    if (chosen > 3) *(int*) (second + 8) = *(int*) (selected[3] + 4);
    *(int*) (first + 0x10) = budget.total;
    *first = 7;
    return 0x44;
}
#else
extern unsigned char* lpGebaeudePROT;
extern unsigned char* lpGebaeudeINST;
OBJECT_INSTANCE* __cdecl gm_QueryEntities(int, int, int, int, int);
int __cdecl ai_SelectRankedCandidates(int*, int, int*, int, float, unsigned short*);
int __cdecl ai_CollectEligibleEntities(int*, int, int, float, float, int, unsigned short*);
int __cdecl amt_GetRoleLevel(int);

/* ADDRESS: GOLDTL 0x004ab500 */
/* ADDRESS: GOLDDE 0x00499840 */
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
    struct { int total; int cost; } budget;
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
    entry = lpGebaeudeINST;
    for (i = 0x100; i != 0; i--, entry += 0xa9) {
        if (*entry && *(unsigned short*) (entry + 0x27) == *(unsigned short*) actor &&
            ((BUILDING_PROTOTYPE*) lpGebaeudePROT)[*entry].category == 0x1f &&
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
    if (!ai_SelectRankedCandidates((int*) actor, 1, (int*) &candidate, 0,
            (float) (gm_RandomMod(0x20) & 0xffff) + 25.0f, &target_id)) return 0;
    target = gm_EntitySlotTable + target_id * 0x21c;
    budget.total = amt_GetRoleLevel((unsigned char) target[0x166]) / 3 + 2;
    if (budget.total + 2 > *(int*) (actor + 0x194)) return 0;
    count = ai_CollectEligibleEntities((int*) actor, 4, (int) candidate, 25.0f, 75.0f, best_score, ids);
    if (!count) return 0;
    i = 0;
    chosen = 0;
    for (; i < count; i++) {
        budget.cost = amt_GetRoleLevel((unsigned char) (gm_EntitySlotTable)[ids[i] * 0x21c + 0x166]) / 3 + 2;
        if (budget.cost + budget.total >= *(int*) (actor + 0x194)) {
            selected[chosen++] = gm_EntitySlotTable + ids[i] * 0x21c;
            budget.total += budget.cost;
        }
    }
    if (!chosen) return 0;
    *(int*) (first + 4) = ((ENTITY_SLOT*) target)->entity_id.s32;
    *(int*) (first + 0xc) = *(int*) (selected[0] + 4);
    if (chosen > 1) *(int*) (first + 8) = *(int*) (selected[1] + 4);
    if (chosen > 2) *(int*) (second + 0xc) = *(int*) (selected[2] + 4);
    if (chosen > 3) *(int*) (second + 8) = *(int*) (selected[3] + 4);
    *(int*) (first + 0x10) = budget.total;
    *first = 7;
    return 0x44;
}
#endif
