#include "client_table_names.h"
#include <string.h>

#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/game/building_record.h"
#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/DieGildeAddOn/game/he_message_header.h"
extern int ai_MeisterDebugState;
extern int ai_MeisterAssignedEntityId;
#include "Develop/client_types.h"
extern pos14_7f4c00 gm_GameTime;
void *__cdecl gm_QueryEntities(int, int, int, int, int);
void __cdecl ai_CollectGoodsResources(char *, char *);
void __cdecl ai_PlanMeisterSupplies(char *, char *, int);
void __cdecl ai_ArmMeisterWorkers(char *, char *);
void __cdecl ai_MeisterCollectTrans(char *);
void __cdecl ai_MeisterTrade(char *, char *);
void __cdecl ai_ManageMeisterWorkers(char *);
void __cdecl gm_TryAutoUpgradeBuildingSlots(char *, char *, int);
void __cdecl ai_RequestAusbauUpgrade(char *, char *, int);
void __cdecl ai_BuyStallGoods(char *);
void __cdecl ai_FlagIdleWorkersForRecovery(char *);
void __cdecl ai_DispatchWorkerRecovery(char *);
char *__cdecl ai_CalcAngriff(char *, int);
unsigned short __cdecl gm_RandomMod(int);
double __cdecl gm_RandomFloat01(void);
void *__cdecl cm_SendCopyEntityData(char *);
void *__cdecl gm_StartFilteredEntitySearch(int, int);
void *__cdecl gm_FindNextFilteredEntity(void);
int __cdecl gm_PosToStatsGrid(int, int *, int *);
int __cdecl gm_GetEntityRelation(unsigned short, unsigned short);
char *__cdecl gm_SetupEntityQuery(char *);
BUILDING_RECORD*__cdecl gm_SearchTable67(int);

#if defined(REBREW_GOLDDE)
#define ENTITY_TABLE_BASE 0x79cd40
#define ENTITY_TABLE_END 0x802140
#elif defined(REBREW_GOLD)
#define ENTITY_TABLE_BASE 0x770b80
#define ENTITY_TABLE_END 0x7d5f80
#else
#define ENTITY_TABLE_BASE 0x7f4ca0
#define ENTITY_TABLE_END 0x85a0a0
#endif

#if defined(REBREW_GOLDDE)
#define WACHE_PATROL_GRID 0x947020
#elif defined(REBREW_GOLD)
#define WACHE_PATROL_GRID 0x91ae60
#else
#define WACHE_PATROL_GRID 0x99ef80
#endif

typedef struct Master47de Master47de;

/* ADDRESS: GOLDTL 0x00480330 */
/* ADDRESS: GOLDDE 0x0046f2e0 */
void __cdecl ai_CalcMeisterWache(Master47de* master)
{
	ENTITY_SLOT* meister;
	char msg[0xf8];
	char buf[0x400];
	BUILDING_RECORD* bld;
	char *p;
	char *res;
	char *cand;
	char *it;
	char *name;
	unsigned int action;
	unsigned char kind;
	int idx1;
	int idx2;
	int dist;
	int count;
	int j;
	int i;
	int seen;
	int n;

	meister = (ENTITY_SLOT*) master;
	res = gm_QueryEntities(*(int *) (meister->home_building.s32 + 0x5d), 2, 6, 0, 0x2a);
	if (res != 0) {
		ai_ProductionGoodsCount = 0;
		ai_ResourceCount = 0;
		ai_CollectGoodsResources((char *) meister, res);
		ai_PlanMeisterSupplies((char *) meister, res, *(int *) (meister->home_building.s32 + 0x39));
		ai_ArmMeisterWorkers((char *) meister, res);
		ai_MeisterCollectTrans((char *) meister);
		ai_MeisterTrade((char *) meister, res);
	}
	ai_ManageMeisterWorkers((char *) meister);
	gm_TryAutoUpgradeBuildingSlots(res, (char *) meister, 10);
	ai_RequestAusbauUpgrade(res, (char *) meister, 10);
	ai_BuyStallGoods((char *) meister);
	ai_FlagIdleWorkersForRecovery((char *) meister);
	ai_DispatchWorkerRecovery((char *) meister);
	if (((unsigned short) gm_GameTime.b <= 6)
		|| ((meister->entity_id.s32 + (unsigned int) (unsigned short) gm_GameTime.b) % 3 != 0)) {
		meister->f_1b4.u32 &= 0xffffffdf;
		return;
	}
	if (meister->f_1b4.u32 & 0x20) {
		return;
	}
	meister->f_1b4.u32 |= 0x20;
	seen = 0;
	count = 0;
	for (p = (char *) ENTITY_TABLE_BASE; (int) p < ENTITY_TABLE_END; p += 0x21c) {
		if (*(unsigned char *) (p + 8) == 0) {
			continue;
		}
		if (*(short *) p == -1) {
			continue;
		}
		if (*(unsigned char *) (p + 2) == 0x0a) {
			continue;
		}
		if (*(int *) (p + 0x16c) != meister->home_building.s32) {
			continue;
		}
		if (*(unsigned char *) (p + 0x165) == 0) {
			continue;
		}
		if (*(int *) (p + 0x184) == 0) {
			continue;
		}
		if (*(int *) (*(int *) (p + 0x184) + 0x2c) != *(int *) (meister->home_building.s32 + 1)) {
			continue;
		}
		seen++;
		if (*(int *) (p + 0x17c) == 0) {
			count++;
		}
	}
	if (ai_MeisterDebugState == meister->home_building.s32) {
		ai_MeisterHelperCount = count;
		if (meister->f_1c0 != -1) {
			ai_MeisterAssignedEntityId = (int) gm_SearchTable67(meister->f_1c0);
		}
	}
	i = seen >> 1;
	if (i >= seen - i) {
		i = seen - i;
	}
	if (count < i) {
		sprintf(buf, "ai_CalcMeisterWache(): Meister %s hat gerade keine Leute...", ((char *) meister) + 0x30);
		return;
	}
	bld = (BUILDING_RECORD*) meister->home_building.p;
	kind = *(unsigned char *) (bld->slot_index.u16 * 0x21c + (ENTITY_TABLE_BASE + 2));
	if (kind == 6 || kind == 7) {
		action = gm_RandomMod(3);
		if (action != 0 && meister->f_1c0 != -1 && gm_RandomMod(2) != 0) {
			goto city;
		}
	} else {
		if (gm_RandomFloat01() > 0.85) {
			if (count >= 3 && gm_GameTime.a >= 7 - gm_DifficultyLevel) {
				cand = ai_CalcAngriff((char *) meister, count);
				if (cand != 0) {
					goto umland;
				}
				goto city;
			}
		}
		action = gm_RandomMod(3);
	}
	if (action == 4) {
		cand = ai_CalcAngriff((char *) meister, count);
		if (cand != 0) {
			goto umland;
		}
		goto city;
	}
	if (action != 0) {
		goto check;
	}
city:

	sprintf(buf, "ai_CalcMeisterWache(): Meister %s m\xf6" "chte in der Stadt patroullieren", ((char *) meister) + 0x30);
	cand = (char *) WACHE_PATROL_GRID;
	idx1 = idx2 = 8;
	for (p = cand; (int) p < (WACHE_PATROL_GRID + 0xc0); p += 0x18) {
		i = 8;
		it = p;
		do {
			if ((*(unsigned char *) (cand + 4) == 0)
				|| ((*(unsigned char *) (it + 4) != 0)
					&& (((unsigned int) (*(unsigned short *) cand >> 3) + *(unsigned short *) (cand + 2))
						< ((unsigned int) (*(unsigned short *) it >> 3) + *(unsigned short *) (it + 2))))) {
				cand = it;
			}
			it += 0xc0;
			i--;
		} while (i != 0);
	}
	res = 0;
	it = gm_StartFilteredEntitySearch(1, 6);
	while (it != 0) {
		if ((*(int *) (it + 0x61) != 0)
			&& (gm_PosToStatsGrid(*(int *) (it + 0x61) + 0x4c, &idx1, &idx2) != 0)
			&& (cand == (char *) ((idx1 + idx2 * 8) * 0x18 + WACHE_PATROL_GRID))) {
			if (res == 0) {
				res = it;
			} else {
				i = *(short *) (it + 0x27);
				if (i != -1) {
					dist = gm_GetEntityRelation(meister->entity_index.u16, *(unsigned short *) (res + 0x27));
					j = gm_GetEntityRelation(meister->entity_index.u16, i);
					if (j > dist) {
						res = it;
					}
				}
			}
		}
		it = gm_FindNextFilteredEntity();
	}
	if (res == 0) {
		goto umland;
	}
	sprintf(buf, "ai_CalcMeisterWache(): Meister %s patroulliert bei '%s'", ((char *) meister) + 0x30, res + 5);
	memset(msg, 0, sizeof(msg));
	msg[4] = 0x43;
	bld = (BUILDING_RECORD*) meister->home_building.p;
	i = bld->slot_index.u16;
	((HE_MESSAGE_HEADER*) msg)->f_8.s32 = *(int *) (i * 0x21c + (ENTITY_TABLE_BASE + 4));
	((HE_MESSAGE_HEADER*) msg)->f_c.s32 = bld->entity_id.s32;
	((HE_MESSAGE_HEADER*) msg)->f_28 = gm_GameTime.a;
	((HE_MESSAGE_HEADER*) msg)->f_2c.s32 = gm_GameTime.b;
	((HE_MESSAGE_HEADER*) msg)->f_30 = gm_GameTime.c;
	((HE_MESSAGE_HEADER*) msg)->f_34.u16 = gm_GameTime.d;
	msg[0x36] = 2;
	*(int *) (msg + 0x58) = *(int *) (res + 1);
	*(int *) (msg + 0x5c) = bld->entity_id.s32;
	msg[0x89] = (unsigned char) (gm_RandomMod(4) + 2);
	i = count;
	if (i >= 4) {
		i = 4;
	}
	j = 0;
	if (i > 0) {
		p = (char *) (ENTITY_TABLE_BASE + 0x165);
		do {
			if ((int) p >= (ENTITY_TABLE_END + 0x165)) {
				break;
			}
			if ((*(short *) (p - 0x165) != -1) && (*(int *) (p + 7) == meister->home_building.s32)
				&& (*(unsigned char *) p != 0) && (*(int *) (p + 0x17) == 0)
				&& (*(int *) (p + 0x1f) != 0)
				&& (*(int *) (*(int *) (p + 0x1f) + 0x2c) == *(int *) (*(int *) (p + 7) + 1))) {
				*(int *) (msg + 0x70 + j * 4) = *(int *) (p - 0x161);
				j++;
			}
			p += 0x21c;
		} while (j < i);
	}
	if (j < 4) {
		for (; j < 4; j++) {
			*(int *) (msg + 0x70 + j * 4) = -1;
		}
	}
	if (*(int *) (msg + 0x70) == -1) {
		return;
	}
	cm_SendCopyEntityData(msg);
	return;
check:
	if (action != 1) {
		if (action < 2) {
			return;
		}
		goto umland;
	}
	/* pruefen */
	name = ((char *) meister) + 0x30;
	sprintf(buf, "ai_CalcMeisterWache(): Meister %s m\xf6" "chte Betrieb pr\xfc" "fen", name);
	cand = (char *) WACHE_PATROL_GRID;
	idx1 = idx2 = 8;
	for (p = cand; (int) p < (WACHE_PATROL_GRID + 0xc0); p += 0x18) {
		i = 8;
		it = p;
		do {
			if ((*(unsigned char *) (cand + 4) == 0)
				|| ((*(unsigned char *) (it + 4) != 0)
					&& (((unsigned int) (*(unsigned short *) cand >> 3) + *(unsigned short *) (cand + 2))
						< ((unsigned int) (*(unsigned short *) it >> 3) + *(unsigned short *) (it + 2))))) {
				cand = it;
			}
			it += 0xc0;
			i--;
		} while (i != 0);
	}
	res = 0;
	it = gm_StartFilteredEntitySearch(1, 6);
	while (it != 0) {
		if ((*(int *) (it + 0x61) != 0)
			&& (gm_PosToStatsGrid(*(int *) (it + 0x61) + 0x4c, &idx1, &idx2) != 0)
			&& (cand == (char *) ((idx1 + idx2 * 8) * 0x18 + WACHE_PATROL_GRID))) {
			if (res == 0) {
				res = it;
			} else {
				i = *(short *) (it + 0x27);
				if ((i != -1) && ((*(unsigned char *) (it + 0x5a) & 1) == 0)) {
					dist = gm_GetEntityRelation(meister->entity_index.u16,
										*(unsigned short *) (res + 0x27));
					j = gm_GetEntityRelation(meister->entity_index.u16, i);
					if (j < dist) {
						res = it;
					}
				}
			}
		}
		it = gm_FindNextFilteredEntity();
	}
	if (res != 0) {
		sprintf(buf, "ai_CalcMeisterWache(): Meister %s \xfc" "berpr\xfc" "ft '%s'", name, res + 5);
		memset(msg, 0, sizeof(msg));
		msg[4] = 0x64;
		bld = (BUILDING_RECORD*) meister->home_building.p;
		i = bld->slot_index.u16;
		((HE_MESSAGE_HEADER*) msg)->f_8.s32 = *(int *) (i * 0x21c + (ENTITY_TABLE_BASE + 4));
		((HE_MESSAGE_HEADER*) msg)->f_c.s32 = bld->entity_id.s32;
		((HE_MESSAGE_HEADER*) msg)->f_28 = gm_GameTime.a;
		((HE_MESSAGE_HEADER*) msg)->f_2c.s32 = gm_GameTime.b;
		((HE_MESSAGE_HEADER*) msg)->f_30 = gm_GameTime.c;
		((HE_MESSAGE_HEADER*) msg)->f_34.u16 = gm_GameTime.d;
		msg[0x36] = 1;
		*(int *) (msg + 0x5c) = *(int *) (res + 1);
		*(int *) (msg + 0x60) = bld->entity_id.s32;
		it = gm_SetupEntityQuery((char *) bld);
		if (it == 0) {
			goto failed;
		}
		*(int *) (msg + 0x64) = *(int *) (it + 2);
		*(int *) (msg + 0x58) = -1;
		if (name != 0) {
			return;
		}
		p = (char *) (ENTITY_TABLE_BASE + 0x165);
		n = 0;
		do {
			if ((int) p >= (ENTITY_TABLE_END + 0x165)) {
				break;
			}
			if ((*(short *) (p - 0x165) != -1) && (*(int *) (p + 7) == meister->home_building.s32)
				&& (*(unsigned char *) p != 0) && (*(int *) (p + 0x17) == 0)
				&& (*(int *) (p + 0x1f) != 0)
				&& (*(int *) (*(int *) (p + 0x1f) + 0x2c)
					== *(int *) (*(int *) (p + 7) + 1))) {
				*(int *) (msg + 0x58) = *(int *) (p - 0x161);
				n++;
			}
			p += 0x21c;
		} while (n == 0);
		if (*(int *) (msg + 0x58) == -1) {
			return;
		}
		cm_SendCopyEntityData(msg);
		return;
	}
	goto umland;
	return;
umland:
	sprintf(buf, "ai_CalcMeisterWache(): Meister %s patroulliert im Umland", ((char *) meister) + 0x30);
	memset(msg, 0, sizeof(msg));
	msg[4] = 0x65;
	bld = (BUILDING_RECORD*) meister->home_building.p;
	i = bld->slot_index.u16;
	((HE_MESSAGE_HEADER*) msg)->f_8.s32 = *(int *) (i * 0x21c + (ENTITY_TABLE_BASE + 4));
	((HE_MESSAGE_HEADER*) msg)->f_c.s32 = bld->entity_id.s32;
	((HE_MESSAGE_HEADER*) msg)->f_28 = gm_GameTime.a;
	((HE_MESSAGE_HEADER*) msg)->f_2c.s32 = gm_GameTime.b;
	((HE_MESSAGE_HEADER*) msg)->f_30 = gm_GameTime.c;
	((HE_MESSAGE_HEADER*) msg)->f_34.u16 = gm_GameTime.d;
	msg[0x36] = 2;
	action = gm_RandomMod(8);
	strcpy(msg + 0x58, g_AmbushLocationNames[action & 0xffff]);
	*(int *) (msg + 0x78) = bld->entity_id.s32;
	it = gm_SetupEntityQuery((char *) bld);
	if (it == 0) {
failed:
		sprintf(buf, "ai_CalcMeisterWache() : gm_GetGebaeudeHauptraum() failed !!!");
		return;
	}
	*(int *) (msg + 0x7c) = *(int *) (it + 2);
	i = count;
	if (i >= 6) {
		i = 6;
	}
	j = 0;
	n = 0;
	if (i > 0) {
		p = (char *) (ENTITY_TABLE_BASE + 0x165);
		do {
			if ((int) p >= (ENTITY_TABLE_END + 0x165)) {
				break;
			}
			if ((*(short *) (p - 0x165) != -1) && (*(int *) (p + 7) == meister->home_building.s32)
				&& (*(unsigned char *) p != 0) && (*(int *) (p + 0x17) == 0)
				&& (*(int *) (p + 0x1f) != 0)
				&& (*(int *) (*(int *) (p + 0x1f) + 0x2c) == *(int *) (*(int *) (p + 7) + 1))) {
				*(int *) (msg + 0x38 + n * 4) = *(int *) (p - 0x161);
				n++;
				j++;
			}
			p += 0x21c;
		} while (j < i);
	}
	for (; n < 6; n++) {
		*(int *) (msg + 0x38 + n * 4) = -1;
	}
	if (((HE_MESSAGE_HEADER*) msg)->f_38 != -1 && j > 1) {
		cm_SendCopyEntityData(msg);
	}
}
