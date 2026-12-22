#include "Develop/DieGildeAddOn/game/building_prototype.h"
#include "Develop/DieGildeAddOn/game/building_record.h"
#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/DieGildeAddOn/game/he_message_header.h"
#include "Develop/DieGildeAddOn/game/object_prototype.h"
#include "Develop/client_types.h"
#include "client_table_names.h"

#include <stdio.h>
#include <string.h>
typedef struct {
	unsigned short demand;
	unsigned short supply;
	char pad4[0x14];
} Cell99ef80;

#include "Develop/DieGildeAddOn/game/entity_record.h"
extern char gm_SlotTableKindView[];
extern pos14_7f4c00 gm_GameTime;
extern char* gm_CityEntity;
extern unsigned char* lpGebaeudeINST;
#include "Develop/DieGildeAddOn/game/game_data.h"
extern LightState ai_MeisterDebugState;

unsigned short gm_RandomMod(int);
double gm_RandomFloat01(void);
int gm_AccumulateTyped2(char*);
void* gm_SearchTable67(int);
char* gm_QueryEntities(int, int, int, int, int);
int gm_PosToStatsGrid(int, int*, int*);
int gm_CheckEntityType(unsigned char*);
char* gm_SetupEntityQuery(char*);
void cm_SendCopyEntityData(char*);
void ai_CollectGoodsResources(char*, char*);
void ai_PlanMeisterSupplies(char*, char*, int);
void ai_ArmMeisterWorkers(char*, char*);
void ai_MeisterCollectTrans(char*);
void ai_MeisterTrade(char*, char*);
void ai_ManageMeisterWorkers(char*);
void gm_TryAutoUpgradeBuildingSlots(char*, char*, int);
void ai_RequestAusbauUpgrade(char*, char*, int);
void ai_BuyStallGoods(char*);
void ai_FlagIdleWorkersForRecovery(char*);
void ai_DispatchWorkerRecovery(char*);
void ai_CalcAngriff(char*, int);

extern unsigned char g_entity_base[];
extern char gm_CrimeGrid[];
#define ENTITY_SCAN_END ((int) g_entity_base)
#define ai_CRIME_GRID_BASE ((int) gm_CrimeGrid)

typedef struct Master47de Master47de;

/* ADDRESS: GOLD 0x00482ef0 */
/* ADDRESS: GOLDTL 0x004823c0 */
/* ADDRESS: GOLDDETL 0x00471370 */
/* ADDRESS: GOLDDE 0x00482f00 */
void ai_CalcMeisterRaeuber(Master47de* master)
{
	ENTITY_SLOT* meister;
	char buf[0x400];
	char msg[0xf8];
	BUILDING_RECORD* bld;
	char* res;
	char* p;
	char* cand;
	char* query;
	Cell99ef80* cell;
	float weight;
	int n;
	int r;
	float fmax;
	int coord_y;
	float best;
	int coord_x;
	float v;
	int cnt = 0;
	int action;
	char* prot;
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
	ENTITY_RECORD_VIEW* e;

	meister = (ENTITY_SLOT*) master;
	res = gm_QueryEntities(*(int*) (meister->home_building.p + 0x5d), 2, 6, 0, 0x116);
	if (res != 0) {
		ai_ProductionGoodsCount = 0;
		ai_ResourceRequestCount = 0;
		ai_CollectGoodsResources((char*) meister, res);
		ai_PlanMeisterSupplies((char*) meister, res, *(int*) (meister->home_building.p + 0x39));
		ai_ArmMeisterWorkers((char*) meister, res);
		ai_MeisterCollectTrans((char*) meister);
		ai_MeisterTrade((char*) meister, res);
	}
	ai_ManageMeisterWorkers((char*) meister);
	gm_TryAutoUpgradeBuildingSlots(res, (char*) meister, 10);
	ai_RequestAusbauUpgrade(res, (char*) meister, 10);
	ai_BuyStallGoods((char*) meister);
	ai_FlagIdleWorkersForRecovery((char*) meister);
	ai_DispatchWorkerRecovery((char*) meister);
	if ((unsigned short) gm_GameTime.b > 6 && ((unsigned short) gm_GameTime.b + meister->entity_id.u32) % 3 == 0) {
		if (meister->f_1b4.s32 & 0x20) {
			return;
		}
		meister->f_1b4.s32 |= 0x20;
		hits = 0;
		freehits = 0;
		for (i = 0; i < 768; i++) {
			if (*(unsigned char*) &gm_EntitySlotTable[i * 0x21c + 8] <= 0) {
				continue;
			}
			if (*(unsigned short*) &gm_EntitySlotTable[i * 0x21c] == 0xffff) {
				continue;
			}
			if (gm_EntitySlotTable[i * 0x21c + 2] == 0x0a) {
				continue;
			}
			if (*(int*) &gm_EntitySlotTable[i * 0x21c + 0x16c] != meister->home_building.s32) {
				continue;
			}
			if (gm_EntitySlotTable[i * 0x21c + 0x165] == 0) {
				continue;
			}
			if (*(int*) &gm_EntitySlotTable[i * 0x21c + 0x184] == 0) {
				continue;
			}
			if (*(int*) (*(int*) &gm_EntitySlotTable[i * 0x21c + 0x184] + 0x2c) !=
				*(int*) (*(int*) &gm_EntitySlotTable[i * 0x21c + 0x16c] + 1)) {
				continue;
			}
			hits++;
			if (*(int*) &gm_EntitySlotTable[i * 0x21c + 0x17c] == 0) {
				freehits++;
			}
		}
		if (ai_MeisterDebugState.owner == meister->home_building.s32) {
			ai_MeisterHelperCount = freehits;
			if (meister->ai_target_entity_id != -1) {
				ai_MeisterAssignedEntityId = (int) gm_SearchTable67(meister->ai_target_entity_id);
			}
		}
		half = hits >> 1;
		if (half >= hits - half) {
			half = hits - half;
		}
		if (freehits < half) {
			sprintf(buf, "ai_CalcMeisterR\xe4uber(): Meister %s hat gerade keine Leute...", ((char*) meister) + 0x30);
			return;
		}
		bld = (BUILDING_RECORD*) meister->home_building.p;
		kind = *(unsigned char*) (gm_SlotTableKindView + bld->slot_index.u16 * sizeof(ENTITY_RECORD));
		if (kind != 6 && kind != 7) {
			if (gm_RandomFloat01() > 0.85) {
				if (freehits >= 3 && *(int*) &gm_GameTime >= 7 - gm_DifficultyLevel) {
					goto attack;
				}
			}
			action = (unsigned short) gm_RandomMod(4);
		}
		else {
			action = (unsigned short) gm_RandomMod(2);
			if (action != 0 && meister->ai_target_entity_id != -1 && gm_RandomMod(2) != 0) {
				goto send48;
			}
		}
		if (action == 3) {
		attack:
			ai_CalcAngriff((char*) meister, freehits);
			goto send48;
		}
		if (action == cnt) {
			if (gm_RandomFloat01() < 0.75) {
				goto send48;
			}
			sprintf(
				buf,
				"ai_CalcMeisterR\xe4uber(): Meister %s m\xf6"
				"chte Geld sch\xfctzen",
				((char*) meister) + 0x30
			);
			fmax = 0.0f;
			coord_x = 8;
			j = 8;
			coord_y = 8;
			p = (char*) ai_CRIME_GRID_BASE + 2;
			coord_x = 8;
			for (; (int) p < ai_CRIME_GRID_BASE + 2 + 0xc0; p += 0x18) {
				for (cell = (Cell99ef80*) p, j = 8; j != 0; j--, cell = (Cell99ef80*) ((char*) cell + 0xc0)) {
					v = (float) *(unsigned short*) ((char*) cell - 2) * 0.125f + (float) *(unsigned short*) cell;
					if (!(fmax > v)) {
						fmax = v;
					}
				}
			}
			if (fmax == 0.0f) {
				fmax = 1.0f;
			}
			cand = 0;
			n = 0x100;
			for (p = (char*) lpGebaeudeINST; n != 0; n--, p += 0xa9) {
				if (*(unsigned char*) p == 0) {
					continue;
				}
				prot = (char*) lpGebaeudePROT + *(unsigned char*) p * 0x24d;
				bld = (BUILDING_RECORD*) meister->home_building.p;
				if (*(unsigned short*) (p + 0x27) == bld->slot_index.u16) {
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
				if (*(unsigned char*) prot == 0x21) {
					continue;
				}
				if (*(int*) (p + 0x61) != 0 && gm_PosToStatsGrid(*(int*) (p + 0x61) + 0x4c, &coord_y, &coord_x) != 0) {
					r = (coord_y * 8 + coord_x) * 0x18;
					weight = 1.0f - ((float) (*(unsigned short*) ((char*) ai_CRIME_GRID_BASE + r)) * 0.125f +
									 (float) (*(unsigned short*) ((char*) ai_CRIME_GRID_BASE + r + 2))) /
										fmax;
				}
				else {
					weight = 0.0f;
				}
				r = gm_RandomMod(100);
				weight = (float) r * weight * 0.01;
				if (cand == 0) {
					best = weight;
				}
				else {
					v = (float) gm_AccumulateTyped2(
							gm_EntitySlotTable + *(unsigned short*) (p + 0x27) * sizeof(ENTITY_RECORD)
						) *
						weight;
					if ((float) gm_AccumulateTyped2(
							gm_EntitySlotTable + *(unsigned short*) (cand + 0x27) * sizeof(ENTITY_RECORD)
						) * best <
						v) {
						best = weight;
					}
					else {
						continue;
					}
				}
				cand = p;
			}
			meister->ai_target_entity_id = *(int*) (cand + 1);
			sprintf(
				buf,
				"ai_CalcMeisterR\xe4uber(): Meister %s sch\xfctzt Geld bei '%s'",
				((char*) meister) + 0x30,
				cand + 5
			);
			memset(msg, 0, sizeof(msg));
			msg[4] = 0x62;
			bld = (BUILDING_RECORD*) meister->home_building.p;
			idx = bld->slot_index.u16;
			((HE_MESSAGE_HEADER*) msg)->f_8.s32 = *(int*) ((char*) gm_EntityIdField + idx * sizeof(ENTITY_RECORD));
			((HE_MESSAGE_HEADER*) msg)->f_c.s32 = bld->entity_id.s32;
			((HE_MESSAGE_HEADER*) msg)->game_time = *(int*) &gm_GameTime;
			((HE_MESSAGE_HEADER*) msg)->game_time_hour.s32 = gm_GameTime.b;
			((HE_MESSAGE_HEADER*) msg)->game_time_slice = gm_GameTime.c;
			((HE_MESSAGE_HEADER*) msg)->game_time_tail.s16 = gm_GameTime.d;
			msg[0x36] = 2;
			*(int*) (msg + 0x58) = -1;
			*(int*) (msg + 0x5c) = *(int*) (cand + 1);
			*(int*) (msg + 0x68) = bld->entity_id.s32;
			query = gm_SetupEntityQuery((char*) bld);
			if (query == 0) {
				sprintf(buf, "ai_CalcMeisterWache() : gm_GetGebaeudeHauptraum() failed !!!");
				return;
			}
			*(int*) (msg + 0x6c) = *(int*) (query + 2);
			for (p = gm_EntitySlotTable; cnt == 0 && (int) (p + 0x165) < ENTITY_SCAN_END + 0x165;
				 p += sizeof(ENTITY_RECORD)) {
				if (*(unsigned short*) p != 0xffff && *(int*) (p + 0x16c) == meister->home_building.s32 &&
					*(unsigned char*) (p + 0x165) != 0 && *(int*) (p + 0x17c) == 0 && *(int*) (p + 0x184) != 0 &&
					*(int*) (*(int*) (p + 0x184) + 0x2c) == *(int*) (*(int*) (p + 0x16c) + 1)) {
					*(int*) (msg + 0x58) = *(int*) (p + 4);
					cnt++;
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
		sprintf(
			buf,
			"ai_CalcMeisterR\xe4uber(): Meister %s m\xf6"
			"chte sich auf die Lauer legen",
			((char*) meister) + 0x30
		);
		memset(msg, 0, sizeof(msg));
		msg[4] = 0x48;
		bld = (BUILDING_RECORD*) meister->home_building.p;
		idx = bld->slot_index.u16;
		((HE_MESSAGE_HEADER*) msg)->f_8.s32 = *(int*) ((char*) gm_EntityIdField + idx * sizeof(ENTITY_RECORD));
		((HE_MESSAGE_HEADER*) msg)->f_c.s32 = bld->entity_id.s32;
		((HE_MESSAGE_HEADER*) msg)->game_time = *(int*) &gm_GameTime;
		((HE_MESSAGE_HEADER*) msg)->game_time_hour.s32 = gm_GameTime.b;
		((HE_MESSAGE_HEADER*) msg)->game_time_slice = gm_GameTime.c;
		((HE_MESSAGE_HEADER*) msg)->game_time_tail.s16 = gm_GameTime.d;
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
			p = gm_EntitySlotTable;
			for (; scanned < limit; p += sizeof(ENTITY_RECORD)) {
				if (scanned >= 4) {
					break;
				}
				if ((int) (p + 0x165) >= ENTITY_SCAN_END + 0x165) {
					break;
				}
				if (*(unsigned short*) p != 0xffff && *(int*) (p + 0x16c) == meister->home_building.s32 &&
					*(unsigned char*) (p + 0x165) != 0 && *(int*) (p + 0x17c) == 0 && *(int*) (p + 0x184) != 0 &&
					*(int*) (*(int*) (p + 0x184) + 0x2c) == *(int*) (*(int*) (p + 0x16c) + 1)) {
					*(int*) (msg + 0x38 + found * 4) = *(int*) (p + 4);
					found++;
					scanned++;
				}
			}
		}
		if (found < 8) {
			for (i = found; i < 8; i++) {
				*(int*) (msg + 0x38 + i * 4) = -1;
			}
		}
		if (((HE_MESSAGE_HEADER*) msg)->f_38 == -1) {
			return;
		}
		if (scanned < 2) {
			return;
		}
		cm_SendCopyEntityData(msg);
	}
	else {
		meister->f_1b4.s32 &= ~0x20;
	}
}
