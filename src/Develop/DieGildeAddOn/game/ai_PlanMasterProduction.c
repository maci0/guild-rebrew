#include "production_goods.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#if defined(REBREW_GOLD)
extern unsigned short gm_GameTimeHour;
#endif
#include "Develop/DieGildeAddOn/game/goods_plan.h"
#include "Develop/DieGildeAddOn/game/spiel.h"
#include "Develop/DieGildeAddOn/game/object_instance.h"
#include "Develop/DieGildeAddOn/game/entity_slot.h"
extern int ai_MeisterDebugState;
extern int ai_MeisterDebugProdCount;
int gm_QueryEntities(int, int, int, int, int);
void ai_CollectBuildingGoodsPlan(int, int, int);
void ai_TryHireWorker(int);
void gm_TryAutoUpgradeBuildingSlots(int, int, int);
void ai_RequestAusbauUpgrade(int, int, int);
void ai_BuyStallGoods(int);
void ai_FlagWorkerTrainingNeeded(int);
void gm_UpdateWorkerArrival(int);
int ai_CanProduceGood(int, void *, int);
void ai_PlanGoodIngredients(int, void *);
int gm_RandomMod(unsigned short);
int hp_PickWeightedProdItem(int);
int gm_FindCityItemHolder(int);
int gm_eval_SlotVoll(int, int, int);
void sprintf(char *, char *, ...);
void ai_RequestProductionGoods(int);
void ai_PlanResourceRestock(int, int);
void ai_CancelBlockedActions(int, int);
#include "Develop/DieGildeAddOn/game/he_action.h"
void ai_MeisterCollectTrans(int);
void ai_MeisterTrade(int, int);
void ai_DispatchMeisterAction(void *);


typedef struct {
	int v[0x10];
} MEISTER_COPY_BLK64;

#if defined(REBREW_GOLDDE) /* German twin GOLDDE 0x472430: addresses read from its body (D18) */
#define ADDR_99EC10 0x946cb0
#define ADDR_100DC40 0xfb5780
#elif defined(REBREW_GOLD)
#define ADDR_99EC10 0x91aaf0
#define ADDR_100DC40 0xf895c0
#else
#define ADDR_99EC10 0x99ec10
#define ADDR_100DC40 0x100dc40
#endif
typedef struct Master47de Master47de;

#if defined(REBREW_GOLD)
#define PLAN_ADDR(tl, gold, de) (gold)
#elif defined(REBREW_GOLDDE)
#define PLAN_ADDR(tl, gold, de) (de)
#else
#define PLAN_ADDR(tl, gold, de) (tl)
#endif

/* ADDRESS: GOLDTL 0x00483480 */
/* ADDRESS: GOLDDE 0x00472430 */
void ai_PlanMasterProduction(Master47de* master)
{
	int entityRecord;
	OBJECT_INSTANCE* rec1;
	int i;
	struct ARG {
		int kind;
		void* owner;
		void* entry;
		void* rec;
		int zero;
		int k;
		int cur;
		int z1;
		int z2;
	} arg;
	int order[0x20];
	char msg[0x100];
	void* rec0;
	int found;
	int sp;
	int gate;
	short mode;

	entityRecord = (int) master;
	found = 0;
	rec0 =
		(void*) gm_QueryEntities(*(int*) (((ENTITY_SLOT*) entityRecord)->home_building.s32 + 0x5d), 2, 6, found, 0xff);
	if ((int) rec0 == found) {
		return;
	}
	rec1 =
		(void*) gm_QueryEntities(*(int*) (((ENTITY_SLOT*) entityRecord)->home_building.s32 + 0x5d), 2, 6, found, 0x2a);
	if ((int) rec1 == found) {
		return;
	}
	ai_CollectBuildingGoodsPlan(entityRecord, (int) rec0, (int) rec1);
	ai_TryHireWorker(entityRecord);
	gm_TryAutoUpgradeBuildingSlots((int) rec1, entityRecord, 0x4b);
	ai_RequestAusbauUpgrade((int) rec1, entityRecord, 0x19);
	ai_BuyStallGoods(entityRecord);
	ai_FlagWorkerTrainingNeeded(entityRecord);
	ai_SendAction0x8f(entityRecord);
	gm_UpdateWorkerArrival(entityRecord);
	mode = gm_GameTimeHour;
	if (mode == 8 || mode == 0xd) {
		if ((((ENTITY_SLOT*) entityRecord)->f_1b4.u32 & 0x100) == 0) {
			((ENTITY_SLOT*) entityRecord)->f_1bc = found;
			((ENTITY_SLOT*) entityRecord)->f_1b4.u32 |= 0x100;
		}
		else if ((short) ((ENTITY_SLOT*) entityRecord)->f_1bc != (short) found) {
			int n;

			n = ai_ProductionGoodsCount;
			for (i = found; i < n; i++) {
				if (*(int*) (i * 0x58 + (int) ai_ProductionGoodsPlans) == (int) ((ENTITY_SLOT*) entityRecord)->f_1bc) {
					if ((int) *(unsigned short*) (*(int*) (i * 0x58 + (int) ai_ProductionGoodsPlans) * 0x40 + 0x36 +
												  *(int*) ADDR_99EC10) >
							*(int*) (i * 0x58 + (int) ai_ProductionGoodsPlans + 0x40) &&
						(int) *(unsigned short*) (*(int*) (i * 0x58 + (int) ai_ProductionGoodsPlans) * 0x40 + 0x36 +
												  *(int*) ADDR_99EC10)) {
						goto type6;
					}
					if (ai_CanProduceGood(entityRecord, (void*) (i * 0x58 + (int) ai_ProductionGoodsPlans), 1) == 0) {
						goto type6;
					}
					*(unsigned int*) (i * 0x58 + (int) ai_ProductionGoodsPlans + 0x54) |= 8;
					ai_PlanGoodIngredients(entityRecord, (void*) (i * 0x58 + (int) ai_ProductionGoodsPlans));
					((ENTITY_SLOT*) entityRecord)->f_1bc =
						*(unsigned short*) (i * 0x58 + (int) ai_ProductionGoodsPlans);
					goto tail;
				}
			}
			goto type6;
		}
	}
	else {
		int n;

		n = ai_ProductionGoodsCount;
		for (i = 0; i < n; i++) {
			if (*(int*) (i * 0x58 + (int) ai_ProductionGoodsPlans) == (int) ((ENTITY_SLOT*) entityRecord)->f_1bc) {
				if ((int) *(unsigned short*) (*(int*) (i * 0x58 + (int) ai_ProductionGoodsPlans) * 0x40 + 0x36 +
											  *(int*) ADDR_99EC10) <=
						*(int*) (i * 0x58 + (int) ai_ProductionGoodsPlans + 0x40) &&
					ai_CanProduceGood(entityRecord, (void*) (i * 0x58 + (int) ai_ProductionGoodsPlans), 1) != 0) {
					*(unsigned int*) (i * 0x58 + (int) ai_ProductionGoodsPlans + 0x54) |= 8;
					ai_PlanGoodIngredients(entityRecord, (void*) (i * 0x58 + (int) ai_ProductionGoodsPlans));
					((ENTITY_SLOT*) entityRecord)->f_1bc =
						*(unsigned short*) (i * 0x58 + (int) ai_ProductionGoodsPlans);
					found = 1;
				}
				break;
			}
		}
		sp = ((ENTITY_SLOT*) entityRecord)->f_1b4.u32;
		sp &= 0xfffffeffu;
		((ENTITY_SLOT*) entityRecord)->f_1b4.u32 = sp;
		if (found != 0) {
			goto tail;
		}
	}
type6:
	if (*(char*) ((int) *(unsigned short*) (((ENTITY_SLOT*) entityRecord)->home_building.s32 + 0x27) * 0x21c +
				  PLAN_ADDR(0x7f4ca2, 0x770b82, 0x79cd42)) == 6) {
		gate = hp_PickWeightedProdItem(((ENTITY_SLOT*) entityRecord)->home_building.s32);
		if (gate != 0) {
			for (sp = (int) ai_ProductionGoodsPlans, i = 0; sp < (int) ai_TradeCartList; sp = sp + 0x58, i++) {
				if (*(int*) sp == gate) {
					int have;
					int res;

					if (*(int*) (i * 0x58 + (int) ai_ProductionGoodsPlans + 0x1c) > (int) rec1->f_1c.u8[0]) {
						goto shuffle;
					}
					if (*(int*) (i * 0x58 + (int) ai_ProductionGoodsPlans + 0x20) > (int) rec1->f_1c.u8[1]) {
						goto shuffle;
					}
					if ((int) *(unsigned short*) (*(int*) (i * 0x58 + (int) ai_ProductionGoodsPlans) * 0x40 + 0x36 +
												  *(int*) ADDR_99EC10) >
						*(int*) (i * 0x58 + (int) ai_ProductionGoodsPlans + 0x40)) {
						goto shuffle;
					}
					res = gm_FindCityItemHolder(*(int*) (i * 0x58 + (int) ai_ProductionGoodsPlans));
					if (res == 0) {
						goto shuffle;
					}
					have = gm_eval_SlotVoll(res, *(int*) (i * 0x58 + (int) ai_ProductionGoodsPlans), 1000000);
					if (*(int*) (i * 0x58 + (int) ai_ProductionGoodsPlans + 0x3c) +
							(int) *(unsigned short*) (*(int*) (i * 0x58 + (int) ai_ProductionGoodsPlans) * 0x40 + 0x36 +
													  *(int*) ADDR_99EC10) >
						have) {
						goto shuffle;
					}
					if (ai_CanProduceGood(entityRecord, (void*) (i * 0x58 + (int) ai_ProductionGoodsPlans), 1) == 0) {
						if (ai_CanProduceGood(entityRecord, (void*) (i * 0x58 + (int) ai_ProductionGoodsPlans), 0) ==
							0) {
							goto shuffle;
						}
						ai_PlanGoodIngredients(entityRecord, (void*) (i * 0x58 + (int) ai_ProductionGoodsPlans));
						((ENTITY_SLOT*) entityRecord)->f_1bc =
							*(unsigned short*) (i * 0x58 + (int) ai_ProductionGoodsPlans);
						sprintf(
							msg,
							"Produktion von %s starten obwohl Rohstoffe fehlen, da der spieler es so will",
							*(int*) (i * 0x58 + (int) ai_ProductionGoodsPlans) * 0x40 + 1 + *(int*) ADDR_99EC10
						);
						goto tail;
					}
					*(unsigned int*) (i * 0x58 + (int) ai_ProductionGoodsPlans + 0x54) |= 8;
					ai_PlanGoodIngredients(entityRecord, (void*) (i * 0x58 + (int) ai_ProductionGoodsPlans));
					((ENTITY_SLOT*) entityRecord)->f_1bc =
						*(unsigned short*) (i * 0x58 + (int) ai_ProductionGoodsPlans);
					sprintf(
						msg,
						"Produktion von %s starten, da Humanplayer es so will.",
						*(int*) (i * 0x58 + (int) ai_ProductionGoodsPlans) * 0x40 + 1 + *(int*) ADDR_99EC10
					);
					goto tail;
				}
			}
		}
	}
shuffle:
	for (i = 0; i < 0x20; i++) {
		order[i] = i;
	}
	for (i = 0; i < 0x20; i++) {
		int r;
		int j;

		r = gm_RandomMod(0x20) & 0xffff;
		j = order[i];
		order[i] = order[r];
		order[r] = j;
	}
	for (i = 0; i < ai_ProductionGoodsCount; i++) {
		int have;
		int res;
		char kind;

		if ((*(unsigned int*) (order[i] * 0x58 + (int) ai_ProductionGoodsPlans + 0x54) & 0x400) != 0) {
			continue;
		}
		kind = *(char*) (*(int*) (order[i] * 0x58 + (int) ai_ProductionGoodsPlans) * 0x40 + *(int*) ADDR_99EC10);
		if ((kind == 0x17 || kind == 0x25) && *(int*) (order[i] * 0x58 + (int) ai_ProductionGoodsPlans + 0x3c) >= 5) {
			continue;
		}
		if ((int) rec1->f_1c.u8[0] < *(int*) (order[i] * 0x58 + (int) ai_ProductionGoodsPlans + 0x1c)) {
			continue;
		}
		if ((int) rec1->f_1c.u8[1] < *(int*) (order[i] * 0x58 + (int) ai_ProductionGoodsPlans + 0x20)) {
			continue;
		}
		if (*(int*) (order[i] * 0x58 + (int) ai_ProductionGoodsPlans + 0x40) <
			(int) *(unsigned short*) (*(int*) (order[i] * 0x58 + (int) ai_ProductionGoodsPlans) * 0x40 + 0x36 +
									  *(int*) ADDR_99EC10)) {
			continue;
		}
		res = gm_FindCityItemHolder(*(int*) (order[i] * 0x58 + (int) ai_ProductionGoodsPlans));
		if (res == 0) {
			continue;
		}
		have = gm_eval_SlotVoll(res, *(int*) (order[i] * 0x58 + (int) ai_ProductionGoodsPlans), 1000000);
		if (have < *(int*) (order[i] * 0x58 + (int) ai_ProductionGoodsPlans + 0x3c) +
					   (int) *(unsigned short*) (*(int*) (order[i] * 0x58 + (int) ai_ProductionGoodsPlans) * 0x40 +
												 0x36 + *(int*) ADDR_99EC10)) {
			continue;
		}
		if (ai_CanProduceGood(entityRecord, (void*) (order[i] * 0x58 + (int) ai_ProductionGoodsPlans), 1) != 0) {
			*(unsigned int*) (order[i] * 0x58 + (int) ai_ProductionGoodsPlans + 0x54) |= 8;
			ai_PlanGoodIngredients(entityRecord, (void*) (order[i] * 0x58 + (int) ai_ProductionGoodsPlans));
			((ENTITY_SLOT*) entityRecord)->f_1bc = *(unsigned short*) (order[i] * 0x58 + (int) ai_ProductionGoodsPlans);
			sprintf(
				msg,
				"Produktion von %s starten",
				*(int*) (order[i] * 0x58 + (int) ai_ProductionGoodsPlans) * 0x40 + 1 + *(int*) ADDR_99EC10
			);
			goto tail;
		}
	}
	for (i = 0; i < ai_ProductionGoodsCount; i++) {
		int have;
		int res;
		char kind;

		if ((*(unsigned int*) (order[i] * 0x58 + (int) ai_ProductionGoodsPlans + 0x54) & 0x400) != 0) {
			continue;
		}
		kind = *(char*) (*(int*) (order[i] * 0x58 + (int) ai_ProductionGoodsPlans) * 0x40 + *(int*) ADDR_99EC10);
		if ((kind == 0x17 || kind == 0x25) && *(int*) (order[i] * 0x58 + (int) ai_ProductionGoodsPlans + 0x3c) >= 5) {
			continue;
		}
		if ((int) rec1->f_1c.u8[0] < *(int*) (order[i] * 0x58 + (int) ai_ProductionGoodsPlans + 0x1c)) {
			continue;
		}
		if ((int) rec1->f_1c.u8[1] < *(int*) (order[i] * 0x58 + (int) ai_ProductionGoodsPlans + 0x20)) {
			continue;
		}
		if (*(int*) (order[i] * 0x58 + (int) ai_ProductionGoodsPlans + 0x40) <
			(int) *(unsigned short*) (*(int*) (order[i] * 0x58 + (int) ai_ProductionGoodsPlans) * 0x40 + 0x36 +
									  *(int*) ADDR_99EC10)) {
			continue;
		}
		res = gm_FindCityItemHolder(*(int*) (order[i] * 0x58 + (int) ai_ProductionGoodsPlans));
		if (res == 0) {
			continue;
		}
		have = gm_eval_SlotVoll(res, *(int*) (order[i] * 0x58 + (int) ai_ProductionGoodsPlans), 1000000);
		if (have < *(int*) (order[i] * 0x58 + (int) ai_ProductionGoodsPlans + 0x3c) +
					   (int) *(unsigned short*) (*(int*) (order[i] * 0x58 + (int) ai_ProductionGoodsPlans) * 0x40 +
												 0x36 + *(int*) ADDR_99EC10)) {
			continue;
		}
		if (ai_CanProduceGood(entityRecord, (void*) (order[i] * 0x58 + (int) ai_ProductionGoodsPlans), 0) != 0) {
			ai_PlanGoodIngredients(entityRecord, (void*) (order[i] * 0x58 + (int) ai_ProductionGoodsPlans));
			((ENTITY_SLOT*) entityRecord)->f_1bc = *(unsigned short*) (order[i] * 0x58 + (int) ai_ProductionGoodsPlans);
			sprintf(
				msg,
				"Produktion von %s starten obwohl Rohstoffe fehlen",
				*(int*) (order[i] * 0x58 + (int) ai_ProductionGoodsPlans) * 0x40 + 1 + *(int*) ADDR_99EC10
			);
			goto tail;
		}
	}
	((ENTITY_SLOT*) entityRecord)->f_1bc = 0;
tail:
	ai_RequestProductionGoods((int) rec1);
	ai_PlanResourceRestock(entityRecord, (int) rec1);
	{
		unsigned int* fl;
		int n;

		fl = (unsigned int*) ((int) ai_ProductionGoodsPlans + 0x54);
		n = ai_ProductionGoodsCount;
		for (i = n; i > 0; i--) {
			if ((*fl & 8) != 0) {
				int* src;
				unsigned short* pt;
				int k;

				src = (int*) ((char*) fl - 0x50);
				pt = (unsigned short*) ((fl[-0x15] << 6) + *(int*) ADDR_99EC10 + fl[-0x15] + 0x26);
				for (k = 0; k < 4; k++) {
					if (*(int*) (*src * 0x40 + PLAN_ADDR(0x100b0e8, 0xf86a68, 0xfb2c28)) < (int) (unsigned int) *pt) {
						*fl &= 0xfffffff7u;
					}
					pt++;
					src++;
				}
			}
			fl += 0x16;
		}
		for (i = 0; i < ai_ProductionGoodsCount; i++) {
			unsigned int* fl2;

			fl2 = (unsigned int*) (i * 0x58 + ((int) ai_ProductionGoodsPlans + 0x54));
			if ((*fl2 & 0x400) != 0) {
				*fl2 &= 0xfffffff7u;
			}
		}
	}
	{
		int* pp;
		int n;

		pp = (int*) PLAN_ADDR(0x100b0c4, 0xf86a44, 0xfb2c04);
		for (n = ai_ResourceCount; n > 0; n--) {
			if ((pp[0xe] & 0x400) != 0 && (pp[0xe] & 0x10) != 0 && *pp >= 0) {
				unsigned int* fl;

				fl = (unsigned int*) (*pp * 0x58 + ((int) ai_ProductionGoodsPlans + 0x54));
				*(unsigned int*) (*pp * 0x58 + ((int) ai_ProductionGoodsPlans + 0x54)) |= 0x10;
			}
			pp += 0x10;
		}
	}
	if (ai_MeisterDebugState == ((ENTITY_SLOT*) entityRecord)->home_building.s32) {
		int* pp;

		pp = (int*) ai_ProductionGoodsPlans + 1;
		for (i = 0; ai_TrackedGoodPlanCount < 4 && i < ai_ProductionGoodsCount; i++) {
			int dst;
			int* src;
			int* q;
			int n2;

			src = pp - 1;
			dst = ai_TrackedGoodPlanCount * 0x58 + PLAN_ADDR(0x100dc60, 0xf895e0, 0xfb57a0);
			*(PRODUCTION_GOODS_RECORD*) dst = *(PRODUCTION_GOODS_RECORD*) src;
			for (q = pp, n2 = 4; n2 > 0; n2--, q++) {
				int id;

				id = *q;
				if (id >= 0) {
					int* s2;
					int* d2;

					s2 = (int*) ((char*) ai_ResourceRequests + id * 0x40);
					d2 = (int*) ((*(int*) (ai_TrackedGoodPlanCount * 4 + ADDR_100DC40) + ai_TrackedGoodPlanCount * 4) *
									 0x40 +
								 PLAN_ADDR(0x100df20, 0xf898a0, 0xfb5a60));
					*(MEISTER_COPY_BLK64*) d2 = *(MEISTER_COPY_BLK64*) s2;
					*(int*) (ai_TrackedGoodPlanCount * 4 + ADDR_100DC40) += 1;
				}
			}
			ai_TrackedGoodPlanCount += 1;
			pp += 0x16;
		}
	}
	ai_CancelBlockedActions(entityRecord, 4);
	arg.cur = 0;
	rec0 = (void*) PLAN_ADDR(0x7f4ca2, 0x770b82, 0x79cd42);
	for (; (int) rec0 < PLAN_ADDR(0x85a0a2, 0x7d5f82, 0x802142); rec0 = (void*) ((char*) rec0 + 0x21c)) {
		if (*(char*) ((int) rec0 + 6) != 0 && *(short*) ((int) rec0 - 2) != -1 && *(char*) rec0 != 0xa) {
			if (*(int*) ((int) rec0 + 0x16a) == ((ENTITY_SLOT*) entityRecord)->home_building.s32 &&
				*(char*) ((int) rec0 + 0x163) != 0 && *(int*) ((int) rec0 + 0x182) != 0 &&
				*(int*) (*(int*) ((int) rec0 + 0x182) + 0x2c) == *(int*) (*(int*) ((int) rec0 + 0x16a) + 1) &&
				(*(char**) ((int) rec0 + 0x17a) == 0 || **(char**) ((int) rec0 + 0x17a) == 4)) {
				((void (*)(int, int, int, int)) he_AssignActionSlot)(
					((ENTITY_SLOT*) entityRecord)->home_building.s32,
					0,
					*(unsigned short*) ((int) rec0 - 2),
					0
				);
				arg.cur++;
			}
		};
	}
	if (ai_MeisterDebugState == ((ENTITY_SLOT*) entityRecord)->home_building.s32) {
		ai_MeisterHelperCount = arg.cur;
	}
	ai_StartGrabpflege(entityRecord);
	arg.k = 0;
	{
		unsigned int* fl;
		int n;

		fl = (unsigned int*) ((int) ai_ProductionGoodsPlans + 0x54);
		n = ai_ProductionGoodsCount;
		for (i = n; i > 0; i--) {
			if ((*fl & 8) != 0) {
				arg.k++;
			}
			if ((*fl & 0x10) != 0) {
				arg.k++;
			}
			fl += 0x16;
		}
	}
	if (arg.k >= arg.cur) {
		arg.k = arg.cur;
	}
	if (arg.cur == 0 || arg.k == 0) {
		ai_MeisterCollectTrans(entityRecord);
		ai_MeisterTrade(entityRecord, (int) rec1);
		return;
	}
	arg.owner = (void*) entityRecord;
	arg.rec = rec1;
	arg.zero = 0;
	arg.z2 = 0;
	arg.z1 = 0;
	sp = (int) ai_ProductionGoodsPlans + 0x54;
	for (i = 0; i < ai_ProductionGoodsCount; i++, sp += 0x58) {
		unsigned int fv;
		unsigned int* fl;

		fl = (unsigned int*) sp;
		fv = *fl;
		if ((fv & 0x10) != 0) {
			if ((fv & 0x400) != 0) {
				arg.entry = ((char*) fl - 0x54);
				arg.kind = 0x8c;
				ai_DispatchMeisterAction(&arg);
				if (ai_MeisterDebugState == ((ENTITY_SLOT*) entityRecord)->home_building.s32 &&
					ai_MeisterDebugProdCount < 4) {
					int dst;

					dst = ai_MeisterDebugProdCount * 0x58 + PLAN_ADDR(0x100ddc0, 0x100ddc0, 0xfb5900);
					*(PRODUCTION_GOODS_RECORD*) dst = *(PRODUCTION_GOODS_RECORD*) arg.entry;
					ai_MeisterDebugProdCount += 1;
				}
			}
		}
		else if ((fv & 8) != 0) {
			arg.entry = ((char*) fl - 0x54);
			arg.kind = 4;
			ai_DispatchMeisterAction(&arg);
			if (ai_MeisterDebugState == ((ENTITY_SLOT*) entityRecord)->home_building.s32 &&
				ai_MeisterDebugProdCount < 4) {
				int dst;

				dst = ai_MeisterDebugProdCount * 0x58 + PLAN_ADDR(0x100ddc0, 0x100ddc0, 0xfb5900);
				*(PRODUCTION_GOODS_RECORD*) dst = *(PRODUCTION_GOODS_RECORD*) arg.entry;
				ai_MeisterDebugProdCount += 1;
			}
		}
	}
	ai_MeisterCollectTrans(entityRecord);
	ai_MeisterTrade(entityRecord, (int) rec1);
}
