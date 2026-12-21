extern unsigned char* lpGebaeudeINST;
#include "Develop/DieGildeAddOn/game/building_prototype.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
unsigned short gm_RandomMod(int);
int gm_GetSeasonTreasury(char*, unsigned char);
int gm_CalcBuildingRepairCost(char*, int);

/* The inventory entry also holds a second function at 0x4978d0 (180 bytes). */
/* ADDRESS: GOLD 0x00497ce0 */
/* ADDRESS: GOLDTL 0x004976e0 */
/* ADDRESS: GOLDDETL 0x00486160 */
/* ADDRESS: GOLDDE 0x00497cf0 */
int ai_StartRepairBuilding(int unused, char* entity, int unused2, char* repair_request, char* treasury_request)
{
	int minv;
	char* selected_building;
	char* building;
	int i;
	int kind;
	float repair_budget;
	float repair_cost;

	if (repair_request[0] == 0) {
		minv = gm_RandomMod(0x24) + 0x23;
		selected_building = 0;
		building = ((char*) lpGebaeudeINST);
		for (i = 0; i < 0x100; i++) {
			if (building[0] != 0 && *(unsigned short*) (building + 0x25) == *(unsigned short*) entity &&
				!(building[0x5a] & 0x45) &&
				((1 << ((BUILDING_PROTOTYPE*) lpGebaeudePROT)[*(unsigned char*) building].category) & 0x7c43b4) &&
				building[0x5c] < minv) {
				minv = building[0x5c];
				selected_building = building;
			}
			building += 0xa9;
		}
		if (selected_building != 0) {
			repair_budget = gm_GetSeasonTreasury(entity, gm_ActiveTownIndex) * 0.95f;
			kind = minv < 50 ? 50 : 30;
			repair_cost = (gm_CalcBuildingRepairCost(selected_building, kind));
			if (repair_cost != 0.0f && !(repair_cost > repair_budget)) {
				repair_request[0] = 4;
				*(int*) (repair_request + 4) = *(int*) (selected_building + 1);
				*(int*) (repair_request + 8) = 1;
				*(int*) (repair_request + 0x10) = kind;
				*(float*) (repair_request + 0x14) = repair_cost;
				treasury_request[0] = 7;
				*(int*) (treasury_request + 4) = *(int*) (entity + 4);
				*(int*) (treasury_request + 8) = repair_budget;
				*(int*) (treasury_request + 0x10) = 1;
				return 0xf;
			}
		}
	}
	else if (repair_request[0] == 4) {
		building = ((char*) lpGebaeudeINST);
		for (i = 0; i < 0x100; i++, building += 0xa9) {
			if (building[0] != 0 && *(int*) (building + 1) == *(int*) (repair_request + 4)) {
				if (building[0x5a] & 5) {
					return 0;
				}
				repair_cost = (gm_CalcBuildingRepairCost(building, *(int*) (repair_request + 0x10)));
				if (repair_cost != 0.0f && !(repair_cost > *(unsigned int*) (treasury_request + 8))) {
					*(float*) (repair_request + 0x14) = repair_cost;
					return 0xf;
				}
				return 0;
			}
		}
	}
	return 0;
}
