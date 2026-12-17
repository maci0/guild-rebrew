/* AI: a master decides to recruit thieves (Gesetze/slavery economy screen logic). */
#include "Develop/DieGildeAddOn/game/building_prototype.h"
#include "Develop/DieGildeAddOn/game/building_record.h"
#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/DieGildeAddOn/game/goods_plan.h"
#include "Develop/DieGildeAddOn/game/object_instance.h"
#include "Develop/DieGildeAddOn/game/object_prototype.h"
#include "Develop/client_types.h"

#include <stdio.h>
#include <string.h>
typedef struct GOLDTL_Msg481 {
	int f0;                     /* 0x00 */
	unsigned char message_type; /* 0x04 */
	char pad5[3];
	int owner_entity_id;         /* 0x08 */
	int home_building_entity_id; /* 0x0c */
	char pad10[0x18];
	int game_time;                      /* 0x28 */
	int game_time_hour;                 /* 0x2c */
	int game_time_slice;                /* 0x30 */
	unsigned short game_time_tail_word; /* 0x34 */
	unsigned char f36;                  /* 0x36 */
	char pad37[1];
	int candidate_entity_ids[8]; /* 0x38 */
	int f58;                     /* 0x58 */
	int f5c;                     /* 0x5c */
	int f60;                     /* 0x60 */
	char pad64[0x1c];
	int f80; /* 0x80 */
	char pad84[0x74];
} GOLDTL_Msg481; /* SIZE 0xf8 */
#include "Develop/DieGildeAddOn/game/entity_record.h"
extern unsigned short gm_GameTimeHour;
extern int gm_GameTime;
extern int gm_GameTimeSliceDword;
extern unsigned char* lpObjektePROT;
extern unsigned char* lpGebaeudeINST;
extern unsigned char gm_CrimeGrid[];
extern LightState ai_MeisterDebugState;
#include "Develop/DieGildeAddOn/game/game_data.h"
extern int ai_MeisterAssignedEntityId;
extern char* ai_TrackedGoodPlanEntries;
extern unsigned short* gm_CityEntity;

int gm_QueryEntities(int, int, int, ...);
int gm_NextEntityQueryMatch(void);
int gm_ResolveEntityById(int, int*, int, int);
void ai_CollectGoodsResources(int, int);
void ai_PlanMeisterSupplies(int, int, int);
void ai_ArmMeisterWorkers(int, int);
void ai_MeisterCollectTrans(int);
void ai_MeisterTrade(int, int);
void ai_ManageMeisterWorkers(int);
void gm_TryAutoUpgradeBuildingSlots(int, int, int);
void ai_RequestAusbauUpgrade(int, int, int);
void ai_BuyStallGoods(int);
void ai_FlagIdleWorkersForRecovery(int);
void ai_DispatchWorkerRecovery(int);
void ai_CalcAngriff(int, int);
int gm_SearchTable67(int);
int gm_PosToStatsGrid(int, int*, int*);
int gm_CalcOwnerAndStockValue(unsigned char*, int);
int gm_AccumulateTyped2(unsigned char*);
int gm_CheckEntityType(unsigned char*);
int gm_GetBuildingTypeCategory(unsigned int);
int he_HasNoActiveAction0x62(unsigned char*);
void cm_SendCopyEntityData(GOLDTL_Msg481*);
int he_StartHandlungSearch(int, int, int, int, int);
int he_fn_Handlung(void);
unsigned short gm_RandomMod(int);
float gm_RandomFloat01(void);

#define MIN(a, b) ((a) < (b) ? (a) : (b))

typedef struct Master47de Master47de;

extern short gm_GameTimeTailWord;
extern char gm_SlotTableKindView[];
extern char gm_EntityNameField[];
extern char g_entity_base[];
#if defined(REBREW_GOLDDETL) /* German twins GOLDDETL 0x470360: paired native operands (D18) */
#define ADDR_7F4E05 0x79cea5
#define ADDR_85A205 0x8022a5
#else
#define ADDR_7F4E05 0x7f4e05
#define ADDR_85A205 0x85a205
#endif
/* ADDRESS: GOLDTL 0x004813b0 */
/* ADDRESS: GOLDDETL 0x00470360 */
void ai_CalcMeisterDiebe(Master47de* master)
{
	ENTITY_SLOT* rec;
	GOLDTL_Msg481 msg;
	char text[0x400];
	float factor;
	float maxfactor;
	int match;
	int i;
	int cx;
	float best_score;
	int cy;
	int saved;
	char* owner;
	unsigned char* ent;
	int total;
	int found;
	int sel;
	int j;
	int n;
	unsigned char* e;
	unsigned char* best;
	unsigned char* handle;

	rec = (ENTITY_SLOT*) master;
	handle = 0;
	saved = (int) handle;
	found = gm_QueryEntities(*(int*) (rec->home_building.s32 + 0x5d), 2, 6, 0, 0x116);
	for (;;) {
		if (found == 0) {
			break;
		}
		if (gm_ResolveEntityById(0, (int*) &ent, 0, *(int*) (found + 6)) != 0 &&
			*(((char*) &((OBJECT_PROTOTYPE*) lpObjektePROT)[(unsigned int) ((OBJECT_INSTANCE*) ent)->type.u16])) == 2) {
			handle = (unsigned char*) found;
		}
		found = gm_NextEntityQueryMatch();
		if (handle == 0) {
			continue;
		}
		break;
	}
	saved = (int) handle;
	if (handle == 0) {
		goto common;
	}
	ai_ProductionGoodsCount = 0;
	ai_ResourceCount = 0;
	ai_CollectGoodsResources((int) rec, (int) handle);
	ai_PlanMeisterSupplies((int) rec, (int) handle, *(int*) (rec->home_building.s32 + 0x39));
	ai_ArmMeisterWorkers((int) rec, (int) handle);
	if (ai_MeisterDebugState.owner == rec->home_building.s32 && ai_TrackedGoodPlanCount < 4) {
		j = 0;
		n = ai_ResourceCount;
		e = (unsigned char*) ai_ResourceRequests;
		do {
			if (j >= n) {
				break;
			}
			{
				unsigned char* src = e;
				e = e + 0x40;
				memcpy(&ai_TrackedGoodPlanEntries[ai_TrackedGoodPlanCount * 0x40], src, 0x40);
			}
			ai_TrackedGoodPlanCount = ai_TrackedGoodPlanCount + 1;
			j = j + 1;
		} while (ai_TrackedGoodPlanCount < 4);
	}
	ai_MeisterCollectTrans((int) rec);
	ai_MeisterTrade((int) rec, saved);
common:
	ai_ManageMeisterWorkers((int) rec);
	gm_TryAutoUpgradeBuildingSlots(saved, (int) rec, 10);
	ai_RequestAusbauUpgrade(saved, (int) rec, 10);
	ai_BuyStallGoods((int) rec);
	if (gm_QueryEntities(*(int*) (rec->home_building.s32 + 0x5d), 2, 6, 0, 0x60) != 0) {
		ai_FlagIdleWorkersForRecovery((int) rec);
	}
	ai_DispatchWorkerRecovery((int) rec);
	if (gm_GameTimeHour <= 6 || (rec->entity_id.s32 + ((unsigned int) gm_GameTimeHour & 0xffff)) % 3 != 0) {
		rec->f_1b4.u32 = rec->f_1b4.u32 & 0xffffffdf;
		return;
	}
	if ((rec->f_1b4.u32 & 0x20) != 0) {
		return;
	}
	rec->f_1b4.u32 = rec->f_1b4.u32 | 0x20;
	total = 0;
	match = 0;
	{
		int ea = ((int) gm_EntitySlotTable);
		while (ea < ((int) g_entity_base)) {
			e = (unsigned char*) ea;
			if (e[8] > 0 && *(unsigned short*) e != 0xffff && e[2] != 0x0a &&
				*(int*) (e + 0x16c) == rec->home_building.s32 && e[0x165] != 0 &&
				(ent = *(unsigned char**) (e + 0x184)) != 0 &&
				*(int*) (ent + 0x2c) == *(int*) (*(int*) (e + 0x16c) + 1)) {
				total = total + 1;
				if (*(int*) (e + 0x17c) == 0) {
					match = match + 1;
				}
			}
			ea = ea + sizeof(ENTITY_RECORD);
		}
	}
	if (rec->home_building.s32 == ai_MeisterDebugState.owner) {
		ai_MeisterHelperCount = match;
		if (rec->ai_target_entity_id != -1) {
			ai_MeisterAssignedEntityId = gm_SearchTable67(rec->ai_target_entity_id);
		}
	}
	j = total >> 1;
	if (j >= total - j) {
		j = total - j;
	}
	if (match < j) {
		owner = (char*) (((unsigned char*) rec) + 0x30);
		sprintf(text, "ai_CalcMeisterDiebe(): Meister %s hat gerade keine Leute...", owner);
		return;
	}
	{
		unsigned char type = ((unsigned char*) ((
			int
		) gm_SlotTableKindView))[(unsigned int) (*(unsigned short*) (rec->home_building.s32 + 0x27)) * 0x21c];
		if (type == 6 || type == 7) {
			sel = gm_RandomMod(2) & 0xffff;
			if (sel != 0 && rec->ai_target_entity_id != -1 && (gm_RandomMod(2) & 0xffff) != 0) {
				goto L176c;
			}
		}
		else {
			if (gm_RandomFloat01() > 0.85 && match >= 3 && gm_GameTime >= 7 - gm_DifficultyLevel) {
				goto L1e70;
			}
			sel = gm_RandomMod(3) & 0xffff;
		}
	}
	if (sel == 1) {
		if (gm_RandomFloat01() < 0.95) {
			goto L2267;
		}
		owner = (char*) (((unsigned char*) rec) + 0x30);
		sprintf(text, "ai_CalcMeisterDiebe(): Meister %s m\366chte entf\374hren", owner);
		maxfactor = 0;
		cy = 8;
		cx = 8;
		{
			int pa;
			int qa;
			int b;
			for (pa = (int) gm_CrimeGrid + 2; pa < (int) gm_CrimeGrid + 0xc2; pa = pa + 0x18) {
				qa = pa;
				for (b = 8; b != 0; b--) {
					float f = (float) *(unsigned short*) (qa - 2) * 0.125f + (float) *(unsigned short*) qa;
					if (!(maxfactor > f)) {
						maxfactor = f;
					}
					qa = qa + 0xc0;
				}
			}
		}
		goto L1e81;
	}
	if (sel == 0) {
		goto L176c;
	}
	if (sel == 3) {
		goto L1e70;
	}
	if (sel > 1) {
		goto L2267;
	}
	return;

L176c:
	owner = (char*) (((unsigned char*) rec) + 0x30);
	sprintf(text, "ai_CalcMeisterDiebe(): Meister %s m\366chte einbrechen", owner);
	if (rec->ai_target_entity_id != -1) {
		best = e = (unsigned char*) gm_SearchTable67(rec->ai_target_entity_id);
		if (e == 0) {
			rec->ai_target_entity_id = -1;
		}
		else if (*(unsigned short*) (e + 0x27) == *(unsigned short*) (rec->home_building.s32 + 0x27)) {
			rec->ai_target_entity_id = -1;
		}
	}
	if (rec->ai_target_entity_id == -1) {
		maxfactor = 0;
		cx = 8;
		cy = 8;
		{
			int pa;
			int qa;
			int b;
			for (pa = (int) gm_CrimeGrid + 2; pa < (int) gm_CrimeGrid + 0xc2; pa = pa + 0x18) {
				qa = pa;
				for (b = 8; b != 0; b--) {
					float f = (float) *(unsigned short*) (qa - 2) * 0.125f + (float) *(unsigned short*) qa;
					if (!(f < maxfactor)) {
						maxfactor = f;
					}
					qa = qa + 0xc0;
				}
			}
		}
		if (maxfactor == 0.0f) {
			maxfactor = 1.0f;
		}
		best = 0;
		i = 0x100;
		e = lpGebaeudeINST;
		for (;;) {
			if (*e != 0) {
				unsigned char* bld = (unsigned char*) &((BUILDING_PROTOTYPE*) lpGebaeudePROT)[(unsigned int) *e];
				unsigned short hid = *(unsigned short*) (e + 0x27);
				unsigned short hsel = *(unsigned short*) (rec->home_building.s32 + 0x27);
				if (hid != hsel && hid != 0xffff && (e[0x5a] & 1) == 0 && hid != *gm_CityEntity &&
					gm_CheckEntityType(e) == 0 && *bld != '!' && he_HasNoActiveAction0x62(e) != 0) {
					int node = *(int*) (e + 0x61);
					if (node == 0 || gm_PosToStatsGrid(node + 0x4c, &cx, &cy) == 0) {
						factor = 0;
					}
					else {
						int off = (cy + cx * 8) * 0x18;
						factor = 1.0f - ((float) *(unsigned short*) (gm_CrimeGrid + off) * 0.125f +
										 (float) *(unsigned short*) (gm_CrimeGrid + off + 2)) /
											maxfactor;
					}
					j = gm_GetBuildingProtLevel(e);
					factor = (8.0f - (float) j) * factor * 0.5;
					factor = (float) (gm_RandomMod(100) & 0xffff) * factor * 0.01;
					if (best != 0) {
						int a2 = gm_CalcOwnerAndStockValue(e, saved != 0);
						float fa = (float) a2 * factor;
						int b2 = gm_CalcOwnerAndStockValue(best, saved != 0);
						if (!(fa > (float) b2 * best_score)) {
							goto L1a0c2;
						}
						best_score = factor;
					}
					else {
						best_score = factor;
					}
					best = e;
				}
			}
		L1a0c2:
			e = e + 0xa9;
			if (--i == 0) {
				break;
			}
		}
		if (best == 0) {
			rec->ai_target_entity_id = -1;
			goto L2267;
		}
		rec->ai_target_entity_id = *(int*) (best + 1);
	}
	if (best == 0) {
		goto L2267;
	}
	found = gm_QueryEntities(*(int*) (rec->home_building.s32 + 0x5d), 1, 0, 0xca);
	for (;;) {
		if (found == 0) {
			goto Lcae;
		}
		if (*(int*) (found + 0x2a) == *(int*) (best + 1)) {
			if (*(unsigned char*) (found + 0x37) >= 0x5f) {
				break;
			}
			factor = (float) *(unsigned char*) (found + 0x37);
			sel = gm_RandomMod(0x14) & 0xffff;
			if (factor < (float) sel + (float) *(unsigned char*) (found + 0x36) * 2.0f) {
				goto Lcae;
			}
			break;
		}
		found = gm_NextEntityQueryMatch();
	}
	found = he_StartHandlungSearch(2, 0, 0x40, 3, *(int*) (rec->home_building.s32 + 1));
	for (;;) {
		if (found == 0) {
			break;
		}
		if (*(int*) (found + 0xac) == *(int*) (best + 1)) {
			goto Lc7e;
		}
		found = he_fn_Handlung();
	}
	found = he_StartHandlungSearch(2, 0, 0x3f, 3, *(int*) (rec->home_building.s32 + 1));
	for (;;) {
		if (found == 0) {
			break;
		}
		if (*(int*) (best + 1) == *(int*) (found + 0xac)) {
			goto Lc7e;
		}
		found = he_fn_Handlung();
	}
	owner = (char*) (((unsigned char*) rec) + 0x30);
	sprintf(text, "ai_CalcMeisterDiebe(): Meister %s bricht bei '%s' ein", owner, (char*) (best + 5));
	memset(&msg, 0, sizeof msg);
	{
		BUILDING_RECORD* h = (BUILDING_RECORD*) rec->home_building.s32;
		msg.message_type = 0x3f;
		msg.owner_entity_id = *(int*) ((unsigned int) h->slot_index.u16 * 0x21c + ((int) gm_EntityIdField));
		msg.home_building_entity_id = h->entity_id.s32;
		msg.game_time = gm_GameTime;
		msg.game_time_hour = *(int*) &gm_GameTimeHour;
		msg.game_time_slice = gm_GameTimeSliceDword;
		msg.game_time_tail_word = *(unsigned short*) ((int) &gm_GameTimeTailWord);
		msg.f36 = 1;
		msg.f58 = *(int*) (best + 1);
		msg.f5c = h->entity_id.s32;
	}
	n = match;
	if (n >= 8) {
		n = 8;
	}
	i = 0;
	if (n > 0) {
		unsigned char* p = (unsigned char*) ADDR_7F4E05;
		while ((int) p < ADDR_85A205) {
			if (*(unsigned short*) (p - 0x165) != 0xffff && *(int*) (p + 7) == rec->home_building.s32 && *p != 0 &&
				*(int*) (p + 0x17) == 0 && *(int*) (p + 0x1f) != 0 &&
				*(int*) (*(int*) (p + 0x1f) + 0x2c) == *(int*) (*(int*) (p + 7) + 1)) {
				msg.candidate_entity_ids[i] = *(int*) (p - 0x161);
				i = i + 1;
			}
			p = p + 0x21c;
			if (i >= n) {
				break;
			}
		}
	}
	if (i < 8) {
		for (; i < 8; i++) {
			msg.candidate_entity_ids[i] = -1;
		}
	}
	if (msg.candidate_entity_ids[0] != -1) {
		cm_SendCopyEntityData(&msg);
	}
	rec->ai_target_entity_id = -1;
	return;

Lc7e:
	owner = (char*) (((unsigned char*) rec) + 0x30);
	sprintf(
		text,
		"ai_CalcMeisterDiebe(): Meister %s hat aber noch eine Spionage bei '%s' nicht beendet",
		owner,
		(char*) (best + 5)
	);
	return;

Lcae:
	found = he_StartHandlungSearch(2, 0, 0x40, 3, *(int*) (rec->home_building.s32 + 1));
	for (;;) {
		if (found == 0) {
			break;
		}
		if (*(int*) (found + 0xac) == *(int*) (best + 1)) {
			goto Le3e;
		}
		found = he_fn_Handlung();
	}
	found = he_StartHandlungSearch(2, 0, 0x3f, 3, *(int*) (rec->home_building.s32 + 1));
	for (;;) {
		if (found == 0) {
			break;
		}
		if (*(int*) (found + 0xac) == *(int*) (best + 1)) {
			goto Le3e;
		}
		found = he_fn_Handlung();
	}
	owner = (char*) (((unsigned char*) rec) + 0x30);
	sprintf(text, "ai_CalcMeisterDiebe(): Meister %s spioniert bei '%s'", owner, (char*) (best + 5));
	memset(&msg, 0, sizeof msg);
	{
		BUILDING_RECORD* h = (BUILDING_RECORD*) rec->home_building.s32;
		msg.message_type = 0x40;
		msg.owner_entity_id = *(int*) ((unsigned int) h->slot_index.u16 * 0x21c + ((int) gm_EntityIdField));
		msg.home_building_entity_id = h->entity_id.s32;
		msg.game_time = gm_GameTime;
		msg.game_time_hour = *(int*) &gm_GameTimeHour;
		msg.game_time_slice = gm_GameTimeSliceDword;
		msg.game_time_tail_word = *(unsigned short*) ((int) &gm_GameTimeTailWord);
		msg.f36 = 1;
		msg.f58 = *(int*) (best + 1);
		msg.f5c = h->entity_id.s32;
	}
	n = match;
	if (n >= 8) {
		n = 8;
	}
	i = 0;
	if (n > 0) {
		unsigned char* p = (unsigned char*) ADDR_7F4E05;
		while ((int) p < ADDR_85A205) {
			if (*(unsigned short*) (p - 0x165) != 0xffff && *(int*) (p + 7) == rec->home_building.s32 && *p != 0 &&
				*(int*) (p + 0x17) == 0 && *(int*) (p + 0x1f) != 0 &&
				*(int*) (*(int*) (p + 0x1f) + 0x2c) == *(int*) (*(int*) (p + 7) + 1)) {
				msg.candidate_entity_ids[i] = *(int*) (p - 0x161);
				i = i + 1;
			}
			p = p + 0x21c;
			if (i >= n) {
				break;
			}
		}
	}
	if (i < 8) {
		for (; i < 8; i++) {
			msg.candidate_entity_ids[i] = -1;
		}
	}
	cm_SendCopyEntityData(&msg);
	return;

Le3e:
	owner = (char*) (((unsigned char*) rec) + 0x30);
	sprintf(
		text,
		"ai_CalcMeisterDiebe(): Meister %s hat schon eine Spionage bei '%s' laufen",
		owner,
		(char*) (best + 5)
	);
	return;

L1e70:
	ai_CalcAngriff((int) rec, (int) handle);
	goto L2267;

L1e81:
	if (maxfactor == 0.0f) {
		maxfactor = 1.0f;
	}
	best = 0;
	i = 0x100;
	e = lpGebaeudeINST;
	for (;;) {
		if (*e != 0) {
			int cat = gm_GetBuildingTypeCategory(*e);
			unsigned short hid = *(unsigned short*) (e + 0x27);
			unsigned short hsel = *(unsigned short*) (rec->home_building.s32 + 0x27);
			if (hid != hsel && hid != 0xffff && (e[0x5a] & 1) == 0 && cat != 3 && cat != 5 && cat != 0) {
				unsigned char* candidate = (unsigned char*) ((int) gm_EntitySlotTable) + (unsigned int) hid * 0x21c;
				BUILDING_RECORD* q = (BUILDING_RECORD*) *(int*) ((unsigned char*) ((int) gm_EntitySlotTable) +
																 (unsigned int) hid * 0x21c + 0x16c);
				if ((q == 0 || q->slot_index.u16 != hsel) &&
					((unsigned char*) ((int) gm_EntitySlotTable))[(unsigned int) hid * 0x21c + 2] <= 7) {
					int node = *(int*) (e + 0x61);
					if (node == 0 || gm_PosToStatsGrid(node + 0x4c, &cx, &cy) == 0) {
						factor = 0;
					}
					else {
						int off = (cy + cx * 8) * 0x18;
						factor = 1.0f - ((float) *(unsigned short*) (gm_CrimeGrid + off) * 0.125f +
										 (float) *(unsigned short*) (gm_CrimeGrid + off + 2)) /
											maxfactor;
					}
					factor = (float) (gm_RandomMod(100) & 0xffff) * factor * 0.01;
					if (best != 0) {
						int a2 = gm_AccumulateTyped2(
							(unsigned char*) ((int) gm_EntitySlotTable) +
							(unsigned int) *(unsigned short*) (e + 0x27) * 0x21c
						);
						float fa = (float) a2 * factor;
						int b2 = gm_AccumulateTyped2(
							(unsigned char*) ((int) gm_EntitySlotTable) +
							(unsigned int) *(unsigned short*) (best + 0x27) * 0x21c
						);
						if (!(fa > (float) b2 * best_score)) {
							goto L1a0c;
						}
						best_score = factor;
					}
					else {
						best_score = factor;
					}
					best = e;
				}
			}
		}
	L1a0c:
		e = e + 0xa9;
		if (--i == 0) {
			break;
		}
	}
	if (gm_QueryEntities(*(int*) (rec->home_building.s32 + 0x5d), 1, 0, 0x65) == 0 || best == 0 ||
		*(int*) (rec->home_building.s32 + 0x65) != -1) {
		goto L2267;
	}
	if (he_StartHandlungSearch(2, 0, 0x3c, 3, *(int*) (rec->home_building.s32 + 1)) != 0) {
		return;
	}
	owner = (char*) (((unsigned char*) rec) + 0x30);
	sprintf(
		text,
		"ai_CalcMeisterDiebe(): Meister %s entf\374hrt %s aus '%s'",
		owner,
		(char*) (best + 5),
		(char*) ((unsigned int) *(unsigned short*) (best + 0x27) * 0x21c + ((int) gm_EntityNameField))
	);
	memset(&msg, 0, sizeof msg);
	{
		BUILDING_RECORD* h = (BUILDING_RECORD*) rec->home_building.s32;
		msg.message_type = 0x3c;
		msg.owner_entity_id = *(int*) ((unsigned int) h->slot_index.u16 * 0x21c + ((int) gm_EntityIdField));
		msg.home_building_entity_id = h->entity_id.s32;
		msg.game_time = gm_GameTime;
		msg.game_time_hour = *(int*) &gm_GameTimeHour;
		msg.game_time_slice = gm_GameTimeSliceDword;
		msg.game_time_tail_word = *(unsigned short*) ((int) &gm_GameTimeTailWord);
		msg.f36 = 1;
		msg.f58 = *(int*) ((unsigned int) *(unsigned short*) (best + 0x27) * 0x21c + ((int) gm_EntityIdField));
		msg.f5c = *(int*) (best + 1);
		msg.f60 = h->entity_id.s32;
	}
	n = MIN(match, gm_RandomMod(3) + 1);
	i = 0;
	if (n > 0) {
		unsigned char* p = (unsigned char*) ADDR_7F4E05;
		while ((int) p < ADDR_85A205) {
			if (*(unsigned short*) (p - 0x165) != 0xffff && *(int*) (p + 7) == rec->home_building.s32 && *p != 0 &&
				*(int*) (p + 0x17) == 0 && *(int*) (p + 0x1f) != 0 &&
				*(int*) (*(int*) (p + 0x1f) + 0x2c) == *(int*) (*(int*) (p + 7) + 1)) {
				msg.candidate_entity_ids[i] = *(int*) (p - 0x161);
				i = i + 1;
			}
			p = p + 0x21c;
			if (i >= n) {
				break;
			}
		}
	}
	if (i < 8) {
		for (; i < 8; i++) {
			msg.candidate_entity_ids[i] = -1;
		}
	}
	if (msg.candidate_entity_ids[0] != -1) {
		cm_SendCopyEntityData(&msg);
	}
	rec->ai_target_entity_id = -1;
	return;

L2267:
	owner = (char*) (((unsigned char*) rec) + 0x30);
	sprintf(text, "ai_CalcMeisterDiebe(): Meister %s m\366chte Taschen dieben", owner);
	memset(&msg, 0, sizeof msg);
	{
		BUILDING_RECORD* h = (BUILDING_RECORD*) rec->home_building.s32;
		unsigned int id = h->slot_index.u16;
		msg.message_type = 0x61;
		msg.owner_entity_id = *(int*) ((unsigned int) h->slot_index.u16 * 0x21c + ((int) gm_EntityIdField));
		msg.home_building_entity_id = h->entity_id.s32;
		msg.game_time = gm_GameTime;
		msg.game_time_hour = *(int*) &gm_GameTimeHour;
		msg.game_time_slice = gm_GameTimeSliceDword;
		msg.game_time_tail_word = *(unsigned short*) ((int) &gm_GameTimeTailWord);
		msg.f36 = 1;
		msg.f80 = *(int*) ((unsigned int) h->slot_index.u16 * 0x21c + ((int) gm_EntityIdField));
	}
	n = match;
	if (n >= 8) {
		n = 8;
	}
	i = 0;
	if (n > 0) {
		unsigned char* p = (unsigned char*) ADDR_7F4E05;
		while ((int) p < ADDR_85A205) {
			if (*(unsigned short*) (p - 0x165) != 0xffff && *(int*) (p + 7) == rec->home_building.s32 && *p != 0 &&
				*(int*) (p + 0x17) == 0 && *(int*) (p + 0x1f) != 0 &&
				*(int*) (*(int*) (p + 0x1f) + 0x2c) == *(int*) (*(int*) (p + 7) + 1)) {
				msg.candidate_entity_ids[i] = *(int*) (p - 0x161);
				i = i + 1;
			}
			p = p + 0x21c;
			if (i >= n) {
				break;
			}
		}
	}
	if (i < 8) {
		for (; i < 8; i++) {
			msg.candidate_entity_ids[i] = -1;
		}
	}
	if (msg.candidate_entity_ids[0] != -1) {
		cm_SendCopyEntityData(&msg);
	}
	return;
}
