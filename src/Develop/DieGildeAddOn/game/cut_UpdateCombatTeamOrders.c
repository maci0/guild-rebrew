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
void cut_UpdateCombatTeamOrders(char* a0)
{
	int* p;
	register int* base;
	int i;
	int n;
	int v;
	int* x;
	int t;

	char* e;
	char* r;
	float pos[4]; /* native frame has one more word than three floats */
	int col;
	int row;
	float height;
	char* volatile self;

	if (cut_DuelTurnCounter < 1) {
		return;
	}
	self = a0;
	p = (int*) ((char*) self + 0x98);
	for (n = 16; n != 0; n--, p = (int*) ((char*) p + 0x2c)) {
		if (cut_DuelTurnCounter > 1) {
			if (p[0] == 3 || p[0] == 4) {
				continue;
			}
			if (p[0] == 2) {
				e = gm_LookupEntityRecordIn32SlotTable(p[3]);
				if (e[8] != 0) {
					continue;
				}
			}
		}
		p[-1] = -1;
		p[0] = 0;
	}
	if ((int) cut_ActivePlayerEntity == (int) cut_CombatDefenderEntity) {
		base = (int*) ((char*) cut_ActiveBattleContext + 0xc0);
	}
	else {
		base = (int*) ((char*) cut_ActiveBattleContext + 0x80);
	}
	for (i = 0; i < 16; i++) {
		if (base[i] == -1) {
			continue;
		}
		e = gm_LookupEntityRecordIn32SlotTable(base[i]);
		gm_FindOrCreateEntitySlot((char*) self, e);
		v = (gm_GetEntityHealthRatio(e) * 100.0);
		/* NOLINTNEXTLINE(bugprone-branch-clone): identical branches reproduce the native code */
		if (v >= 20) {
			t = cut_FindCombatTarget(e);
			if (t == 0) {
				continue;
			}
			x = gm_FindOrCreateEntitySlot((char*) self, e);
			x[0] = ((ENTITY_SLOT*) e)->entity_id.s32;
			x[1] = 2;
			x[4] = *(int*) (t + 4);
			goto next_iter;
		}
		else if ((unsigned short) gm_RandomMod(100) <= 0x1e) {
			t = cut_FindCombatTarget(e);
			if (t == 0) {
				continue;
			}
			x = gm_FindOrCreateEntitySlot((char*) self, e);
			x[0] = ((ENTITY_SLOT*) e)->entity_id.s32;
			x[1] = 2;
			x[4] = *(int*) (t + 4);
			goto next_iter;
		}
		t = *(int*) (d3_ActiveScene + 0xb0);
		r = d3_FindNearestEscapeNode(e);
		d3_TransformPoint(r, r + 0x4c, pos);
		if (d3sm_3D2SuperMap(t, pos, &col, &row, &height)) {
			continue;
		}
		x = gm_FindOrCreateEntitySlot((char*) self, e);
		x[0] = ((ENTITY_SLOT*) e)->entity_id.s32;
		x[1] = 3;
		x[4] = col;
		x[5] = row;
	next_iter:;
	}
}
