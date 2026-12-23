#include "Develop/DieGildeAddOn/game/entity_slot.h"
extern int cut_DuelTurnCounter;
extern unsigned short* cut_ActivePlayerEntity;
extern unsigned short* cut_CombatDefenderEntity;
extern void* cut_ActiveBattleContext;
extern int d3_ActiveScene;

char* gm_LookupEntityRecordIn32SlotTable(int id);
int* gm_FindOrCreateEntitySlot(char*, char*);
float gm_GetEntityHealthRatio(char*);
int gm_RandomMod(int);
int cut_FindCombatTarget(char*);
char* d3_FindNearestEscapeNode(char*);
void d3_TransformPoint(char*, char*, float*);
char d3sm_3D2SuperMap(int, float*, int*, int*, float*);

/* ADDRESS: GOLDTL 0x004d4430 */
void cut_UpdateCombatTeamOrders(char* orders)
{
	int* team;
	int* p;
	int* slot;
	char* entity;
	char* node;
	int target;
	int map;
	int i;
	int attack;
	int col;
	int row;
	float height;
	float pos[4]; /* native frame has one more word than three floats */
	char* volatile list;

	if (cut_DuelTurnCounter < 1) {
		return;
	}
	list = orders;
	p = (int*) (list + 0x98);
	for (i = 0; i < 16; i++, p += 11) {
		if (cut_DuelTurnCounter > 1) {
			if (p[0] == 3 || p[0] == 4) {
				continue;
			}
			if (p[0] == 2) {
				entity = gm_LookupEntityRecordIn32SlotTable(p[3]);
				if (entity[8] != 0) {
					continue;
				}
			}
		}
		p[-1] = -1;
		p[0] = 0;
	}
	if ((int) cut_ActivePlayerEntity == (int) cut_CombatDefenderEntity) {
		team = (int*) ((char*) cut_ActiveBattleContext + 0xc0);
	}
	else {
		team = (int*) ((char*) cut_ActiveBattleContext + 0x80);
	}
	for (i = 0; i < 16; i++) {
		if (team[i] == -1) {
			continue;
		}
		entity = gm_LookupEntityRecordIn32SlotTable(team[i]);
		gm_FindOrCreateEntitySlot(list, entity);
		if ((int) (gm_GetEntityHealthRatio(entity) * 100.0) < 20 && (unsigned short) gm_RandomMod(100) > 30) {
			attack = 0;
		}
		else {
			attack = 1;
		}
		if (attack) {
			target = cut_FindCombatTarget(entity);
			if (target != 0) {
				slot = gm_FindOrCreateEntitySlot(list, entity);
				slot[0] = ((ENTITY_SLOT*) entity)->entity_id.s32;
				slot[1] = 2;
				slot[4] = *(int*) (target + 4);
			}
		}
		else {
			map = *(int*) (d3_ActiveScene + 0xb0);
			node = d3_FindNearestEscapeNode(entity);
			d3_TransformPoint(node, node + 0x4c, pos);
			if (d3sm_3D2SuperMap(map, pos, &col, &row, &height) == 0) {
				slot = gm_FindOrCreateEntitySlot(list, entity);
				slot[0] = ((ENTITY_SLOT*) entity)->entity_id.s32;
				slot[1] = 3;
				slot[4] = col;
				slot[5] = row;
			}
		}
	}
}
