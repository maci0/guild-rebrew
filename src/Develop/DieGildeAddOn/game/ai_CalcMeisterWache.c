#include "Develop/DieGildeAddOn/game/building_record.h"
#include "Develop/DieGildeAddOn/game/crime_grid_fields.h"
#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/game/he_message_header.h"
#include "Develop/client_types.h"
#include "client_table_names.h"

#include <string.h>
extern LightState ai_MeisterDebugState;
extern pos14_7f4c00 gm_GameTime;
void* gm_QueryEntities(int, int, int, int, int);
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
char* ai_CalcAngriff(char*, int);
unsigned short gm_RandomMod(int);
double gm_RandomFloat01(void);
void* cm_SendCopyEntityData(char*);
void* gm_StartFilteredEntitySearch(int, int);
void* gm_FindNextFilteredEntity(void);
int gm_PosToStatsGrid(int, int*, int*);
int gm_GetEntityRelation(unsigned short, unsigned short);
char* gm_SetupEntityQuery(char*);
BUILDING_RECORD* gm_SearchTable67(int);

#if defined(REBREW_GOLD)
extern unsigned char g_slot_table[];
#define ENTITY_TABLE_BASE ((int) g_slot_table)
#else
#define ENTITY_TABLE_BASE ((int) gm_EntitySlotTable)
#endif
extern unsigned char g_entity_base[];
extern char gm_CrimeGrid[];
#define ENTITY_TABLE_END ((int) g_entity_base)
#define WACHE_PATROL_GRID ((int) gm_CrimeGrid)

typedef struct Master47de Master47de;

/* ADDRESS: GOLDTL 0x00480330 */
/* ADDRESS: GOLDDETL 0x0046f2e0 */
/* ADDRESS: GOLDDE 0x00480e70 */
void ai_CalcMeisterWache(Master47de* master)
{
	char msg[0xf8];
	char buf[0x400];
	register int count;
	register ENTITY_SLOT* meister;
	int action;
	BUILDING_RECORD* bld;
	char* p;
	register char* res;
	char* cand;
	register char* it;
	volatile char* name;
	register int seen;
	unsigned char kind;
	volatile int dist;
	int idx1;
	int idx2;
	int j;
	int i;
	int n;
	register int sel;

	meister = (ENTITY_SLOT*) master;
	res = gm_QueryEntities(*(int*) (meister->home_building.s32 + 0x5d), 2, 6, 0, 0x2a);
	if (res != 0) {
		ai_ProductionGoodsCount = 0;
		ai_ResourceRequestCount = 0;
		ai_CollectGoodsResources((char*) meister, res);
		ai_PlanMeisterSupplies((char*) meister, res, *(int*) (meister->home_building.s32 + 0x39));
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
	if (((unsigned short) gm_GameTime.b <= 6) ||
		((meister->entity_id.s32 + (unsigned int) (unsigned short) gm_GameTime.b) % 3 != 0)) {
		meister->f_1b4.u32 &= 0xffffffdf;
		return;
	}
	if (meister->f_1b4.u32 & 0x20) {
		return;
	}
	meister->f_1b4.u32 |= 0x20;
	seen = 0;
	count = 0;
	for (p = (char*) ENTITY_TABLE_BASE; (int) (p + 2) < ENTITY_TABLE_END + 2; p += 0x21c) {
		if (*(unsigned char*) (p + 8) == 0) {
			continue;
		}
		if (*(unsigned short*) p == 0xffff) {
			continue;
		}
		if (*(unsigned char*) (p + 2) == 0x0a) {
			continue;
		}
		if (*(int*) (p + 0x16c) != meister->home_building.s32) {
			continue;
		}
		if (*(unsigned char*) (p + 0x165) == 0) {
			continue;
		}
		if (*(int*) (p + 0x184) == 0) {
			continue;
		}
		if (*(int*) (*(int*) (p + 0x16c) + 1) != *(int*) (*(int*) (p + 0x184) + 0x2c)) {
			continue;
		}
		seen++;
		if (*(int*) (p + 0x17c) == 0) {
			count++;
		}
	}
	if (ai_MeisterDebugState.owner == meister->home_building.s32) {
		ai_MeisterHelperCount = count;
		if (meister->ai_target_entity_id != -1) {
			ai_MeisterAssignedEntityId = (int) gm_SearchTable67(meister->ai_target_entity_id);
		}
	}
	i = seen >> 1;
	if (i >= seen - i) {
		i = seen - i;
	}
	if (count < i) {
		sprintf(buf, "ai_CalcMeisterWache(): Meister %s hat gerade keine Leute...", ((char*) meister) + 0x30);
		return;
	}
	bld = (BUILDING_RECORD*) meister->home_building.p;
	i = bld->slot_index.u16;
	n = i * 0x21c;
	kind = *(unsigned char*) (n + (ENTITY_TABLE_BASE + 2));
	if (kind == 6 || kind == 7) {
		action = gm_RandomMod(3);
		if (action != 0 && meister->ai_target_entity_id != -1 && gm_RandomMod(2) != 0) {
			goto city;
		}
	}
	else {
		if (gm_RandomFloat01() > 0.85) {
			if (count >= 3 && gm_GameTime.a >= (7 - gm_DifficultyLevel)) {
				cand = ai_CalcAngriff((char*) meister, count);
				if (cand != 0) {
					goto umland;
				}
				goto city;
			}
		}
		action = gm_RandomMod(3);
	}
	if (action == 4) {
		cand = ai_CalcAngriff((char*) meister, count);
		if (cand != 0) {
			goto umland;
		}
		goto city;
	}
	if (action == 0) {
		goto city;
	}
	goto check;
city:

	sprintf(
		buf,
		"ai_CalcMeisterWache(): Meister %s m\xf6"
		"chte in der Stadt patroullieren",
		((char*) meister) + 0x30
	);
	cand = (char*) WACHE_PATROL_GRID;
	idx2 = 8;
	idx1 = idx2;
	for (p = cand; (int) p < (WACHE_PATROL_GRID + 0xc0); p += 0x18) {
		i = 8;
		it = p;
		do {
			if ((*(unsigned char*) (cand + CRIME_GRID_PATROL_CANDIDATE_OFFSET) == 0) ||
				((*(unsigned char*) (it + CRIME_GRID_PATROL_CANDIDATE_OFFSET) != 0) &&
				 (((int) (*(unsigned short*) it >> 3) + *(unsigned short*) (it + 2)) >
				  ((int) (*(unsigned short*) cand >> 3) + *(unsigned short*) (cand + 2))))) {
				cand = it;
			}
			it += 0xc0;
			i--;
		} while (i != 0);
	}
	res = 0;
	it = gm_StartFilteredEntitySearch(1, 6);
	res = 0;
	while (it != 0) {
		if ((*(int*) (it + 0x61) != 0) && (gm_PosToStatsGrid(*(int*) (it + 0x61) + 0x4c, &idx1, &idx2) != 0) &&
			(cand == (char*) ((idx2 + idx1 * 8) * 0x18 + WACHE_PATROL_GRID))) {
			if (res == 0) {
				res = it;
			}
			else {
				sel = *(unsigned short*) (it + 0x27);
				if (sel != 0xffff) {
					dist = gm_GetEntityRelation(meister->entity_index.u16, (*(unsigned short*) (res + 0x27) & 0xffff));
					j = gm_GetEntityRelation(meister->entity_index.u16, (sel & 0xffff));
					if (j > dist) {
						res = it;
					}
				}
			}
		}
		it = gm_FindNextFilteredEntity();
	}
	if (res != 0) {
		sprintf(buf, "ai_CalcMeisterWache(): Meister %s patroulliert bei '%s'", ((char*) meister) + 0x30, res + 5);
		memset(msg, 0, sizeof(msg));
		msg[4] = 0x43;
		bld = (BUILDING_RECORD*) meister->home_building.p;
		i = bld->slot_index.u16;
		n = i * 0x21c;
		((HE_MESSAGE_HEADER*) msg)->f_8.s32 = *(int*) (n + (ENTITY_TABLE_BASE + 4));
		((HE_MESSAGE_HEADER*) msg)->f_c.s32 = bld->entity_id.s32;
		((HE_MESSAGE_HEADER*) msg)->game_time = gm_GameTime.a;
		((HE_MESSAGE_HEADER*) msg)->game_time_hour.s32 = gm_GameTime.b;
		((HE_MESSAGE_HEADER*) msg)->game_time_slice = gm_GameTime.c;
		((HE_MESSAGE_HEADER*) msg)->game_time_tail.u16 = gm_GameTime.d;
		msg[0x36] = 2;
		*(int*) (msg + 0x58) = *(int*) (res + 1);
		*(int*) (msg + 0x5c) = bld->entity_id.s32;
		msg[0x89] = (unsigned char) (gm_RandomMod(4) + 2);
		i = count;
		if (i >= 4) {
			i = 4;
		}
		j = 0;
		if (i > 0) {
			sel = 0xffff;
			for (p = (char*) ENTITY_TABLE_BASE; i > j; p += 0x21c) {
				if ((int) (p + 0x165) >= (ENTITY_TABLE_END + 0x165)) {
					break;
				}
				if ((*(short*) p != (short) sel) && (*(int*) (p + 0x16c) == meister->home_building.s32) &&
					(*(unsigned char*) (p + 0x165) != 0) && (*(int*) (p + 0x17c) == 0) && (*(int*) (p + 0x184) != 0) &&
					(*(int*) (*(int*) (p + 0x184) + 0x2c) == *(int*) (*(int*) (p + 0x16c) + 1))) {
					*(int*) (msg + 0x70 + j * 4) = *(int*) (p + 4);
					j++;
				}
			}
		}
		if (j < 4) {
			for (; j < 4; j++) {
				*(int*) (msg + 0x70 + j * 4) = -1;
			}
		}
		if (*(int*) (msg + 0x70) == -1) {
			return;
		}
		cm_SendCopyEntityData(msg);
		return;
	}
	goto umland;
check:
	if (action == 1) {
		/* pruefen */
		name = ((char*) meister) + 0x30;
		sprintf(
			buf,
			"ai_CalcMeisterWache(): Meister %s m\xf6"
			"chte Betrieb pr\xfc"
			"fen",
			name
		);
		cand = (char*) WACHE_PATROL_GRID;
		idx1 = idx2 = 8;
		for (p = cand; (int) p < (WACHE_PATROL_GRID + 0xc0); p += 0x18) {
			i = 8;
			it = p;
			do {
				if ((*(unsigned char*) (cand + CRIME_GRID_PATROL_CANDIDATE_OFFSET) == 0) ||
					((*(unsigned char*) (it + CRIME_GRID_PATROL_CANDIDATE_OFFSET) != 0) &&
					 (((int) (*(unsigned short*) it >> 3) + *(unsigned short*) (it + 2)) >
					  ((int) (*(unsigned short*) cand >> 3) + *(unsigned short*) (cand + 2))))) {
					cand = it;
				}
				it += 0xc0;
				i--;
			} while (i != 0);
		}
		res = 0;
		it = gm_StartFilteredEntitySearch(1, 6);
		while (it != 0) {
			if ((*(int*) (it + 0x61) != 0) && (gm_PosToStatsGrid(*(int*) (it + 0x61) + 0x4c, &idx1, &idx2) != 0) &&
				(cand == (char*) ((idx1 * 8 + idx2) * 0x18 + WACHE_PATROL_GRID))) {
				if (res == 0) {
					res = it;
				}
				else {
					sel = *(unsigned short*) (it + 0x27);
					if ((sel != 0xffff) && ((*(unsigned char*) (it + 0x5a) & 1) == 0)) {
						dist =
							gm_GetEntityRelation(meister->entity_index.u16, (*(unsigned short*) (res + 0x27) & 0xffff));
						j = gm_GetEntityRelation(meister->entity_index.u16, (sel & 0xffff));
						if (j < dist) {
							res = it;
						}
					}
				}
			}
			it = gm_FindNextFilteredEntity();
		}
		if (res != 0) {
			sprintf(
				buf,
				"ai_CalcMeisterWache(): Meister %s \xfc"
				"berpr\xfc"
				"ft '%s'",
				name,
				res + 5
			);
			memset(msg, 0, sizeof(msg));
			msg[4] = 0x64;
			bld = (BUILDING_RECORD*) meister->home_building.p;
			i = bld->slot_index.u16;
			n = i * 0x21c;
			((HE_MESSAGE_HEADER*) msg)->f_8.s32 = *(int*) (n + (ENTITY_TABLE_BASE + 4));
			((HE_MESSAGE_HEADER*) msg)->game_time = gm_GameTime.a;
			((HE_MESSAGE_HEADER*) msg)->f_c.s32 = bld->entity_id.s32;
			((HE_MESSAGE_HEADER*) msg)->game_time_hour.s32 = gm_GameTime.b;
			((HE_MESSAGE_HEADER*) msg)->game_time_slice = gm_GameTime.c;
			((HE_MESSAGE_HEADER*) msg)->game_time_tail.u16 = gm_GameTime.d;
			msg[0x36] = 1;
			*(int*) (msg + 0x5c) = *(int*) (res + 1);
			*(int*) (msg + 0x60) = bld->entity_id.s32;
			it = gm_SetupEntityQuery((char*) bld);
			if (it == 0) {
				goto failed;
			}
			*(int*) (msg + 0x64) = *(int*) (it + 2);
			j = -1;
			*(int*) (msg + 0x58) = j;
			if (name != 0) {
				return;
			}
			p = (char*) ENTITY_TABLE_BASE;
			n = 0;
			do {
				if ((int) (p + 0x165) >= (ENTITY_TABLE_END + 0x165)) {
					break;
				}
				if ((*(unsigned short*) p != 0xffff) && (*(int*) (p + 0x16c) == meister->home_building.s32) &&
					(*(unsigned char*) (p + 0x165) != 0) && (*(int*) (p + 0x17c) == 0) && (*(int*) (p + 0x184) != 0) &&
					(*(int*) (*(int*) (p + 0x184) + 0x2c) == *(int*) (*(int*) (p + 0x16c) + 1))) {
					j = *(int*) (p + 4);
					*(int*) (msg + 0x58) = j;
					n++;
				}
				p += 0x21c;
			} while (n == 0);
			if (j == -1) {
				return;
			}
			cm_SendCopyEntityData(msg);
			return;
		}
		goto umland;
	}
	if (action < 2) {
		return;
	}
	goto umland;
umland:
	sprintf(buf, "ai_CalcMeisterWache(): Meister %s patroulliert im Umland", ((char*) meister) + 0x30);
	memset(msg, 0, sizeof(msg));
	msg[4] = 0x65;
	bld = (BUILDING_RECORD*) meister->home_building.p;
	i = bld->slot_index.u16;
	n = i * 0x21c;
	((HE_MESSAGE_HEADER*) msg)->f_8.s32 = *(int*) (n + (ENTITY_TABLE_BASE + 4));
	((HE_MESSAGE_HEADER*) msg)->f_c.s32 = bld->entity_id.s32;
	((HE_MESSAGE_HEADER*) msg)->game_time = gm_GameTime.a;
	((HE_MESSAGE_HEADER*) msg)->game_time_hour.s32 = gm_GameTime.b;
	((HE_MESSAGE_HEADER*) msg)->game_time_slice = gm_GameTime.c;
	((HE_MESSAGE_HEADER*) msg)->game_time_tail.u16 = gm_GameTime.d;
	msg[0x36] = 2;
	action = gm_RandomMod(8);
	strcpy(msg + 0x58, g_AmbushLocationNames[action & 0xffff]);
	*(int*) (msg + 0x78) = bld->entity_id.s32;
	it = gm_SetupEntityQuery((char*) bld);
	if (it == 0) {
	failed:
		sprintf(buf, "ai_CalcMeisterWache() : gm_GetGebaeudeHauptraum() failed !!!");
		return;
	}
	*(int*) (msg + 0x7c) = *(int*) (it + 2);
	i = count;
	if (i >= 6) {
		i = 6;
	}
	j = 0;
	n = 0;
	if (i > 0) {
		for (p = (char*) ENTITY_TABLE_BASE; j < i; p += 0x21c) {
			if ((int) (p + 0x165) >= (ENTITY_TABLE_END + 0x165)) {
				break;
			}
			if ((*(unsigned short*) p != 0xffff) && (*(int*) (p + 0x16c) == meister->home_building.s32) &&
				(*(unsigned char*) (p + 0x165) != 0) && (*(int*) (p + 0x17c) == 0) && (*(int*) (p + 0x184) != 0) &&
				(*(int*) (*(int*) (p + 0x184) + 0x2c) == *(int*) (*(int*) (p + 0x16c) + 1))) {
				*(int*) (msg + 0x38 + n * 4) = *(int*) (p + 4);
				n++;
				j++;
			}
		}
	}
	for (; n < 6; n++) {
		*(int*) (msg + 0x38 + n * 4) = -1;
	}
	if (((HE_MESSAGE_HEADER*) msg)->f_38 == -1) {
		return;
	}
	if (j < 2) {
		return;
	}
	cm_SendCopyEntityData(msg);
}
