/*
 * Re-balances the goods stock of one town building: queries the producers,
 * sells or buys the missing goods through the trade packets and finally
 * reports the request to the server.
 */
#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/DieGildeAddOn/game/object_instance.h"
#include "Develop/DieGildeAddOn/game/object_prototype.h"

#include <stdio.h>
#include <string.h>
extern void* ai_TradeCartList[16];
extern int ai_TradeCartCount;
extern char gm_EntityIdField[];
typedef struct {
	int slot_limit;
	int item_count;
	int capacities[16];
	unsigned short goods_ids[16];
	int quantities[16];
	int total_capacity;
	int total_quantity;
	int total_value;
	char* inventory;
} Stats; /* 0xb8 */

typedef struct {
	int f00;            /* +0x00 */
	unsigned char type; /* +0x04 */
	unsigned char f05;
	unsigned char flag; /* +0x06 */
	unsigned char f07;
	int state; /* +0x08 */
	int f0c;   /* +0x0c */
	int f10;
	int f14;
	int f18;
	char pad1c[0x28 - 0x1c];
	int p28;
	int p2c;
	int p30;
	unsigned short p34;
	unsigned char flag2; /* +0x36 */
	char pad37[0x58 - 0x37];
	int f58;
	int f5c;               /* +0x5c */
	int f60;               /* +0x60 */
	int slots[6];          /* +0x64 */
	unsigned short ids[6]; /* +0x7c */
	int f88[4];            /* +0x88 */
	char pad98[0x9d - 0x98];
	unsigned char skip; /* +0x9d */
	char pad9e[0xf8 - 0x9e];
} Msg; /* 0xf8 */

extern int lpObjektePROT;
extern unsigned char gm_ActiveTownIndex;
extern int gm_GameTime;
extern int gm_GameTimeHour;
extern int gm_GameTimeSliceDword;
extern short gm_GameTimeTailWord;

int gm_CollectBuildingStock(char*, void*, int);
int gm_CalcEntityInventoryStats(char*, Stats*);
OBJECT_INSTANCE* gm_QueryEntities(int, int, int, ...);
int gm_GetStorageSlotCapacity(char*, int);
float gm_GetSeasonPrice(int, unsigned char);
int ai_GetMaxActiveTradeActions(void);
int he_CountActiveTradeActions(void);
int cm_SendCopyEntityData(void*);
int cm_RequestMoveCredits(int, int, char, int);
int cm_SendLogAction(int);
int cm_SendTraceEnd(int);
int cm_SendSellObjekt(int, int, int, int, unsigned char, int);
int gm_AddTime(void*, int, int, int);
int gm_QueryEntitySum(int, int);

extern char ai_ProductionGoodsPlans[];
#define ADDR_100D0F4 ((int) (ai_ProductionGoodsPlans + 0x34))
#define ADDR_100D10C ((int) (ai_ProductionGoodsPlans + 0x4c))
#if defined(REBREW_GOLD)
#define REBALANCE_ADDR(tl, gold, de) (gold)
#elif defined(REBREW_GOLDDETL)
#define REBALANCE_ADDR(tl, gold, de) (de)
#else
#define REBALANCE_ADDR(tl, gold, de) (tl)
#endif
/* ADDRESS: GOLDTL 0x0048cdb0 */
/* ADDRESS: GOLDDETL 0x0047bc80 */
/* ADDRESS: GOLDDE 0x0048d810 */
void ai_RebalanceCityStock(ENTITY_SLOT* o, OBJECT_INSTANCE* req)
{
	Msg m;
	Stats st;
	char name[0xb8];
	char line[0x400];
	int totals[4];
	char* item;
	int i;
	int n;
	int k;
	OBJECT_INSTANCE* q;
	int j;
	char* e;
	char* g;
	int amt;
	int lim;
	int sum;
	int want;
	int idx;
	unsigned short* sp;

	n = 0;
	k = 0;
	if (*(float*) ADDR_100D0F4 <= 0.0f) {
		return;
	}
	if (*(int*) ADDR_100D10C == 0) {
		return;
	}

	gm_CollectBuildingStock(o->home_building.p, name, 0);
	for (i = 0; i < ai_TradeCartCount; i++) {
		item = (char*) ai_TradeCartList[i];
		if (*(unsigned char*) (item + 0x12) < 0x21) {
			memset(&m, 0, 0xf8);
			m.type = 0x10;
			m.state = *(int*) (*(unsigned short*) (o->home_building.s32 + 0x27) * 0x21c + gm_EntityIdField);
			m.f0c = *(int*) (o->home_building.s32 + 1);
			m.p28 = gm_GameTime;
			m.p2c = gm_GameTimeHour;
			m.flag2 = 1;
			m.p30 = gm_GameTimeSliceDword;
			m.p34 = gm_GameTimeTailWord;
			gm_AddTime(&m.p28, 0, 0, 10);
			m.f58 = *(int*) (item + 2);
			m.slots[0] = 5;
			*(int*) &m.ids[4] = 0;

			m.f5c = 100 - (int) *(unsigned char*) (item + 0x12);
			cm_SendCopyEntityData((void*) &m);
		}
		else {
			memset(&m, 0, sizeof(m));
			if (he_CountActiveTradeActions() > ai_GetMaxActiveTradeActions()) {
				m.skip = 1;
			}
			for (j = 0; j < 3; j++) {
				m.ids[j] = 0;
				m.slots[j] = -1;
				m.ids[j + 3] = 0;
				m.slots[j + 3] = -1;
			}
			gm_CalcEntityInventoryStats(item, &st);
			q = gm_QueryEntities(*(int*) (item + 0x14), 1, 0, 0x1dd);
			j = 0;
			if (st.slot_limit > 0) {
				sp = st.goods_ids;
				do {
					if (*sp == 0) {
						goto L_skip_sell;
					}

					sprintf(
						line,
						(char*) REBALANCE_ADDR(0x67e918, 0x5ffcb0, 0x628f68),
						o->home_building.s32 + 5,
						st.quantities[j],
						(char*) &((OBJECT_PROTOTYPE*) lpObjektePROT)[*sp] + 1
					);
					for (e = 0, lim = REBALANCE_ADDR(0x100b0c0, 0xf86a40, 0xfb2c00);
						 e == 0 && lim < REBALANCE_ADDR(0x100d0c0, 0xf88a40, 0xfb4c00);
						 lim += 0x40) {
						if (*(int*) lim == *sp) {
							e = (char*) lim;
						}
					}
					if (st.quantities[j] == 0) {
						goto L_skip_sell;
					}
					sprintf(
						line,
						(char*) REBALANCE_ADDR(0x67e8c0, 0x5ffc58, 0x628f10),
						o->home_building.s32 + 5,
						st.quantities[j],
						(char*) &((OBJECT_PROTOTYPE*) lpObjektePROT)[*sp] + 1
					);
					sprintf(
						line,
						(char*) REBALANCE_ADDR(0x67e358, 0x5ff6f0, 0x6289a8),
						-1,
						q->entity_id.s32,
						(int) *sp,
						st.quantities[j],
						gm_ActiveTownIndex,
						(double) (int) gm_GetSeasonPrice((unsigned short) *sp, gm_ActiveTownIndex)
					);
					((int (*)(int, int, int, int, char, int)) cm_SendSellObjekt)(
						-1,
						q->entity_id.s32,
						(int) *sp,
						st.quantities[j],
						gm_ActiveTownIndex,
						gm_GetSeasonPrice((unsigned short) *sp, gm_ActiveTownIndex)
					);
					o->ai_spending_budget =
						(gm_GetSeasonPrice((unsigned short) *sp, gm_ActiveTownIndex) + o->ai_spending_budget);
					*sp = 0;
					st.quantities[j] = 0;
				L_skip_sell:;
					j++;
					sp++;
				} while (j < st.slot_limit);
			}
			amt = gm_GetStorageSlotCapacity((char*) q, *(int*) REBALANCE_ADDR(0x100d0c0, 0xf88a40, 0xfb4c00));
			lim = *(int*) ADDR_100D10C;
			if (amt < lim) {
				lim = amt;
			}
			sprintf(
				line,
				(char*) REBALANCE_ADDR(0x67e358, 0x5ff6f0, 0x6289a8),
				q->entity_id.s32,
				req->entity_id.s32,
				*(int*) REBALANCE_ADDR(0x100d0c0, 0xf88a40, 0xfb4c00),
				lim,
				gm_ActiveTownIndex,
				0
			);
			if (amt < *(int*) ADDR_100D10C) {
			}
			else {
				amt = *(int*) ADDR_100D10C;
			}
			sum = *(int*) REBALANCE_ADDR(0x100d0c0, 0xf88a40, 0xfb4c00);
			((int (*)(int, int, int, int, char, int))
				 cm_SendSellObjekt)(q->entity_id.s32, req->entity_id.s32, sum, amt, gm_ActiveTownIndex, 0);
			amt = *(int*) REBALANCE_ADDR(0x100d0c0, 0xf88a40, 0xfb4c00);
			m.ids[n] = amt;
			m.slots[n] = *(int*) (*(int*) REBALANCE_ADDR(0x100d0d4, 0xf88a54, 0xfb4c14) + 1);
			st.goods_ids[0] = amt;
			n++;
			for (j = 1; n < 3; j++) {
				if (j >= *(int*) REBALANCE_ADDR(0x100b0ac, 0xf86a2c, 0xfb2bec)) {
					break;
				}
				e = (char*) (REBALANCE_ADDR(0x100d0c0, 0xf88a40, 0xfb4c00) + j * 0x58);
				if (!(*(float*) (e + 0x34) <= 0.0f)) {
					break;
				}
				if (m.slots[3] == *(int*) (*(int*) (e + 0x14) + 1) && *(int*) (e + 0x4c) != 0) {
					lim = gm_GetStorageSlotCapacity((char*) q, *(int*) e);
					for (idx = 0; idx < st.slot_limit; idx++) {
						if (st.goods_ids[idx] != 0) {
							continue;
						}
						want = *(int*) (e + 0x4c);
						if (lim < want) {
							want = lim;
						}
						sprintf(
							line,
							(char*) REBALANCE_ADDR(0x67e358, 0x5ff6f0, 0x6289a8),
							q->entity_id.s32,
							req->entity_id.s32,
							*(int*) e,
							want,
							gm_ActiveTownIndex,
							0
						);
						want = *(int*) (e + 0x4c);
						if (lim < want) {
							want = lim;
						}
						sum = *(int*) e;
						((int (*)(int, int, int, int, char, int))
							 cm_SendSellObjekt)(q->entity_id.s32, req->entity_id.s32, sum, want, gm_ActiveTownIndex, 0);
						st.goods_ids[idx] = *(unsigned short*) e;
						m.ids[n] = *(unsigned short*) e;
						m.slots[n] = *(int*) (*(int*) (e + 0x14) + 1);
						n++;
					}
				}
			}
			memset(totals, 0, sizeof(totals));
			for (j = 0; k < 3; j++) {
				if (j >= *(int*) REBALANCE_ADDR(0x100b0a8, 0xf86a28, 0xfb2be8)) {
					break;
				}
				e = (char*) (REBALANCE_ADDR(0x100b0c0, 0xf86a40, 0xfb2c00) + j * 0x40);
				if (!(*(float*) (e + 0x20) <= 0.0f)) {
					break;
				}
				g = (char*) *(int*) (e + 8);
				if (m.slots[0] != *(int*) (g + 1)) {
					continue;
				}
				if (*(int*) (e + 0x34) == 0) {
					continue;
				}
				amt = gm_GetStorageSlotCapacity((char*) q, *(int*) e);
				g = (char*) *(volatile int*) (e + 8);
				if (g == 0) {
					continue;
				}
				m.ids[k + 3] = *(unsigned short*) e;
				m.slots[k + 3] = *(int*) (g + 1);
				if (amt >= *(int*) (e + 0x34)) {
					amt = *(int*) (e + 0x34);
				}
				m.f88[k] = amt;
				if (*g == 'G') {
					totals[*(int*) (g + 0x65)] += amt * *(float*) (e + 0x1c);
				}
				k++;
			}
			for (j = 1; j < 4; j++) {
				sum = gm_QueryEntitySum(
					*(int*) (REBALANCE_ADDR(0x7f4e18, 0x770cf8, 0x79ceb8) +
							 *(unsigned short*) (o->home_building.s32 + 0x27) * 0x21c),
					j
				);
				want = totals[j];
				if (sum < want) {
					want = (want * 9) / 8;
					cm_SendLogAction((int) (char*) REBALANCE_ADDR(0x67e8b0, 0x5ffc48, 0x628f00));
					cm_RequestMoveCredits(
						*(int*) (gm_EntityIdField + *(unsigned short*) (o->home_building.s32 + 0x27) * 0x21c),
						-1,
						j,
						want
					);
					cm_RequestMoveCredits(
						-1,
						*(int*) (gm_EntityIdField + *(unsigned short*) (o->home_building.s32 + 0x27) * 0x21c),
						gm_ActiveTownIndex,
						((double) want * 1.03)
					);
					cm_SendTraceEnd((int) (char*) REBALANCE_ADDR(0x67e8b0, 0x5ffc48, 0x628f00));
				}
				else if (sum > want * 2) {
					want = sum - (want * 9) / 8;
					cm_SendLogAction((int) (char*) REBALANCE_ADDR(0x67e8b0, 0x5ffc48, 0x628f00));
					cm_RequestMoveCredits(
						*(int*) (gm_EntityIdField + *(unsigned short*) (o->home_building.s32 + 0x27) * 0x21c),
						-1,
						gm_ActiveTownIndex,
						want
					);
					cm_RequestMoveCredits(
						-1,
						*(int*) (gm_EntityIdField + *(unsigned short*) (o->home_building.s32 + 0x27) * 0x21c),
						j,
						((double) want * 1.03)
					);
					cm_SendTraceEnd((int) (char*) REBALANCE_ADDR(0x67e8b0, 0x5ffc48, 0x628f00));
				}
			}
			lim = m.slots[0];
			if (lim == -1) {
				lim = m.slots[3];
			}
			m.type = 0x0b;
			m.state = *(int*) (*(unsigned short*) (o->home_building.s32 + 0x27) * 0x21c + gm_EntityIdField);
			m.f0c = *(int*) (o->home_building.s32 + 1);
			m.p28 = gm_GameTime;
			m.p2c = gm_GameTimeHour;
			m.p30 = gm_GameTimeSliceDword;
			m.p34 = gm_GameTimeTailWord;
			m.flag2 = 1;
			m.f58 = *(int*) (item + 2);
			m.f5c = lim;
			m.f60 = o->entity_id.s32;
			if (*(int*) REBALANCE_ADDR(0x100b0a4, 0xf86a24, 0xfb2be4) == 0) {
				cm_SendCopyEntityData((void*) &m);
				(*(int*) REBALANCE_ADDR(0x772620, 0x6f046c, 0x71b940))++;
			}
		}
	}
	return;
}
