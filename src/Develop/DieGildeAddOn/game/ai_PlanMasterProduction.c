#include "production_goods.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/game/goods_plan.h"
#include "Develop/DieGildeAddOn/game/spiel.h"
#include "Develop/DieGildeAddOn/game/object_instance.h"
#include "Develop/DieGildeAddOn/game/entity_slot.h"
extern int ai_MeisterDebugState;
extern int ai_MeisterDebugProdCount;
int __cdecl gm_QueryEntities(int, int, int, int, int);
void __cdecl ai_CollectBuildingGoodsPlan(int, int, int);
void __cdecl ai_TryHireWorker(int);
void __cdecl gm_TryAutoUpgradeBuildingSlots(int, int, int);
void __cdecl ai_RequestAusbauUpgrade(int, int, int);
void __cdecl ai_BuyStallGoods(int);
void __cdecl ai_FlagWorkerTrainingNeeded(int);
void __cdecl gm_UpdateWorkerArrival(int);
int __cdecl ai_CanProduceGood(int, void *, int);
void __cdecl ai_PlanGoodIngredients(int, void *);
int __cdecl gm_RandomMod(unsigned short);
int __cdecl hp_PickWeightedProdItem(int);
int __cdecl gm_FindCityItemHolder(int);
int __cdecl gm_eval_SlotVoll(int, int, int);
void __cdecl sprintf(char *, char *, ...);
void __cdecl ai_RequestProductionGoods(int);
void __cdecl ai_PlanResourceRestock(int, int);
void __cdecl ai_CancelBlockedActions(int, int);
void __cdecl he_AssignActionSlot(int, int, int, int);
void __cdecl ai_MeisterCollectTrans(int);
void __cdecl ai_MeisterTrade(int, int);
void __cdecl ai_DispatchMeisterAction(void *);




typedef struct {
	int v[0x10];
} MEISTER_COPY_BLK64;

#if defined(REBREW_GOLDDE) /* German twin GOLDDE 0x472430: addresses read from its body (D18) */
#define ADDR_99EC10 0xffff25
#define ADDR_100DC40 0xfb5760
#elif defined(REBREW_GOLD)
extern unsigned short gm_GameTimeHour;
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
void __cdecl ai_PlanMasterProduction(Master47de* master)
{
	int entityRecord;
	OBJECT_INSTANCE* rec1;
	int i;
	struct ARG {
		int kind;
		void *owner;
		void *entry;
		void *rec;
		int zero;
		int k;
		int cur;
		int z1;
		int z2;
	} arg;
	int order[0x20];
	char msg[0x100];
	void *rec0;
	int found;
	void *sp;
	int gate;
	short mode;

	entityRecord = (int) master;
	found = 0;
	rec0 = (void *) gm_QueryEntities(*(int *) (((ENTITY_SLOT*) entityRecord)->home_building.s32 + 0x5d), 2, 6, 0, 0xff);
	if (rec0 == 0) {
		return;
	}
	rec1 = (void *) gm_QueryEntities(*(int *) (((ENTITY_SLOT*) entityRecord)->home_building.s32 + 0x5d), 2, 6, 0, 0x2a);
	if (rec1 == 0) {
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
			((ENTITY_SLOT*) entityRecord)->f_1bc = 0;
			((ENTITY_SLOT*) entityRecord)->f_1b4.u32 |= 0x100;
		} else if (((ENTITY_SLOT*) entityRecord)->f_1bc != 0) {
			int n;

			n = ai_ProductionGoodsCount;
			if (n > 0) {
				for (i = 0; i < n; i++) {
					sp = (void *) (i * 0x58 + (int) ai_ProductionGoodsPlans);
					if (*(int *) sp == (int) ((ENTITY_SLOT*) entityRecord)->f_1bc) {
						if (*(int *) ((char *) sp + 0x40) >=
							    (int) *(unsigned short *) (*(int *) sp * 0x41 + 0x36 + *(int *) ADDR_99EC10) &&
						    ai_CanProduceGood(entityRecord, sp, 1) != 0) {
							*(unsigned int *) ((char *) sp + 0x54) |= 8;
							ai_PlanGoodIngredients(entityRecord, sp);
							((ENTITY_SLOT*) entityRecord)->f_1bc = *(unsigned short *) sp;
							goto tail;
						}
						goto type6;
					}
				}
				goto type6;
			}
		}
	} else {
		int n;

		n = ai_ProductionGoodsCount;
		for (i = 0; i < n; i++) {
			sp = (void *) (i * 0x58 + (int) ai_ProductionGoodsPlans);
			if (*(int *) sp == (int) ((ENTITY_SLOT*) entityRecord)->f_1bc) {
				if (*(int *) ((char *) sp + 0x40) >=
					    (int) *(unsigned short *) (*(int *) sp * 0x41 + 0x36 + *(int *) ADDR_99EC10) &&
				    ai_CanProduceGood(entityRecord, sp, 1) != 0) {
					*(unsigned int *) ((char *) sp + 0x54) |= 8;
					ai_PlanGoodIngredients(entityRecord, sp);
					((ENTITY_SLOT*) entityRecord)->f_1bc = *(unsigned short *) sp;
					found = 1;
				}
				break;
			}
		}
		((ENTITY_SLOT*) entityRecord)->f_1b4.u32 &= 0xfffffeffu;
		if (found != 0) {
			goto tail;
		}
	}
type6:
	if (*(char *) ((int) *(unsigned short *) (((ENTITY_SLOT*) entityRecord)->home_building.s32 + 0x27) * 0x21c + PLAN_ADDR(0x7f4ca2, 0x770b82, 0x79cd42)) == 6) {
		gate = hp_PickWeightedProdItem(((ENTITY_SLOT*) entityRecord)->home_building.s32);
		if (gate != 0) {
			for (i = 0; i < 0x20; i++) {
				sp = (void *) (i * 0x58 + (int) ai_ProductionGoodsPlans);
				if (*(int *) sp == gate) {
					int have;
					int res;

					if ((int) rec1->f_1c.u8[0] >= *(int *) ((char *) sp + 0x1c) &&
					    (int) rec1->f_1c.u8[1] >= *(int *) ((char *) sp + 0x20) &&
					    *(int *) ((char *) sp + 0x40) >=
						    (int) *(unsigned short *) (*(int *) sp * 0x41 + 0x36 + *(int *) ADDR_99EC10) &&
					    (res = gm_FindCityItemHolder(*(int *) sp)) != 0) {
						have = gm_eval_SlotVoll(res, *(int *) sp, 1000000);
						if ((int) *(unsigned short *) (*(int *) sp * 0x41 + 0x36 + *(int *) ADDR_99EC10) +
							    *(int *) ((char *) sp + 0x3c) <= have) {
							if (ai_CanProduceGood(entityRecord, sp, 1) != 0) {
								*(unsigned int *) ((char *) sp + 0x54) |= 8;
								ai_PlanGoodIngredients(entityRecord, sp);
								((ENTITY_SLOT*) entityRecord)->f_1bc = *(unsigned short *) sp;
								sprintf(msg,
									"Produktion von %s starten, da Humanplayer es so will.",
									*(int *) sp * 0x41 + 1 + *(int *) ADDR_99EC10);
								goto tail;
							}
							if (ai_CanProduceGood(entityRecord, sp, 0) != 0) {
								ai_PlanGoodIngredients(entityRecord, sp);
								((ENTITY_SLOT*) entityRecord)->f_1bc = *(unsigned short *) sp;
								sprintf(msg,
									"Produktion von %s starten obwohl Rohstoffe fehlen, da der spieler es so will",
									*(int *) sp * 0x41 + 1 + *(int *) ADDR_99EC10);
								goto tail;
							}
						}
					}
					break;
				}
			}
		}
	}
shuffle:
	for (i = 0; i < 0x20; i++) {
		order[i] = i;
	}
	i = 0;
	do {
		int r;
		int j;

		r = gm_RandomMod(0x20) & 0xffff;
		j = order[i];
		i++;
		order[i - 1] = order[r];
		order[r] = j;
	} while (i < 0x20);
	for (i = 0; i < ai_ProductionGoodsCount; i++) {
		int off;
		int typ;
		int have;
		int res;

		off = order[i] * 0x58;
		if ((*(unsigned int *) (off + ((int) ai_ProductionGoodsPlans + 0x54)) & 0x400) != 0) {
			continue;
		}
		typ = *(int *) (off + (int) ai_ProductionGoodsPlans);
		if ((*(char *) (typ * 0x41 + *(int *) ADDR_99EC10) == 0x17 ||
		     *(char *) (typ * 0x41 + *(int *) ADDR_99EC10) == 0x25) &&
		    *(int *) (off + ((int) ai_ProductionGoodsPlans + 0x3c)) < 5) {
			continue;
		}
		if ((int) rec1->f_1c.u8[0] >= *(int *) (off + ((int) ai_ProductionGoodsPlans + 0x1c)) &&
		    (int) rec1->f_1c.u8[1] >= *(int *) (off + ((int) ai_ProductionGoodsPlans + 0x20)) &&
		    *(int *) (off + ((int) ai_ProductionGoodsPlans + 0x40)) >=
			    (int) *(unsigned short *) (typ * 0x41 + 0x36 + *(int *) ADDR_99EC10) &&
		    (res = gm_FindCityItemHolder(typ)) != 0) {
			have = gm_eval_SlotVoll(res, typ, 1000000);
			if ((int) *(unsigned short *) (typ * 0x41 + 0x36 + *(int *) ADDR_99EC10) +
				    *(int *) (off + ((int) ai_ProductionGoodsPlans + 0x3c)) <= have &&
			    ai_CanProduceGood(entityRecord, (void *) (off + (int) ai_ProductionGoodsPlans), 1) != 0) {
				*(unsigned int *) (off + ((int) ai_ProductionGoodsPlans + 0x54)) |= 8;
				ai_PlanGoodIngredients(entityRecord, (void *) (off + (int) ai_ProductionGoodsPlans));
				((ENTITY_SLOT*) entityRecord)->f_1bc = *(unsigned short *) (off + (int) ai_ProductionGoodsPlans);
				sprintf(msg, "Produktion von %s starten",
					*(int *) (off + (int) ai_ProductionGoodsPlans) * 0x41 + 1 + *(int *) ADDR_99EC10);
				goto tail;
			}
		}
	}
	for (i = 0; i < ai_ProductionGoodsCount; i++) {
		int off;
		int typ;
		int have;
		int res;

		off = order[i] * 0x58;
		if ((*(unsigned int *) (off + ((int) ai_ProductionGoodsPlans + 0x54)) & 0x400) != 0) {
			continue;
		}
		typ = *(int *) (off + (int) ai_ProductionGoodsPlans);
		if ((*(char *) (typ * 0x41 + *(int *) ADDR_99EC10) == 0x17 ||
		     *(char *) (typ * 0x41 + *(int *) ADDR_99EC10) == 0x25) &&
		    *(int *) (off + ((int) ai_ProductionGoodsPlans + 0x3c)) < 5) {
			continue;
		}
		if ((int) rec1->f_1c.u8[0] >= *(int *) (off + ((int) ai_ProductionGoodsPlans + 0x1c)) &&
		    (int) rec1->f_1c.u8[1] >= *(int *) (off + ((int) ai_ProductionGoodsPlans + 0x20)) &&
		    *(int *) (off + ((int) ai_ProductionGoodsPlans + 0x40)) >=
			    (int) *(unsigned short *) (typ * 0x41 + 0x36 + *(int *) ADDR_99EC10) &&
		    (res = gm_FindCityItemHolder(typ)) != 0) {
			have = gm_eval_SlotVoll(res, typ, 1000000);
			if ((int) *(unsigned short *) (typ * 0x41 + 0x36 + *(int *) ADDR_99EC10) +
				    *(int *) (off + ((int) ai_ProductionGoodsPlans + 0x3c)) <= have &&
			    ai_CanProduceGood(entityRecord, (void *) (off + (int) ai_ProductionGoodsPlans), 0) != 0) {
				ai_PlanGoodIngredients(entityRecord, (void *) (off + (int) ai_ProductionGoodsPlans));
				((ENTITY_SLOT*) entityRecord)->f_1bc = *(unsigned short *) (off + (int) ai_ProductionGoodsPlans);
				sprintf(msg, "Produktion von %s starten obwohl Rohstoffe fehlen",
					*(int *) (off + (int) ai_ProductionGoodsPlans) * 0x41 + 1 + *(int *) ADDR_99EC10);
				goto tail;
			}
		}
	}
	((ENTITY_SLOT*) entityRecord)->f_1bc = 0;
tail:
	ai_RequestProductionGoods((int) rec1);
	ai_PlanResourceRestock(entityRecord, (int) rec1);
	{
		unsigned int *fl;
		int n;

		fl = (unsigned int *) ((int) ai_ProductionGoodsPlans + 0x54);
		n = ai_ProductionGoodsCount;
		for (i = n; i > 0; i--) {
			if ((*fl & 8) != 0) {
				int *src;
				unsigned short *pt;
				int k;

				src = (int *) ((char *) fl - 0x50);
				pt = (unsigned short *) (fl[-0x15] * 0x41 + 0x26 + *(int *) ADDR_99EC10);
				for (k = 0; k < 4; k++) {
					if (*(int *) (*src * 0x40 + PLAN_ADDR(0x100b0e8, 0xf86a68, 0xfb2c28)) < (int) (unsigned int) *pt) {
						*fl &= 0xfffffff7u;
					}
					pt++;
					src++;
				}
			}
			fl += 0x16;
		}
		for (i = 0; i < ai_ProductionGoodsCount; i++) {
			unsigned int *fl2;

			fl2 = (unsigned int *) (i * 0x58 + ((int) ai_ProductionGoodsPlans + 0x54));
			if ((*fl2 & 0x400) != 0) {
				*fl2 &= 0xfffffff7u;
			}
		}
	}
	{
		int *pp;
		int n;

		pp = (int *) PLAN_ADDR(0x100b0c4, 0xf86a44, 0xfb2c04);
		for (n = ai_ResourceCount; n > 0; n--) {
			if ((pp[0xe] & 0x400) != 0 && (pp[0xe] & 0x10) != 0 && *pp >= 0) {
				unsigned int *fl;

				fl = (unsigned int *) (*pp * 0x58 + ((int) ai_ProductionGoodsPlans + 0x54));
				*fl |= 0x10;
			}
			pp += 0x10;
		}
	}
	if (ai_MeisterDebugState == ((ENTITY_SLOT*) entityRecord)->home_building.s32) {
		int *pp;

		pp = (int *) ((int) ai_ProductionGoodsPlans + 4);
		for (i = 0; i < ai_ProductionGoodsCount && ai_TrackedGoodPlanCount < 4; i++) {
			int dst;
			int *src;
			int j;

			src = pp - 1;
			dst = ai_TrackedGoodPlanCount * 0x58 + PLAN_ADDR(0x100dc60, 0xf895e0, 0xfb57a0);
			*(PRODUCTION_GOODS_RECORD *) dst = *(PRODUCTION_GOODS_RECORD *) src;
			for (j = 0; j < 4; j++) {
				int id;

				id = pp[j];
				if (id >= 0) {
					int *s2;
					int *d2;

					s2 = (int *) ((char *) ai_ResourceRequests + id * 0x40);
					d2 = (int *) ((*(int *) (ai_TrackedGoodPlanCount * 4 + ADDR_100DC40) +
						       ai_TrackedGoodPlanCount * 4) * 0x40 + PLAN_ADDR(0x100df20, 0xf898a0, 0xfb5a60));
					*(MEISTER_COPY_BLK64 *) d2 = *(MEISTER_COPY_BLK64 *) s2;
					*(int *) (ai_TrackedGoodPlanCount * 4 + ADDR_100DC40) += 1;
				}
			}
			ai_TrackedGoodPlanCount += 1;
			pp += 0x16;
		}
	}
	ai_CancelBlockedActions(entityRecord, 4);
	arg.cur = 0;
	sp = (void *) PLAN_ADDR(0x7f4ca2, 0x770b82, 0x79cd42);
	while ((int) sp < PLAN_ADDR(0x85a0a2, 0x7d5f82, 0x802142)) {
		if (*((char *) sp + 6) != 0 && *(short *) ((char *) sp - 2) != -1 &&
		    *(char *) sp != 0xa) {
			if (*(int *) ((char *) sp + 0x16a) == ((ENTITY_SLOT*) entityRecord)->home_building.s32 &&
			    *((char *) sp + 0x163) != 0 &&
			    *(int *) ((char *) sp + 0x182) != 0 &&
			    *(int *) (*(int *) ((char *) sp + 0x182) + 0x2c) ==
				    *(int *) (*(int *) ((char *) sp + 0x16a) + 1) &&
			    (*(char **) ((char *) sp + 0x17a) == 0 ||
			     **(char **) ((char *) sp + 0x17a) == 4)) {
				he_AssignActionSlot(((ENTITY_SLOT*) entityRecord)->home_building.s32, 0, *(short *) ((char *) sp - 2), 0);
				arg.cur++;
			}
		}
		sp = ((char *) sp + 0x21c);
	}
	if (ai_MeisterDebugState == ((ENTITY_SLOT*) entityRecord)->home_building.s32) {
		ai_MeisterHelperCount = arg.cur;
	}
	ai_StartGrabpflege(entityRecord);
	arg.k = 0;
	{
		unsigned int *fl;
		int n;

		fl = (unsigned int *) ((int) ai_ProductionGoodsPlans + 0x54);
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
	if (arg.cur <= arg.k) {
		arg.k = arg.cur;
	}
	if (arg.cur == 0 || arg.k == 0) {
		ai_MeisterCollectTrans(entityRecord);
		ai_MeisterTrade(entityRecord, (int) rec1);
		return;
	}
	arg.owner = (void *) entityRecord;
	arg.rec = rec1;
	arg.zero = 0;
	arg.z2 = 0;
	arg.z1 = 0;
	for (i = 0; i < ai_ProductionGoodsCount; i++) {
		unsigned int fv;
		unsigned int *fl;

		fl = (unsigned int *) (i * 0x58 + ((int) ai_ProductionGoodsPlans + 0x54));
		fv = *fl;
		if ((fv & 0x10) == 0) {
			if ((fv & 8) != 0) {
				arg.kind = 4;
				arg.entry = ((char *) fl - 0x54);
				ai_DispatchMeisterAction(&arg);
				if (ai_MeisterDebugState == ((ENTITY_SLOT*) entityRecord)->home_building.s32 && ai_MeisterDebugProdCount < 4) {
					int dst;

					dst = ai_MeisterDebugProdCount * 0x58 + PLAN_ADDR(0x100ddc0, 0x100ddc0, 0xfb5900);
					*(PRODUCTION_GOODS_RECORD *) dst = *(PRODUCTION_GOODS_RECORD *) arg.entry;
					ai_MeisterDebugProdCount += 1;
				}
			}
		} else if ((fv & 0x400) != 0) {
			arg.kind = 0x8c;
			arg.entry = ((char *) fl - 0x54);
			ai_DispatchMeisterAction(&arg);
			if (ai_MeisterDebugState == ((ENTITY_SLOT*) entityRecord)->home_building.s32 && ai_MeisterDebugProdCount < 4) {
				int dst;

				dst = ai_MeisterDebugProdCount * 0x58 + PLAN_ADDR(0x100ddc0, 0x100ddc0, 0xfb5900);
				*(PRODUCTION_GOODS_RECORD *) dst = *(PRODUCTION_GOODS_RECORD *) arg.entry;
				ai_MeisterDebugProdCount += 1;
			}
		}
	}
	ai_MeisterCollectTrans(entityRecord);
	ai_MeisterTrade(entityRecord, (int) rec1);
}
