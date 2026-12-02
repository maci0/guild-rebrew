#include "client_table_names.h"
#include <stdio.h>
#include <string.h>
#include "Develop/DieGildeAddOn/game/building_prototype.h"
#include "Develop/client_types.h"

typedef struct {
	unsigned short demand;
	unsigned short supply;
	char pad4[0x14];
} Cell99ef80;


#include "Develop/DieGildeAddOn/game/entity_record.h"
extern char gm_EntityIdField[];
extern char gm_SlotTableKindView[];
extern pos14_7f4c00 gm_GameTime;
extern unsigned char* lpGebaeudePROT;
extern unsigned char* lpGebaeudeINST;
extern char* gm_CityEntity;
extern int gm_DifficultyLevel;
#include "Develop/DieGildeAddOn/game/game_data.h"
extern int ai_MeisterDebugState;
extern int g_100dc24;

unsigned short __cdecl gm_RandomMod(int);
double __cdecl gm_RandomFloat01(void);
int __cdecl gm_AccumulateTyped2(char*);
char* __cdecl gm_QueryEntities(int, int, int, int, int);
int __cdecl gm_PosToStatsGrid(int, int*, int*);
int __cdecl gm_AccumulateTyped2(char*);
int __cdecl gm_CheckEntityType(unsigned char*);
char* __cdecl gm_SetupEntityQuery(char*);
void __cdecl cm_SendCopyEntityData(char*);
void __cdecl ai_CollectGoodsResources(char*, char*);
void __cdecl ai_PlanMeisterSupplies(char*, char*, int);
void __cdecl ai_ArmMeisterWorkers(char*, char*);
void __cdecl ai_MeisterCollectTrans(char*);
void __cdecl ai_MeisterTrade(char*, char*);
void __cdecl ai_ManageMeisterWorkers(char*);
void __cdecl gm_TryAutoUpgradeBuildingSlots(char*, char*, int);
void __cdecl ai_RequestAusbauUpgrade(char*, char*, int);
void __cdecl ai_BuyStallGoods(char*);
void __cdecl ai_FlagIdleWorkersForRecovery(char*);
void __cdecl ai_DispatchWorkerRecovery(char*);
void __cdecl ai_CalcAngriff(char*, int);

#if defined(REBREW_GOLD)
#define ENTITY_SCAN_END 0x7d5f80
#else
#define ENTITY_SCAN_END 0x85a0a0
#endif

typedef struct Master47de Master47de;

/* ADDRESS: GOLDTL 0x004823c0 */
/* ADDRESS: GOLDDE 0x00471370 */
void __cdecl ai_CalcMeisterRaeuber(Master47de* master)
{
	char* meister;
	char buf[0x400];
	char msg[0xf8];
	char* bld;
	char* res;
	char* p;
	char* cand;
	char* query;
	Cell99ef80* cell;
	float weight;
	int n;
	int r;
	float fmax;
	int a;
	float best;
	int b;
	float v;
	int cnt = 0;
	unsigned short action;
	unsigned char kind;
	int hits;
	int freehits;
	int half;
	int i;
	int j;
	int limit;
	int found;
	int idx;
	int scanned;
	float w;
	double rnd;

	meister = (char*) master;
	res = gm_QueryEntities(*(int*) (*(char**) (meister + 0x16c) + 0x5d), 2, 6, 0, 0x116);
	if (res != 0) {
		ai_ProductionGoodsCount = 0;
		ai_ResourceCount = 0;
		ai_CollectGoodsResources(meister, res);
		ai_PlanMeisterSupplies(meister, res, *(int*) (*(char**) (meister + 0x16c) + 0x39));
		ai_ArmMeisterWorkers(meister, res);
		ai_MeisterCollectTrans(meister);
		ai_MeisterTrade(meister, res);
	}
	ai_ManageMeisterWorkers(meister);
	gm_TryAutoUpgradeBuildingSlots(res, meister, 10);
	ai_RequestAusbauUpgrade(res, meister, 10);
	ai_BuyStallGoods(meister);
	ai_FlagIdleWorkersForRecovery(meister);
	ai_DispatchWorkerRecovery(meister);
	if ((unsigned short) gm_GameTime.b > 6 && (*(unsigned int*) (meister + 4) + (unsigned short) gm_GameTime.b) % 3 == 0) {
		if (*(int*) (meister + 0x1b4) & 0x20) {
			return;
		}
		*(int*) (meister + 0x1b4) |= 0x20;
		hits = 0;
		freehits = 0;
		for (p = gm_EntitySlotTable; (int) p < ENTITY_SCAN_END; p += sizeof(ENTITY_RECORD)) {
			if (*(unsigned char*) (p + 8) == 0) {
				continue;
			}
			if (*(unsigned short*) p == 0xffff) {
				continue;
			}
			if (*(unsigned char*) (p + 2) == 0x0a) {
				continue;
			}
			if (*(int*) (p + 0x16c) != *(int*) (meister + 0x16c)) {
				continue;
			}
			if (*(unsigned char*) (p + 0x165) == 0) {
				continue;
			}
			if (*(int*) (p + 0x184) == 0) {
				continue;
			}
			if (*(int*) (*(int*) (p + 0x184) + 0x2c) != *(int*) (*(int*) (meister + 0x16c) + 1)) {
				continue;
			}
			hits++;
			if (*(int*) (p + 0x17c) == 0) {
				freehits++;
			}
		}
		if (ai_MeisterDebugState == *(int*) (meister + 0x16c)) {
			g_100dc34 = freehits;
			if (*(int*) (meister + 0x1c0) != -1) {
				g_100dc24 = gm_AccumulateTyped2((char*) *(int*) (meister + 0x1c0));
			}
		}
		half = hits >> 1;
		if (half >= hits - half) {
			half = hits - half;
		}
		if (freehits < half) {
			sprintf(buf, "ai_CalcMeisterR\xe4uber(): Meister %s hat gerade keine Leute...", meister + 0x30);
			return;
		}
		bld = *(char**) (meister + 0x16c);
		kind = ((ENTITY_RECORD*)(gm_SlotTableKindView - 2))[*(unsigned short*)(bld + 0x27)].entity_state;
		if (kind != 6 && kind != 7) {
			if (gm_RandomFloat01() > 0.85) {
				if (freehits >= 3 && *(int*) &gm_GameTime >= 7 - gm_DifficultyLevel) {
					goto attack;
				}
			}
			action = gm_RandomMod(4);
		} else {
			action = gm_RandomMod(2);
			if (action != 0 && *(int*) (meister + 0x1c0) != -1 && gm_RandomMod(2) != 0) {
				goto send48;
			}
		}
		if (action == 3) {
attack:
			ai_CalcAngriff(meister, freehits);
			goto send48;
		}
		if (action == 0) {
			if (gm_RandomFloat01() < 0.75) {
				goto send48;
			}
			sprintf(buf, "ai_CalcMeisterR\xe4uber(): Meister %s m\xf6" "chte Geld sch\xfctzen", meister + 0x30);
			fmax = 0.0f;
			for (i = 0; i < 8; i++) {
				for (j = 0; j < 8; j++) {
					cell = (Cell99ef80*) ((char*) 0x99ef80 + (i + j * 8) * 0x18);
					v = (float) cell->demand * 0.125f + (float) cell->supply;
					if (fmax <= v) {
						fmax = v;
					}
				}
			}
			if (fmax == 0.0f) {
				fmax = 1.0f;
			}
			cand = 0;
			best = 0.0f;
			n = 0x100;
			for (p = (char*) lpGebaeudeINST; n != 0; n--, p += 0xa9) {
				if (*(unsigned char*) p == 0) {
					continue;
				}
				bld = *(char**) (meister + 0x16c);
				if (*(unsigned short*) (p + 0x27) == *(unsigned short*) (bld + 0x27)) {
					continue;
				}
				if (*(unsigned short*) (p + 0x27) == 0xffff) {
					continue;
				}
				if (*(unsigned char*) (p + 0x5a) & 1) {
					continue;
				}
				if (*(unsigned short*) (p + 0x27) == *(unsigned short*) gm_CityEntity) {
					continue;
				}
				if (gm_CheckEntityType((unsigned char*) p) != 0) {
					continue;
				}
				if (((BUILDING_PROTOTYPE*)lpGebaeudePROT)[*(unsigned char*) p].category == 0x21) {
					continue;
				}
				if (*(int*) (p + 0x61) != 0 && gm_PosToStatsGrid(*(int*) (p + 0x61) + 0x4c, &a, &b) != 0) {
					r = (b + a * 8) * 0x18;
					weight = 1.0f - ((float) (*(unsigned short*) ((char*) 0x99ef80 + r)) * 0.125f + (float) (*(unsigned short*) ((char*) 0x99ef80 + r + 2))) / fmax;
				} else {
					weight = 0.0f;
				}
				r = gm_RandomMod(100);
				w = (float) r * weight * 0.01;
				if (cand == 0) {
					best = w;
				} else {
					v = (float) gm_AccumulateTyped2((char*)&((ENTITY_RECORD*)gm_EntitySlotTable)[*(unsigned short*) (p + 0x27)]) * w;
					if ((float) gm_AccumulateTyped2((char*)&((ENTITY_RECORD*)gm_EntitySlotTable)[*(unsigned short*) (cand + 0x27)]) * best < v) {
						best = w;
					} else {
						continue;
					}
				}
				cand = p;
			}
			*(int*) (meister + 0x1c0) = *(int*) (cand + 1);
			sprintf(buf, "ai_CalcMeisterR\xe4uber(): Meister %s sch\xfctzt Geld bei '%s'", meister + 0x30, cand + 5);
			memset(msg, 0, sizeof(msg));
			msg[4] = 0x62;
			bld = *(char**) (meister + 0x16c);
			idx = *(unsigned short*) (bld + 0x27);
			*(int*) (msg + 8) = ((ENTITY_RECORD*)(gm_EntityIdField - 4))[idx].entity_id;
			*(int*) (msg + 0xc) = *(int*) (bld + 1);
			*(int*) (msg + 0x28) = *(int*) &gm_GameTime;
			*(int*) (msg + 0x2c) = gm_GameTime.b;
			*(int*) (msg + 0x30) = gm_GameTime.c;
			*(short*) (msg + 0x34) = gm_GameTime.d;
			msg[0x36] = 2;
			*(int*) (msg + 0x58) = -1;
			*(int*) (msg + 0x5c) = *(int*) (cand + 1);
			*(int*) (msg + 0x68) = *(int*) (bld + 1);
			query = gm_SetupEntityQuery(bld);
			if (query == 0) {
				sprintf(buf, "ai_CalcMeisterWache() : gm_GetGebaeudeHauptraum() failed !!!");
				return;
			}
			*(int*) (msg + 0x6c) = *(int*) (query + 2);
			for (p = gm_EntitySlotTable + 0x165; (int) p < 0x85a205; p += sizeof(ENTITY_RECORD)) {
				if (*(short*) (p - 0x165) != -1 && *(int*) (p + 7) == *(int*) (meister + 0x16c) && *(unsigned char*) p != 0 && *(int*) (p + 0x17) == 0 && *(int*) (p + 0x1f) != 0 &&
				    *(int*) (*(int*) (p + 0x1f) + 0x2c) == *(int*) (*(int*) (p + 7) + 1)) {
					*(int*) (msg + 0x58) = *(int*) (p - 0x161);
					cnt++;
				}
				if (cnt != 0) {
					break;
				}
			}
			if (*(int*) (msg + 0x58) == -1) {
				return;
			}
			cm_SendCopyEntityData(msg);
			return;
		}
		if (action < 1) {
			return;
		}
send48:
		sprintf(buf, "ai_CalcMeisterR\xe4uber(): Meister %s m\xf6" "chte sich auf die Lauer legen", meister + 0x30);
		memset(msg, 0, sizeof(msg));
		msg[4] = 0x48;
		bld = *(char**) (meister + 0x16c);
		idx = *(unsigned short*) (bld + 0x27);
		*(int*) (msg + 8) = ((ENTITY_RECORD*)(gm_EntityIdField - 4))[idx].entity_id;
		*(int*) (msg + 0xc) = *(int*) (bld + 1);
		*(int*) (msg + 0x28) = *(int*) &gm_GameTime;
		*(int*) (msg + 0x2c) = gm_GameTime.b;
		*(int*) (msg + 0x30) = gm_GameTime.c;
		*(short*) (msg + 0x34) = gm_GameTime.d;
		msg[0x36] = 2;
		r = gm_RandomMod(8);
		strcpy(msg + 0x58, g_AmbushLocationNames[r]);
		limit = freehits;
		if (limit >= 8) {
			limit = 8;
		}
		scanned = 0;
		found = 0;
		if (limit > 0) {
			p = gm_EntitySlotTable + 0x165;
			do {
				if (scanned >= 4) {
					break;
				}
				if ((int) p >= 0x85a205) {
					break;
				}
				if (*(short*) (p - 0x165) != -1 && *(int*) (p + 7) == *(int*) (meister + 0x16c) && *(unsigned char*) p != 0 && *(int*) (p + 0x17) == 0 && *(int*) (p + 0x1f) != 0 &&
				    *(int*) (*(int*) (p + 0x1f) + 0x2c) == *(int*) (*(int*) (p + 7) + 1)) {
					*(int*) (msg + 0x38 + found * 4) = *(int*) (p - 0x161);
					found++;
					scanned++;
				}
				p += sizeof(ENTITY_RECORD);
			} while (scanned < limit);
		}
		if (found < 8) {
			for (i = found; i < 8; i++) {
				*(int*) (msg + 0x38 + i * 4) = -1;
			}
		}
		if (*(int*) (msg + 0x38) == -1) {
			return;
		}
		if (scanned < 2) {
			return;
		}
		cm_SendCopyEntityData(msg);
	} else {
		*(int*) (meister + 0x1b4) &= ~0x20;
	}
}
