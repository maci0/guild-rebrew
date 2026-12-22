/* Select a placement candidate for an entity and fill the caller's packet
 * with the chosen node's keys. Gold and TL name the building tables and the
 * candidate collector differently, so each edition keeps its own body. */
#include "Develop/DieGildeAddOn/game/building_prototype.h"
#include "Develop/DieGildeAddOn/game/entity.h"
#include "Develop/DieGildeAddOn/game/entity_record.h"
#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
int gm_RandomMod(unsigned short);

#if defined(REBREW_GOLD)
extern unsigned char* g_entity_ptr;
extern char* g_entity_type_table;
unsigned short* gm_QueryEntities(int, int, ...);
int ai_SelectRankedCandidates(char*, int, char**, int, float, unsigned short*);
int ai_CollectEligibleEntities(char*, int, char*, float, float, int, unsigned short*);
typedef struct GOLD_ACTION_PROTO {
	unsigned char kind;
	unsigned char unknown01[0x24c];
} GOLD_ACTION_PROTO;

/* ADDRESS: GOLD 0x4ab3e0 */
/* ADDRESS: GOLDDE 0x004ab3e0 */
int ai_StartBlutrache(int action, char* actor, int busy, char* primary_request, char* additional_participants_request)
{
	unsigned char* building_entry;
	unsigned char* host_building;
	char* revenge_target;
	char* candidate_filter;
	char* selected_participants[4];
	unsigned short eligible_entity_ids[4];
	unsigned short target_entity_id;
	int actor_skill_level;
	int extension_count;
	int host_extension_count;
	struct {
		int total_health_cost;
		int participant_health_cost;
	} health_costs;
	int eligible_entity_count;
	int selected_participant_count;
	int i;
	actor_skill_level = gm_CheckStatLevel(*(unsigned short*) actor, 0xe);
	eligible_entity_ids[0] = 0xffff;
	eligible_entity_ids[1] = 0xffff;
	eligible_entity_ids[2] = 0xffff;
	eligible_entity_ids[3] = 0xffff;
	host_building = 0;
	host_extension_count = 0;
	candidate_filter = 0;
	selected_participants[0] = 0;
	selected_participants[1] = 0;
	selected_participants[2] = 0;
	selected_participants[3] = 0;
	if ((actor[0x1cc] & 8) || *(int*) (actor + 0x194) < 5 || (action != 0x44 && action != 0) || busy ||
		!actor_skill_level || actor[2] == 3) {
		return 0;
	}
	building_entry = g_entity_ptr;
	for (i = 0x100; i != 0; i--, building_entry += 0xa9) {
		if (*building_entry && *(unsigned short*) (building_entry + 0x27) == *(unsigned short*) actor &&
			((GOLD_ACTION_PROTO*) g_entity_type_table)[*building_entry].kind == 0x1f &&
			gm_QueryEntities(*(int*) (building_entry + 0x5d), 2, 6, 0, 0x27c)) {
			if (!host_building) {
				host_building = building_entry;
				host_extension_count = gm_CountBuildingExtensions((char*) building_entry);
			}
			else {
				extension_count = gm_CountBuildingExtensions((char*) building_entry);
				if (extension_count > host_extension_count) {
					host_building = building_entry;
					host_extension_count = extension_count;
				}
			}
		}
	}
	if (!host_building || !host_extension_count) {
		return 0;
	}
	candidate_filter = (char*) ((char*) cm_ClientPacketPool + 0x4973c0);
	if (!ai_SelectRankedCandidates(
			actor,
			1,
			&candidate_filter,
			0,
			(float) (gm_RandomMod(0x20) & 0xffff) + 25.0f,
			&target_entity_id
		)) {
		return 0;
	}
	revenge_target = (char*) g_slot_table + target_entity_id * 0x21c;
	health_costs.total_health_cost = amt_GetRoleLevel((unsigned char) revenge_target[0x166]) / 3 + 2;
	if (health_costs.total_health_cost + 2 > *(int*) (actor + 0x194)) {
		return 0;
	}
	eligible_entity_count =
		ai_CollectEligibleEntities(actor, 4, candidate_filter, 25.0f, 75.0f, host_extension_count, eligible_entity_ids);
	if (!eligible_entity_count) {
		return 0;
	}
	i = 0;
	selected_participant_count = 0;
	for (; i < eligible_entity_count; i++) {
		health_costs.participant_health_cost =
			amt_GetRoleLevel((unsigned char) ((char*) g_slot_table)[eligible_entity_ids[i] * 0x21c + 0x166]) / 3 + 2;
		if (health_costs.participant_health_cost + health_costs.total_health_cost >= *(int*) (actor + 0x194)) {
			selected_participants[selected_participant_count++] = (char*) g_slot_table + eligible_entity_ids[i] * 0x21c;
			health_costs.total_health_cost += health_costs.participant_health_cost;
		}
	}
	if (!selected_participant_count) {
		return 0;
	}
	*(int*) (primary_request + 4) = ((ENTITY_SLOT*) revenge_target)->entity_id.s32;
	*(int*) (primary_request + 0xc) = *(int*) (selected_participants[0] + 4);
	if (selected_participant_count > 1) {
		*(int*) (primary_request + 8) = *(int*) (selected_participants[1] + 4);
	}
	if (selected_participant_count > 2) {
		*(int*) (additional_participants_request + 0xc) = *(int*) (selected_participants[2] + 4);
	}
	if (selected_participant_count > 3) {
		*(int*) (additional_participants_request + 8) = *(int*) (selected_participants[3] + 4);
	}
	*(int*) (primary_request + 0x10) = health_costs.total_health_cost;
	*primary_request = 7;
	return 0x44;
}
#else
int gm_QueryEntities(int, int, int, int, int);
int ai_SelectRankedCandidates(int*, int, int*, int, float, unsigned short*);
int ai_CollectEligibleEntities(int*, int, int, float, float, int, unsigned short*);

/* ADDRESS: GOLDTL 0x004ab500 */
/* ADDRESS: GOLDDETL 0x00499840 */
int ai_StartBlutrache(int action, char* actor, int busy, char* primary_request, char* additional_participants_request)
{
	unsigned char* building_entry;
	unsigned char* host_building;
	char* revenge_target;
	char* candidate_filter;
	char* selected_participants[4];
	unsigned short eligible_entity_ids[4];
	unsigned short target_entity_id;
	int actor_skill_level;
	int extension_count;
	int host_extension_count;
	struct {
		int total_health_cost;
		int participant_health_cost;
	} health_costs;
	int eligible_entity_count;
	int selected_participant_count;
	int i;
	actor_skill_level = gm_CheckStatLevel(*(unsigned short*) actor, 0xe);
	eligible_entity_ids[0] = 0xffff;
	eligible_entity_ids[1] = 0xffff;
	eligible_entity_ids[2] = 0xffff;
	eligible_entity_ids[3] = 0xffff;
	host_building = 0;
	host_extension_count = 0;
	candidate_filter = 0;
	selected_participants[0] = 0;
	selected_participants[1] = 0;
	selected_participants[2] = 0;
	selected_participants[3] = 0;
	if ((actor[0x1cc] & 8) || *(int*) (actor + 0x194) < 5 || (action != 0x44 && action != 0) || busy ||
		!actor_skill_level || actor[2] == 3) {
		return 0;
	}
	building_entry = lpGebaeudeINST;
	for (i = 0x100; i != 0; i--, building_entry += 0xa9) {
		if (*building_entry && *(unsigned short*) (building_entry + 0x27) == *(unsigned short*) actor &&
			((BUILDING_PROTOTYPE*) lpGebaeudePROT)[*building_entry].category == 0x1f &&
			gm_QueryEntities(*(int*) (building_entry + 0x5d), 2, 6, 0, 0x27c)) {
			if (!host_building) {
				host_building = building_entry;
				host_extension_count = gm_CountBuildingExtensions((char*) building_entry);
			}
			else {
				extension_count = gm_CountBuildingExtensions((char*) building_entry);
				if (extension_count > host_extension_count) {
					host_building = building_entry;
					host_extension_count = extension_count;
				}
			}
		}
	}
	if (!host_building || !host_extension_count) {
		return 0;
	}
	candidate_filter = (char*) 0xf00500;
	if (!ai_SelectRankedCandidates(
			(int*) actor,
			1,
			(int*) &candidate_filter,
			0,
			(float) (gm_RandomMod(0x20) & 0xffff) + 25.0f,
			&target_entity_id
		)) {
		return 0;
	}
	revenge_target = gm_EntitySlotTable + target_entity_id * 0x21c;
	health_costs.total_health_cost = amt_GetRoleLevel((unsigned char) revenge_target[0x166]) / 3 + 2;
	if (health_costs.total_health_cost + 2 > *(int*) (actor + 0x194)) {
		return 0;
	}
	eligible_entity_count = ai_CollectEligibleEntities(
		(int*) actor,
		4,
		(int) candidate_filter,
		25.0f,
		75.0f,
		host_extension_count,
		eligible_entity_ids
	);
	if (!eligible_entity_count) {
		return 0;
	}
	i = 0;
	selected_participant_count = 0;
	for (; i < eligible_entity_count; i++) {
		health_costs.participant_health_cost =
			amt_GetRoleLevel((unsigned char) (gm_EntitySlotTable)[eligible_entity_ids[i] * 0x21c + 0x166]) / 3 + 2;
		if (health_costs.participant_health_cost + health_costs.total_health_cost >= *(int*) (actor + 0x194)) {
			selected_participants[selected_participant_count++] = gm_EntitySlotTable + eligible_entity_ids[i] * 0x21c;
			health_costs.total_health_cost += health_costs.participant_health_cost;
		}
	}
	if (!selected_participant_count) {
		return 0;
	}
	*(int*) (primary_request + 4) = ((ENTITY_SLOT*) revenge_target)->entity_id.s32;
	*(int*) (primary_request + 0xc) = *(int*) (selected_participants[0] + 4);
	if (selected_participant_count > 1) {
		*(int*) (primary_request + 8) = *(int*) (selected_participants[1] + 4);
	}
	if (selected_participant_count > 2) {
		*(int*) (additional_participants_request + 0xc) = *(int*) (selected_participants[2] + 4);
	}
	if (selected_participant_count > 3) {
		*(int*) (additional_participants_request + 8) = *(int*) (selected_participants[3] + 4);
	}
	*(int*) (primary_request + 0x10) = health_costs.total_health_cost;
	*primary_request = 7;
	return 0x44;
}
#endif
