#include "Develop/DieGildeAddOn/game/building_prototype.h"

#include <string.h>
extern unsigned char* lpGebaeudeINST;
extern unsigned char* lpGebaeudePROT;
extern char gm_ActiveTownIndex;

int gm_GetEntityTableEntry(int);
int gm_GetSeasonTreasury(int, signed char);
int he_StartHandlungSearch(int, int, int);
int he_fn_Handlung(void);
int gm_GetOppositeStatIndex(int);
int gm_MapBuildingCatToGuildSlot(int);
unsigned short gm_RandomMod(int);
int gm_GetRangeStatId(int, int);
int gm_JobToBuildingType(int);
int ai_PrepareBuildSite(int, int, int, int*, int*, int);
int gm_GetTypeProductValue(int);

/* ADDRESS: GOLD 0x0049f5c0 */
/* ADDRESS: GOLDTL 0x0049f000 */
/* ADDRESS: GOLDDETL 0x0048da30 */
/* ADDRESS: GOLDDE 0x0049f5c0 */
unsigned int ai_StartChangeProfession(int a0, char* a1, int a2, int* a3, int* a4)
{
	int season_treasury;
	int build_command[6];
	int site_command[6];
	int building_count_by_guild_slot[17];
	int profession_rank_by_slot[17];
	int entity_entry_or_budget_or_stat_id;
	int pending_action_or_site_result;
	int guild_slot_or_building_type;
	int i;
	int limit;
	unsigned char* p;

	entity_entry_or_budget_or_stat_id = gm_GetEntityTableEntry((int) a1);
	if (a1[2] != 5) {
		return 0;
	}
	if (*(int*) (a1 + 0x194) < 4) {
		return 0;
	}
	if (entity_entry_or_budget_or_stat_id == 0) {
		return 0;
	}
	season_treasury = gm_GetSeasonTreasury((int) a1, gm_ActiveTownIndex);
	if (season_treasury / 0x20 < 5000) {
		return 0;
	}
	pending_action_or_site_result = he_StartHandlungSearch(1, 0, 0x24);
	while (pending_action_or_site_result != 0) {
		if (*(int*) (pending_action_or_site_result + 0xac) == *(int*) (a1 + 4)) {
			return 0;
		}
		pending_action_or_site_result = he_fn_Handlung();
	}
	gm_GetOppositeStatIndex(*(unsigned char*) (a1 + 0x164));
	p = (unsigned char*) (entity_entry_or_budget_or_stat_id + 0x75);
	memset(&building_count_by_guild_slot[1], 0, 0x3c);
	i = 0;
	do {
		*(int*) ((char*) profession_rank_by_slot + i + 4) = gm_GetOppositeStatIndex(*p);
		i += 4;
		p++;
	} while (i < 0x3c);
	for (i = 0; i < 0x100; i++) {
		if (((unsigned char*) lpGebaeudeINST)[i * 0xa9] != 0) {
			p = (unsigned char*) &((BUILDING_PROTOTYPE*) lpGebaeudePROT)[((unsigned char*) lpGebaeudeINST)[i * 0xa9]];
			building_count_by_guild_slot[gm_MapBuildingCatToGuildSlot(((BUILDING_PROTOTYPE*) p)->category)]++;
		}
	}
	limit = (int) gm_RandomMod(4) + 1;
	guild_slot_or_building_type = gm_RandomMod(0x10) & 0xffff;
	entity_entry_or_budget_or_stat_id = 0x10;
	do {
		if (guild_slot_or_building_type != 0 && profession_rank_by_slot[guild_slot_or_building_type] == 0 &&
			building_count_by_guild_slot[guild_slot_or_building_type] < limit) {
			if (guild_slot_or_building_type == -1) {
				return 0;
			}
			entity_entry_or_budget_or_stat_id = gm_GetRangeStatId(guild_slot_or_building_type, 1);
			guild_slot_or_building_type = gm_JobToBuildingType(entity_entry_or_budget_or_stat_id);
			if (guild_slot_or_building_type == 0) {
				return 0;
			}
			build_command[1] = guild_slot_or_building_type;
			*(unsigned char*) build_command = 5;
			build_command[2] = 1;
			*(unsigned char*) site_command = 0;
			site_command[1] = 0;
			site_command[2] = 0;
			pending_action_or_site_result = ai_PrepareBuildSite(a0, (int) a1, a2, build_command, site_command, 1);
			if (pending_action_or_site_result == 0) {
				return 0;
			}
			if (season_treasury < gm_GetTypeProductValue(build_command[1])) {
				return 0;
			}
			memcpy(a3, build_command, 0x18);
			a3[4] = entity_entry_or_budget_or_stat_id;
			memcpy(a4, site_command, 0x18);
			return 0x34;
		}
		guild_slot_or_building_type = (guild_slot_or_building_type + 1) % 0x10;
		entity_entry_or_budget_or_stat_id--;
	} while (entity_entry_or_budget_or_stat_id != 0);
	return 0;
#if defined(REBREW_GOLDDETL)
#undef gm_ActiveTownIndex
#undef lpGebaeudeINST
#undef lpGebaeudePROT
#endif
}
