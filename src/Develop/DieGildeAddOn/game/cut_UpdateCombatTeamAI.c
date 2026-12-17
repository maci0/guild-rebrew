/* clang-format off */
#include "Develop/DieGildeAddOn/game/cut_entity_slot.h"
#include "Develop/DieGildeAddOn/game/entity_slot.h"
/* clang-format on */
extern char* cut_ActiveBattleContext;
extern int cut_DuelTurnCounter;
extern unsigned short* cut_CombatDefenderEntity;
extern int d3_ActiveScene;
char* gm_LookupEntityRecordIn32SlotTable(int id);
unsigned short gm_RandomMod(int code);
CUT_ENTITY_SLOT* gm_FindOrCreateEntitySlot(int a, char* s);
int cut_FindCombatTarget(char* s);
char* d3_FindNearestEscapeNode(char* s);
int d3_TransformPoint(char* a, char* b, void* c);
char d3sm_3D2SuperMap(int a, void* b, void* c, void* d, void* e);
int cm_SendUpdateCutsceneEntitySlot(int a, void* b);
float gm_GetEntityHealthRatio(char* s);
int __ftol(void);
void* memcpy(void* dst, const void* src, unsigned int n);

/* ADDRESS: GOLDTL 0x004d7fa0 */
int cut_UpdateCombatTeamAI(int ctx, int teamPtr)
{
	int level;
	int countC0;
	int count80;
	int i;
	char* base;
	char* list;
	char* s;
	CUT_ENTITY_SLOT* slotPtr;
	char* targetPtr;
	char* found;
	int tmp[11];
	float point[3];
	int map_y;
	int entityId;
	int status;
	double ratio;
	double val;

	level = cut_DuelTurnCounter;
	if (level < 1) {
		return level;
	}
	list = cut_ActiveBattleContext;
	if (teamPtr == (int) cut_CombatDefenderEntity) {
		base = list + 0xc0;
	}
	else {
		base = list + 0x80;
	}
	count80 = 0;
	for (i = 0; i < 0x10; i++) {
		entityId = *(int*) (list + 0x80 + i * 4);
		if (entityId != -1) {
			s = gm_LookupEntityRecordIn32SlotTable(entityId);
			if (s[8] != 0 && s[8] != 4) {
				count80++;
			}
		}
	}
	countC0 = 0;
	for (i = 0; i < 0x10; i++) {
		entityId = *(int*) (list + 0xc0 + i * 4);
		if (entityId != -1) {
			s = gm_LookupEntityRecordIn32SlotTable(entityId);
			if (s[8] != 0 && s[8] != 4) {
				countC0++;
			}
		}
	}
	if (teamPtr == (int) cut_CombatDefenderEntity) {
		ratio = (double) countC0 / (double) count80;
	}
	else {
		ratio = (double) count80 / (double) countC0;
	}
	if (ratio <= 0.5 && gm_RandomMod(0x64) > 0x14) {
		found = 0;
		i = 0;
		while (i < 0x10 && found == 0) {
			entityId = *(int*) (base + i * 4);
			if (entityId != -1) {
				found = gm_LookupEntityRecordIn32SlotTable(entityId);
			}
			i++;
		}
		if (found == 0) {
			return 0;
		}
		slotPtr = gm_FindOrCreateEntitySlot(ctx, found);
		slotPtr->f_0 = ((ENTITY_SLOT*) found)->entity_id.s32;
		slotPtr->f_4 = 5;
		return (int) slotPtr;
	}
	for (i = 0; i < 0x10; i++) {
		entityId = *(int*) (base + i * 4);
		if (entityId == -1) {
			continue;
		}
		s = gm_LookupEntityRecordIn32SlotTable(entityId);
		slotPtr = gm_FindOrCreateEntitySlot(ctx, s);
		memcpy(tmp, slotPtr, 0x2c);
		val = gm_GetEntityHealthRatio(s) * 100.0;
		status = val;
		if (status >= 0x14 || gm_RandomMod(0x64) <= 0x1e) {
			int scene;
			int map_x;
			float height;
			scene = *(int*) (d3_ActiveScene + 0xb0);
			targetPtr = d3_FindNearestEscapeNode(s);
			d3_TransformPoint(targetPtr, targetPtr + 0x4c, point);
			status = d3sm_3D2SuperMap(scene, point, &map_x, &map_y, &height);
			if (status != 0) {
				continue;
			}
			tmp[0] = ((ENTITY_SLOT*) s)->entity_id.s32;
			tmp[4] = map_x;
			tmp[1] = 3;
			tmp[5] = map_y;
			cm_SendUpdateCutsceneEntitySlot(*(int*) (ctx + 0x10), tmp);
		}
		else {
			status = cut_FindCombatTarget(s);
			if (status == 0) {
				continue;
			}
			tmp[0] = ((ENTITY_SLOT*) s)->entity_id.s32;
			tmp[1] = 2;
			tmp[5] = *(int*) (status + 4);
			cm_SendUpdateCutsceneEntitySlot(*(int*) (ctx + 0x10), tmp);
		}
	}
	return 0;
}
