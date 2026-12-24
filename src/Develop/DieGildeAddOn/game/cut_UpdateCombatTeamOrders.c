#include "Develop/DieGildeAddOn/game/entity_slot.h"
extern int cut_DuelTurnCounter;
extern unsigned short* cut_ActivePlayerEntity;
extern unsigned short* cut_CombatDefenderEntity;
extern void* cut_ActiveBattleContext;
extern int d3_ActiveScene;

/* SIZE 0x2c */
typedef struct {
	int id;
	int kind;
	int f8;
	int fc;
	int target;
	int target_y;
	char pad18[0x14];
} COMBAT_ORDER;

typedef struct {
	char pad0[0x94];
	COMBAT_ORDER orders[16];
} COMBAT_TEAM;

char* gm_LookupEntityRecordIn32SlotTable(int id);
COMBAT_ORDER* gm_FindOrCreateEntitySlot(COMBAT_TEAM*, char*);
float gm_GetEntityHealthRatio(char*);
int gm_RandomMod(int);
char* cut_FindCombatTarget(char*);
char* d3_FindNearestEscapeNode(char*);
void d3_TransformPoint(char*, char*, float*);
char d3sm_3D2SuperMap(int, float*, int*, int*, float*);

/* ADDRESS: GOLDTL 0x004d4430 */
void cut_UpdateCombatTeamOrders(COMBAT_TEAM* team)
{
	int i;
	int attack;
	int* members;
	char* unit;
	char* target;
	char* node;
	COMBAT_ORDER* order;
	int map;
	int col;
	int row;
	float height;
	float pos[4]; /* native frame has one more word than three floats */

	if (cut_DuelTurnCounter < 1) {
		return;
	}
	for (i = 0; i < 16; i++) {
		if (cut_DuelTurnCounter > 1) {
			if (team->orders[i].kind == 3 || team->orders[i].kind == 4) {
				continue;
			}
			if (team->orders[i].kind == 2) {
				if (gm_LookupEntityRecordIn32SlotTable(team->orders[i].target)[8] == 0) {
					team->orders[i].id = -1;
					team->orders[i].kind = 0;
				}
			}
			else {
				team->orders[i].id = -1;
				team->orders[i].kind = 0;
			}
		}
		else {
			team->orders[i].id = -1;
			team->orders[i].kind = 0;
		}
	}

	if (cut_ActivePlayerEntity == cut_CombatDefenderEntity) {
		members = (int*) ((char*) cut_ActiveBattleContext + 0xc0);
	}
	else {
		members = (int*) ((char*) cut_ActiveBattleContext + 0x80);
	}
	for (i = 0; i < 16; i++) {
		if (members[i] == -1) {
			continue;
		}
		unit = gm_LookupEntityRecordIn32SlotTable(members[i]);
		gm_FindOrCreateEntitySlot(team, unit);
		attack = 1;
		if ((int) (gm_GetEntityHealthRatio(unit) * 100.0) < 20 && (unsigned short) gm_RandomMod(100) > 30) {
			attack = 0;
		}
		if (attack) {
			target = cut_FindCombatTarget(unit);
			if (target != 0) {
				order = gm_FindOrCreateEntitySlot(team, unit);
				order->id = ((ENTITY_SLOT*) unit)->entity_id.s32;
				order->kind = 2;
				order->target = *(int*) (target + 4);
			}
		}
		else {
			map = *(int*) (d3_ActiveScene + 0xb0);
			node = d3_FindNearestEscapeNode(unit);
			d3_TransformPoint(node, node + 0x4c, pos);
			if (d3sm_3D2SuperMap(map, pos, &col, &row, &height) == 0) {
				order = gm_FindOrCreateEntitySlot(team, unit);
				order->id = ((ENTITY_SLOT*) unit)->entity_id.s32;
				order->kind = 3;
				order->target = col;
				order->target_y = row;
			}
		}
	}
}
