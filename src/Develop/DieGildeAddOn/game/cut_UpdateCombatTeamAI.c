#include "Develop/DieGildeAddOn/game/cut_entity_slot.h"
#include "Develop/DieGildeAddOn/game/entity_slot.h"

extern int g_772f2c;
extern int g_772e9c;
extern char* g_772eb4;
extern int d3_ActiveScene;

char* gm_LookupEntityRecordIn32SlotTable(int id);
unsigned short gm_RandomMod(int code);
CUT_ENTITY_SLOT* gm_FindOrCreateEntitySlot(int ctx, char* e);
float gm_GetEntityHealthRatio(char* ent);
int __ftol(void);
unsigned char* cut_FindCombatTarget(char* actor);
char* d3_FindNearestEscapeNode(char* e);
void d3_TransformPoint(char* object, float* in, float* out);
char d3sm_3D2SuperMap(float* tex, float* pt, int* outx, int* outy, float* out);
int cm_SendUpdateCutsceneEntitySlot(int slotId, void* payload);
void* memcpy(void* dst, const void* src, unsigned int n);
/* ADDRESS: GOLDTL 0x004d7fa0 */
void cut_UpdateCombatTeamAI(int ctx, int teamPtr)
{
	int rec;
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

	float point[4];
	int entityId;
	int status;
	double ratio;
	double val;

	level = g_772f2c;
	if (level < 1) {
		return;
	}
	list = g_772eb4;
	if (teamPtr == g_772e9c) {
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
	if (teamPtr == g_772e9c) {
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
			return;
		}
		slotPtr = gm_FindOrCreateEntitySlot(ctx, found);
		slotPtr->f_0 = ((ENTITY_SLOT*) found)->entity_id.s32;
		slotPtr->f_4 = 5;
		return;
	}
	rec = ctx;
	for (teamPtr = 0; teamPtr < 0x10; teamPtr++) {
		entityId = *(int*) (base + teamPtr * 4);
		if (entityId != -1) {
			CUT_ENTITY_SLOT tmp;
			s = gm_LookupEntityRecordIn32SlotTable(entityId);
			slotPtr = gm_FindOrCreateEntitySlot(rec, s);
			tmp = *slotPtr;
			val = gm_GetEntityHealthRatio(s) * 100.0;
			status = val;
			if (status >= 0x14) {
				goto attack;
			}
			if (gm_RandomMod(0x64) <= 0x1e) {
			attack:
				targetPtr = (char*) cut_FindCombatTarget(s);
				if (targetPtr == 0) {
					continue;
				}
				tmp.f_0 = ((ENTITY_SLOT*) s)->entity_id.s32;
				tmp.f_4 = 2;
				tmp.f_10 = *(int*) (targetPtr + 4);
				cm_SendUpdateCutsceneEntitySlot(*(int*) (rec + 0x10), &tmp);
			}
			else {
				int scene;

				int map_y;
				float height;
				scene = *(int*) (d3_ActiveScene + 0xb0);
				targetPtr = d3_FindNearestEscapeNode(s);
				d3_TransformPoint(targetPtr, (float*) (targetPtr + 0x4c), point);
				status = d3sm_3D2SuperMap((float*) scene, point, &ctx, &map_y, &height);
				if (status != 0) {
					continue;
				}
				tmp.f_0 = ((ENTITY_SLOT*) s)->entity_id.s32;
				tmp.f_10 = ctx;
				tmp.f_4 = 3;
				tmp.f_14 = map_y;
				cm_SendUpdateCutsceneEntitySlot(*(int*) (rec + 0x10), &tmp);
			}
		}
	}
}
