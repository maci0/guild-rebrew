#include "Develop/DieGildeAddOn/game/building_record.h"
#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/DieGildeAddOn/game/he_action_record.h"
#include "Develop/DieGildeAddOn/game/object_instance.h"
#if defined(REBREW_GOLDDETL)
#define MEISTER_TRADE_ADDR_7F4CA2 0x79cd42
#define MEISTER_TRADE_ADDR_7F4CA0 0x79cd40
#define MEISTER_TRADE_ADDR_7F4CA4 0x79cd44
#define MEISTER_TRADE_ADDR_AED32C 0xa94eec
#define MEISTER_TRADE_ADDR_100B0A4 0xfb2be4
#define MEISTER_TRADE_ADDR_67E708 0x628d58
#define MEISTER_TRADE_ADDR_67E6CC 0x628d1c
#define MEISTER_TRADE_ADDR_67E6AC 0x628cfc
#define MEISTER_TRADE_ADDR_67E674 0x628cc4
#define MEISTER_TRADE_ADDR_67E634 0x628c84
#define MEISTER_TRADE_ADDR_67E600 0x628c50
#define MEISTER_TRADE_ADDR_67E358 0x6289a8
#define MEISTER_TRADE_ADDR_67E5D0 0x628c20
#define MEISTER_TRADE_ADDR_67E588 0x628bd8
#define MEISTER_TRADE_ADDR_67E540 0x628b90
#define MEISTER_TRADE_ADDR_67E4E8 0x628b38
#define MEISTER_TRADE_ADDR_67E4B8 0x628b08
#elif defined(REBREW_GOLD)
#define MEISTER_TRADE_ADDR_7F4CA2 0x770b82
#define MEISTER_TRADE_ADDR_7F4CA0 0x770b80
#define MEISTER_TRADE_ADDR_7F4CA4 0x770b84
#define MEISTER_TRADE_ADDR_AED32C 0xa68d2c
#define MEISTER_TRADE_ADDR_100B0A4 0xf86a24
#define MEISTER_TRADE_ADDR_67E708 0x5ffaa0
#define MEISTER_TRADE_ADDR_67E6CC 0x5ffa64
#define MEISTER_TRADE_ADDR_67E6AC 0x5ffa44
#define MEISTER_TRADE_ADDR_67E674 0x5ffa0c
#define MEISTER_TRADE_ADDR_67E634 0x5ff9cc
#define MEISTER_TRADE_ADDR_67E600 0x5ff998
#define MEISTER_TRADE_ADDR_67E358 0x5ff6f0
#define MEISTER_TRADE_ADDR_67E5D0 0x5ff968
#define MEISTER_TRADE_ADDR_67E588 0x5ff920
#define MEISTER_TRADE_ADDR_67E540 0x5ff8d8
#define MEISTER_TRADE_ADDR_67E4E8 0x5ff880
#define MEISTER_TRADE_ADDR_67E4B8 0x5ff850
#else
#define MEISTER_TRADE_ADDR_7F4CA2 0x7f4ca2
#define MEISTER_TRADE_ADDR_7F4CA0 0x7f4ca0
#define MEISTER_TRADE_ADDR_7F4CA4 0x7f4ca4
#define MEISTER_TRADE_ADDR_AED32C 0xaed32c
#define MEISTER_TRADE_ADDR_100B0A4 0x100b0a4
#define MEISTER_TRADE_ADDR_67E708 0x67e708
#define MEISTER_TRADE_ADDR_67E6CC 0x67e6cc
#define MEISTER_TRADE_ADDR_67E6AC 0x67e6ac
#define MEISTER_TRADE_ADDR_67E674 0x67e674
#define MEISTER_TRADE_ADDR_67E634 0x67e634
#define MEISTER_TRADE_ADDR_67E600 0x67e600
#define MEISTER_TRADE_ADDR_67E358 0x67e358
#define MEISTER_TRADE_ADDR_67E5D0 0x67e5d0
#define MEISTER_TRADE_ADDR_67E588 0x67e588
#define MEISTER_TRADE_ADDR_67E540 0x67e540
#define MEISTER_TRADE_ADDR_67E4E8 0x67e4e8
#define MEISTER_TRADE_ADDR_67E4B8 0x67e4b8
#endif

/*
 * ai_MeisterTrade - master trade decisions for one building: prices and sells
 * town stock, fills the cart requests, unloads carts, routes stock into the
 * request message and sells leftovers.
 *
 * Native body 0x489a70-0x48b1f4 (1785 instructions, frame 0x74c, kept EBP
 * frame with 8-byte stack alignment). Block comments use native offsets.
 * Special request type 0x116 delegates to ai_MeisterTradeAllgemein.
 */
#include "Develop/DieGildeAddOn/command/command.h"
#include "Develop/DieGildeAddOn/game/building_prototype.h"
#include "Develop/DieGildeAddOn/game/object_prototype.h"

#include <stdio.h>
#include <string.h>
extern int gm_GameTime, gm_GameTimeHour, gm_GameTimeSliceDword, ai_DispatchedTradeCount;
extern short gm_GameTimeTailWord;
/* Request message, 0xf8 bytes. */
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
	int p28; /* +0x28 */
	int p2c;
	int p30;
	unsigned short p34;  /* +0x34 */
	unsigned char flag2; /* +0x36 */
	char pad37[0x58 - 0x37];
	int f58;               /* +0x58 */
	int f5c;               /* +0x5c */
	int f60;               /* +0x60 */
	int slots[6];          /* +0x64 */
	unsigned short ids[6]; /* +0x7c */
	int f88[4];            /* +0x88 */
	char pad98[0xf8 - 0x98];
} Msg;
/* Producer record, 0x40 bytes. */
typedef struct {
	int object_id; /* +0x00 */
	int f04;
	int f08;
	int f0c;
	int f10;
	int f14;
	int sell_quantity; /* +0x18 */
	int f1c;
	int f20;
	int f24;
	int qty28; /* +0x28 */
	int f2c;
	int f30;
	int f34;
	int f38;
	int flags; /* +0x3c */
} Prod;

/* Town stock record, 0x58 bytes. */
typedef struct {
	int object_id; /* +0x00 */
	int f04;
	int f08;
	int f0c;
	int f10;
	int f14;
	int f18;
	int f1c;
	int f20;
	int f24;
	int f28;
	int f2c;
	int f30;
	int f34;
	int f38;
	int available_quantity; /* +0x3c */
	int f40;
	int sell_quantity; /* +0x44 */
	int f48;
	int f4c;
	int f50;
	int flags54; /* +0x54 */
} Town;

/* Stock/Stats record filled by gm_CollectBuildingStock and gm_CalcEntityInventoryStats, 0xb8 bytes. */
typedef struct {
	int cap;                /* +0x00 */
	int n;                  /* +0x04 */
	int caps[16];           /* +0x08 */
	unsigned short ids[16]; /* +0x48 */
	int vals[16];           /* +0x68 */
	int xa8;
	int xac;
	int xb0;
	char* xb4;
} Stock;

extern unsigned char gm_ActiveTownIndex;
extern int ai_ResourceCount, ai_ProductionGoodsCount;
extern unsigned char* lpGebaeudePROT;
typedef struct BuildingRow489a70 {
	unsigned char kind;
	char fields[0x24c];
} BuildingRow489a70;
extern char* gm_MarketEntity;
extern float flt_1_0;
extern float flt_1_25;
extern char* ai_CurrentMeisterBuilding;
extern char* lpObjektePROT;

int ai_MeisterTradeAllgemein(char* o, char* bld);
int gm_GetStorageSlotCapacity(char* pkt, int item_id);
float eval_ObjektPreis2Credits(int id, int n);
float gm_GetSeasonPrice(int id, unsigned char a);
float hp_GetProdSellPriceFactor(char* a);
int gm_AccumulateTyped2(void* m);
OBJECT_INSTANCE* gm_QueryEntities(int list, int mode, ...);
char* gm_NextEntityQueryMatch(void);
int gm_CollectBuildingStock(char* o, Stock* out, int producers);
int gm_CalcEntityInventoryStats(char* e, Stock* s);
HE_ACTION_RECORD* he_StartHandlungSearch(int, int, int, int, int);
HE_ACTION_RECORD* he_fn_Handlung(void);
int ai_GetMaxActiveTradeActions(void);
int he_CountActiveTradeActions(void);
void gm_AddTime(void*, int, int, int);
void cm_BeginPacketFieldDelta(char* a, int b);
int cm_AppendPacketFieldDelta(unsigned char size, unsigned char count, unsigned short off, char* src);
void cm_RequestChangeAttribute(void);
int cm_SendSellObjekt(int targetId, int buildingId, short itemId, int amount, char marketId, int flags);
void cm_SendCopyEntityData(int a1);
char* gm_FindCityItemHolder(int who);
double gm_RandomFloat01(void);

#if defined(REBREW_GOLDDETL)
#define PRODUCER_TABLE_BASE 0x00fb2c00
#define TOWN_STOCK_TABLE_BASE 0x00fb4c00
#elif defined(REBREW_GOLD)
#define PRODUCER_TABLE_BASE 0x00f86a40
#define TOWN_STOCK_TABLE_BASE 0x00f88a40
#else
#define PRODUCER_TABLE_BASE 0x0100b0c0
#define TOWN_STOCK_TABLE_BASE 0x0100d0c0
#endif

#if defined(REBREW_GOLDDETL) /* German twin GOLDDETL 0x478940: addresses read from its body (D18) */
#define ADDR_67E4D8 0x628b28
#elif defined(REBREW_GOLD)
#define ADDR_67E4D8 0x5ff870
#else
#define ADDR_67E4D8 0x67e4d8
#endif
/* ADDRESS: GOLDTL 0x00489a70 */
/* ADDRESS: GOLDDETL 0x00478940 */
int ai_MeisterTrade(char* o, char* bld)
{
	OBJECT_INSTANCE* q;
	OBJECT_INSTANCE* r;
	HE_ACTION_RECORD* x;
	ENTITY_SLOT* oc;
	BUILDING_RECORD* tp;
	Prod* pr;
	Prod* pp;
	Town* t;
	unsigned short id;
	int i;
	int j;
	int n;
	int cnt;
	int sent;
	int found;
	int tmp;
	int price;
	char type;
	int slot;
	int off;
	float fr;
	struct {
		Msg m;
		Stock s1;
		Stock s2;
		Stock s3;
		char line[0x400];
	} v;

	/* 0x0000: general trade for special request type 0x116 */
	if (*(unsigned short*) bld == 0x116) {
		return ai_MeisterTradeAllgemein(o, bld);
	}

	/* 0x002d-0x00b0: producer records holding more than a third of demand */
	for (i = 0; i < ai_ResourceCount; i++) {
		int qty;
		pr = (Prod*) PRODUCER_TABLE_BASE + i;
		if ((pr->flags & 6) != 0) {
			continue;
		}
		if ((pr->flags & 8) == 0) {
			continue;
		}
		qty = pr->object_id;
		if (pr->qty28 <= gm_GetStorageSlotCapacity(bld, qty) / 3) {
			continue;
		}
		if (((BUILDING_PROTOTYPE*) lpGebaeudePROT)[(unsigned char) *(((ENTITY_SLOT*) o)->home_building.p)].category ==
			0x16) {
			pr->sell_quantity = pr->qty28 / 2;
		}
		else {
			pr->sell_quantity = pr->qty28;
		}
	}

	/* 0x00b0-0x00c0: building busy flag; the pricing pass runs once */
	oc = (ENTITY_SLOT*) o;
	if ((gm_GameTimeHour & 0xffff) % 2) {
		if ((oc->f_1b4.s32 & 0x200) == 0) {
			/* 0x00c0-0x0198: sell town stock on a good price */
			for (i = 0; i < ai_ProductionGoodsCount; i++) {
				t = (Town*) TOWN_STOCK_TABLE_BASE + i;
				if ((t->flags54 & 6) != 0) {
					continue;
				}
				if ((t->flags54 & 8) != 0 && t->available_quantity <= 3) {
					continue;
				}
				if (*(unsigned char*) (MEISTER_TRADE_ADDR_7F4CA2 +
									   ((BUILDING_RECORD*) oc->home_building.p)->slot_index.u16 * 0x21c) == 6) {
					fr = hp_GetProdSellPriceFactor((char*) oc->home_building.p);
					if (fr <= gm_GetSeasonPrice(t->object_id, gm_ActiveTownIndex) /
								  eval_ObjektPreis2Credits(t->object_id, 100)) {
						t->sell_quantity = t->available_quantity;
						if ((char*) oc == ai_CurrentMeisterBuilding) {
							sprintf(
								v.line,
								(char*) MEISTER_TRADE_ADDR_67E708,
								t->sell_quantity,
								(char*) &((OBJECT_PROTOTYPE*) lpObjektePROT)[t->object_id] + 1
							);
						}
					}
				}
				else {
					fr = eval_ObjektPreis2Credits(t->object_id, 100) /
						 gm_GetSeasonPrice(t->object_id, gm_ActiveTownIndex);
					if (fr < flt_1_0 && gm_RandomFloat01() * flt_1_25 + 0.25 >= fr) {
						t->sell_quantity = t->available_quantity;
						if ((char*) oc == ai_CurrentMeisterBuilding) {
							sprintf(
								v.line,
								(char*) MEISTER_TRADE_ADDR_67E6CC,
								t->sell_quantity,
								(char*) &((OBJECT_PROTOTYPE*) lpObjektePROT)[t->object_id] + 1
							);
						}
					}
				}
			}

			{
				/* 0x0198-0x02a5: fill the own market stall to 32000 */
				if (oc->ai_spending_budget >= 0xc80) {
					if (gm_AccumulateTyped2((void*) (MEISTER_TRADE_ADDR_7F4CA0 +
													 *(unsigned short*) (oc->home_building.p + 0x27) * 0x21c)) >=
						0x1f40) {
						goto dump_stock;
					}
				}
				tmp = oc->ai_spending_budget;
				if (tmp >= gm_AccumulateTyped2((void*) (MEISTER_TRADE_ADDR_7F4CA0 +
														*(unsigned short*) (oc->home_building.p + 0x27) * 0x21c))) {
					tmp = gm_AccumulateTyped2((void*) (MEISTER_TRADE_ADDR_7F4CA0 +
													   *(unsigned short*) (oc->home_building.p + 0x27) * 0x21c));
				}
			}
			if (tmp >= 0x7d00) {
				goto dump_stock;
			}
			i = 0;
			for (; tmp < 0x7d00; i++) {
				if (i >= ai_ProductionGoodsCount) {
					break;
				}
				t = (Town*) TOWN_STOCK_TABLE_BASE + i;
				if ((t->flags54 & 6) != 0) {
					continue;
				}
				price = (int) gm_GetSeasonPrice(t->object_id, gm_ActiveTownIndex);
				j = 0x7d00 / price;
				if (j < 1) {
					j = 1;
				}
				t->sell_quantity = j < t->available_quantity ? j : t->available_quantity;
				tmp += price * j;
				if (o == ai_CurrentMeisterBuilding) {
					sprintf(
						v.line,
						(char*) MEISTER_TRADE_ADDR_67E6AC,
						t->sell_quantity,
						(char*) &((OBJECT_PROTOTYPE*) lpObjektePROT)[t->object_id] + 1
					);
				}
			}

		dump_stock:
			/* 0x02a5-0x0334: dump full town stock */
			for (i = 0; i < ai_ProductionGoodsCount; i++) {
				t = (Town*) TOWN_STOCK_TABLE_BASE + i;
				if ((t->flags54 & 6) != 0) {
					continue;
				}
				if (t->available_quantity <= gm_GetStorageSlotCapacity(bld, t->object_id) * 3 / 4) {
					continue;
				}
				tmp = t->available_quantity / 4;
				if (tmp < 5) {
					tmp = 5;
				}
				t->sell_quantity = tmp;
				if (tmp > t->available_quantity) {
					t->sell_quantity = t->available_quantity;
					tmp = t->available_quantity;
				}
				if (o == ai_CurrentMeisterBuilding) {
					sprintf(
						v.line,
						(char*) MEISTER_TRADE_ADDR_67E674,
						tmp,
						(char*) &((OBJECT_PROTOTYPE*) lpObjektePROT)[t->object_id] + 1
					);
				}
			}
		}
		oc->f_1b4.s32 |= 0x200;
	}
	else {
		oc->f_1b4.s32 &= ~0x200;
	}

	/* 0x0334-0x03a7: collect the own stock lanes */
	gm_CollectBuildingStock(((ENTITY_SLOT*) o)->home_building.p, &v.s1, 1);
	gm_CollectBuildingStock(((ENTITY_SLOT*) o)->home_building.p, &v.s3, 0);

	/* 0x03a7-0x0420: drop producer requests already being handled */
	for (i = 0; i < ai_ResourceCount; i++) {
		pr = (Prod*) PRODUCER_TABLE_BASE + i;
		if ((pr->flags & 6) == 0) {
			continue;
		}
		r = gm_QueryEntities(*(int*) (bld + 0x14), 1, 0, pr->object_id);
		if (r == 0) {
			continue;
		}
		tmp = 4;
		if (r->f_1c.s32 == 4) {
			continue;
		}
		cm_BeginPacketFieldDelta((char*) r, r->entity_id.s32);
		cm_AppendPacketFieldDelta(4, 1, (int) (char*) r - *(int*) MEISTER_TRADE_ADDR_AED32C + 0x1c, (char*) &tmp);
		cm_RequestChangeAttribute();
	}

	tp = (BUILDING_RECORD*) ((ENTITY_SLOT*) o)->home_building.p;
	type = ((BUILDING_PROTOTYPE*) lpGebaeudePROT)[(unsigned char) tp->type.c].category;
	if (type == 0xd || type == 0xb || type == 0xc) {
		/* 0x0420-0x04b7: drop town requests already being handled */
		for (i = 0; i < ai_ProductionGoodsCount; i++) {
			t = (Town*) TOWN_STOCK_TABLE_BASE + i;
			if ((t->flags54 & 6) != 0) {
				continue;
			}
			r = gm_QueryEntities(*(int*) (bld + 0x14), 1, 0, t->object_id);
			if (r == 0) {
				continue;
			}
			if (r->f_1c.s32 == 0) {
				continue;
			}
			tmp = 0;
			cm_BeginPacketFieldDelta((char*) r, r->entity_id.s32);
			cm_AppendPacketFieldDelta(4, 1, (int) (char*) r - *(int*) MEISTER_TRADE_ADDR_AED32C + 0x1c, (char*) &tmp);
			cm_RequestChangeAttribute();
		}
	}

	/* 0x04b7: request loop head */
	tp = (BUILDING_RECORD*) ((ENTITY_SLOT*) o)->home_building.p;
	r = gm_QueryEntities(tp->object_list_head.s32, 3, 6, 4, 0x1d, 3, tp->slot_index.u16);
next_request:
	if (r == 0) {
		return 1;
	}
	tp = (BUILDING_RECORD*) ((ENTITY_SLOT*) o)->home_building.p;
	if (r->f_1c.s32 != tp->entity_id.s32) {
		goto tail;
	}
	if (r->f_12.u8 < 0x21) {
		/* 0x0520-0x0572: unload the cart into the store */
		slot = tp->slot_index.u16;
		memset(&v.m, 0, sizeof(v.m));
		v.m.type = 0x10;
		v.m.state = *(int*) (MEISTER_TRADE_ADDR_7F4CA4 + slot * 0x21c);
		v.m.p2c = gm_GameTimeHour;
		v.m.f0c = tp->entity_id.s32;
		v.m.p28 = gm_GameTime;
		v.m.flag2 = 1;
		v.m.p30 = gm_GameTimeSliceDword;
		v.m.p34 = gm_GameTimeTailWord;
		gm_AddTime(&v.m.p28, 0, 0, 0xa);
		v.m.f58 = r->entity_id.s32;
		v.m.slots[0] = 5;
		*(int*) ((char*) &v.m + 0x84) = 0;
		v.m.f5c = 0x64 - r->f_12.u8;
		cm_SendCopyEntityData((int) &v.m);
		goto tail;
	}

	/* 0x0572-0x05f0: is the cart already unloaded? */
	x = he_StartHandlungSearch(2, 0, 0xb, 3, *(int*) (((ENTITY_SLOT*) o)->home_building.p + 1));
	while (x != 0) {
		if (x->f_ac.s32 == r->entity_id.s32) {
			goto tail;
		}
		x = he_fn_Handlung();
	}

	/* 0x05f0-0x0630: prepare the cart stock and message */
	memset(&v.m, 0, sizeof(v.m));
	cnt = 0;
	sent = 0;
	n = 0;
	if (he_CountActiveTradeActions() > ai_GetMaxActiveTradeActions()) {
		*(unsigned char*) ((char*) &v.m + 0x9d) = 1;
	}
	for (i = 0; i < 3; i++) {
		v.m.ids[i] = 0;
		v.m.slots[i] = -1;
		v.m.ids[3 + i] = 0;
		v.m.slots[3 + i] = -1;
	}
	gm_CalcEntityInventoryStats((char*) r, &v.s2);
	q = gm_QueryEntities(r->children, 1, 0, 0x1dd);
	if (q == 0) {
		q = gm_QueryEntities(r->children, 1, 0, 0x1dd);
	}

	/* 0x0630-0x0970: unload every cart position */
	i = 0;
	for (; i < v.s2.cap; i++) {
		if (v.s2.ids[i] == 0) {
			continue;
		}
		id = v.s2.ids[i];
		sprintf(
			v.line,
			(char*) MEISTER_TRADE_ADDR_67E634,
			((ENTITY_SLOT*) o)->home_building.p + 5,
			v.s2.vals[i],
			((char*) &((OBJECT_PROTOTYPE*) lpObjektePROT)[id]) + 1
		);
		pr = 0;
		for (pp = (Prod*) PRODUCER_TABLE_BASE; pp < (Prod*) TOWN_STOCK_TABLE_BASE && pr == 0; pp++) {
			if (pp->object_id == id) {
				pr = pp;
			}
		}
		if (pr == 0) {
			goto no_market;
		}
		if ((pr->flags & 2) == 0) {
			goto no_market;
		}
		found = 0;
		for (j = 0; j < v.s1.cap && found == 0; j++) {
			if (v.s1.ids[j] != id) {
				continue;
			}
			sprintf(
				v.line,
				(char*) MEISTER_TRADE_ADDR_67E600,
				((ENTITY_SLOT*) o)->home_building.p + 5,
				((char*) &((OBJECT_PROTOTYPE*) lpObjektePROT)[id]) + 1
			);
			tmp = v.s1.caps[j] - v.s1.vals[j];
			if (v.s2.vals[i] < tmp) {
				tmp = v.s2.vals[i];
			}
			if (tmp != 0) {
				sprintf(
					v.line,
					(char*) MEISTER_TRADE_ADDR_67E358,
					*(int*) (bld + 2),
					q->entity_id.s32,
					id,
					tmp,
					gm_ActiveTownIndex,
					0
				);
				cm_SendSellObjekt(*(int*) (bld + 2), q->entity_id.s32, id, tmp, gm_ActiveTownIndex, 0);
			}
			v.s2.vals[i] -= tmp;
			if (v.s2.vals[i] == 0) {
				v.s2.ids[i] = 0;
			}
			v.s1.vals[j] += tmp;
			found = 1;
		}
		for (j = 0; found == 0 && j < v.s1.cap; j++) {
			if (v.s1.ids[j] != 0) {
				continue;
			}
			sprintf(
				v.line,
				(char*) MEISTER_TRADE_ADDR_67E5D0,
				((ENTITY_SLOT*) o)->home_building.p + 5,
				((char*) &((OBJECT_PROTOTYPE*) lpObjektePROT)[id]) + 1
			);
			tmp = gm_GetStorageSlotCapacity(bld, id);
			if (v.s2.vals[i] < tmp) {
				tmp = v.s2.vals[i];
			}
			sprintf(
				v.line,
				(char*) MEISTER_TRADE_ADDR_67E358,
				*(int*) (bld + 2),
				q->entity_id.s32,
				id,
				tmp,
				gm_ActiveTownIndex,
				0
			);
			cm_SendSellObjekt(*(int*) (bld + 2), q->entity_id.s32, id, tmp, gm_ActiveTownIndex, 0);
			v.s2.vals[i] -= tmp;
			if (v.s2.vals[i] == 0) {
				v.s2.ids[i] = 0;
			}
			v.s1.ids[j] = v.s2.ids[i];
			v.s1.vals[j] += tmp;
			found = 1;
		}
		/* 0x08b0-0x0970: fake sale out of the store */
		for (j = 0; found == 0 && j < v.s1.cap; j++) {
			for (pp = (Prod*) PRODUCER_TABLE_BASE; pp < (Prod*) TOWN_STOCK_TABLE_BASE && found == 0; pp++) {
				if (pp->object_id != v.s1.ids[j]) {
					continue;
				}
				if ((pp->flags & 2) != 0 && pp->f30 <= pr->f30) {
					continue;
				}
				sprintf(
					v.line,
					(char*) MEISTER_TRADE_ADDR_67E588,
					((ENTITY_SLOT*) o)->home_building.p + 5,
					v.s1.vals[j],
					((char*) &((OBJECT_PROTOTYPE*) lpObjektePROT)[v.s1.ids[j]]) + 1
				);
				price = gm_GetSeasonPrice(v.s1.ids[j], gm_ActiveTownIndex);
				sprintf(
					v.line,
					(char*) MEISTER_TRADE_ADDR_67E358,
					-1,
					*(int*) (bld + 2),
					v.s1.ids[j],
					v.s1.vals[j],
					gm_ActiveTownIndex,
					(double) price
				);
				tmp = gm_GetSeasonPrice(v.s1.ids[j], gm_ActiveTownIndex);
				cm_SendSellObjekt(-1, *(int*) (bld + 2), v.s1.ids[j], v.s1.vals[j], gm_ActiveTownIndex, tmp);
				price = (int) gm_GetSeasonPrice(v.s1.ids[j], gm_ActiveTownIndex) + ((ENTITY_SLOT*) o)->ai_spending_budget;
				((ENTITY_SLOT*) o)->ai_spending_budget = price;
				v.s1.ids[j] = 0;
				v.s1.vals[j] = 0;
				tmp = gm_GetStorageSlotCapacity(bld, id);
				if (v.s2.vals[i] < tmp) {
					tmp = v.s2.vals[i];
				}
				sprintf(
					v.line,
					(char*) MEISTER_TRADE_ADDR_67E358,
					*(int*) (bld + 2),
					q->entity_id.s32,
					id,
					tmp,
					gm_ActiveTownIndex,
					0
				);
				cm_SendSellObjekt(*(int*) (bld + 2), q->entity_id.s32, id, tmp, gm_ActiveTownIndex, 0);
				v.s2.vals[i] -= tmp;
				if (v.s2.vals[i] == 0) {
					v.s2.ids[i] = 0;
				}
				v.s1.ids[j] = v.s2.ids[i];
				v.s1.vals[j] += tmp;
				found = 1;
			}
		}
	no_market:
		/* 0x0970-0x0aa0: cart item without a market place */
		if (v.s2.vals[i] != 0) {
			sprintf(
				v.line,
				(char*) MEISTER_TRADE_ADDR_67E540,
				((ENTITY_SLOT*) o)->home_building.p + 5,
				v.s2.vals[i],
				((char*) &((OBJECT_PROTOTYPE*) lpObjektePROT)[id]) + 1
			);
			price = gm_GetSeasonPrice(id, gm_ActiveTownIndex);
			sprintf(
				v.line,
				(char*) MEISTER_TRADE_ADDR_67E358,
				-1,
				*(int*) (bld + 2),
				id,
				v.s2.vals[i],
				gm_ActiveTownIndex,
				(double) price
			);
			tmp = gm_GetSeasonPrice(id, gm_ActiveTownIndex);
			cm_SendSellObjekt(-1, *(int*) (bld + 2), id, v.s2.vals[i], gm_ActiveTownIndex, tmp);
			price = (int) gm_GetSeasonPrice(id, gm_ActiveTownIndex) + ((ENTITY_SLOT*) o)->ai_spending_budget;
			((ENTITY_SLOT*) o)->ai_spending_budget = price;
			v.s2.ids[i] = 0;
			v.s2.vals[i] = 0;
		}
	}

	/* 0x0aa0-0x0bf0: route the own stock into the request */
	for (i = 0; i < v.s1.cap && cnt < 3; i++) {
		id = v.s1.ids[i];
		if (id == 0) {
			continue;
		}
		found = 0;
		t = (Town*) TOWN_STOCK_TABLE_BASE;
		for (j = 0; j < ai_ProductionGoodsCount && found == 0; j++, t++) {
			if (t->object_id == id) {
				found = 1;
			}
		}
		if (found) {
			continue;
		}
		found = 0;
		pr = (Prod*) PRODUCER_TABLE_BASE;
		for (j = 0; j < ai_ResourceCount && found == 0; j++, pr++) {
			if (pr->object_id == id) {
				found = 1;
			}
		}
		if (found) {
			continue;
		}
		tmp = gm_GetStorageSlotCapacity((char*) q, id);
		for (j = 0; j < v.s2.cap; j++) {
			if (v.s2.ids[j] != 0 && v.s2.ids[j] != id) {
				continue;
			}
			tmp = v.s1.vals[i] < tmp ? v.s1.vals[i] : tmp;
			if (tmp == 0) {
				break;
			}
			sprintf(
				v.line,
				(char*) MEISTER_TRADE_ADDR_67E358,
				*(int*) (bld + 2),
				q->entity_id.s32,
				id,
				tmp,
				gm_ActiveTownIndex,
				0
			);
			cm_SendSellObjekt(*(int*) (bld + 2), q->entity_id.s32, id, tmp, gm_ActiveTownIndex, 0);
			v.m.ids[cnt] = id;
			v.m.slots[cnt] = *(int*) (gm_MarketEntity + 1);
			cnt++;
			sent = 1;
			v.s1.vals[i] -= tmp;
			v.s2.ids[j] = id;
			if (v.s1.vals[i] == 0) {
				break;
			}
		}
		if (v.s1.vals[i] != 0) {
			continue;
		}
		cm_RequestClearLagerslot(*(int*) (bld + 2), id);
		v.s1.ids[i] = 0;
	}

	/* 0x0bf0-0x0d30: route the cart ids reserved for the request */
	if (cnt < 3) {
		for (i = 0; cnt < 3 && i < v.s3.cap; i++) {
			id = v.s3.ids[i];
			if (id == 0) {
				continue;
			}
			found = 0;
			t = (Town*) TOWN_STOCK_TABLE_BASE;
			for (j = 0; j < ai_ProductionGoodsCount && found == 0; j++, t++) {
				if (t->object_id == id) {
					found = 1;
				}
			}
			if (found) {
				continue;
			}
			found = 0;
			pr = (Prod*) PRODUCER_TABLE_BASE;
			for (j = 0; j < ai_ResourceCount && found == 0; j++, pr++) {
				if (pr->object_id == id) {
					found = 1;
				}
			}
			if (found) {
				continue;
			}
			tmp = gm_GetStorageSlotCapacity((char*) q, id);
			if (v.s3.vals[i] == 0) {
				continue;
			}
			for (j = 0; j < v.s2.cap; j++) {
				if (v.s2.ids[j] != 0 && v.s2.ids[j] != id) {
					continue;
				}
				tmp = v.s3.vals[i] < tmp ? v.s3.vals[i] : tmp;
				if (tmp == 0) {
					break;
				}
				sprintf(
					v.line,
					(char*) MEISTER_TRADE_ADDR_67E358,
					*(int*) (bld + 2),
					q->entity_id.s32,
					id,
					tmp,
					gm_ActiveTownIndex,
					0
				);
				cm_SendSellObjekt(*(int*) (bld + 2), q->entity_id.s32, id, tmp, gm_ActiveTownIndex, 0);
				v.m.ids[cnt] = id;
				v.m.slots[cnt] = *(int*) (gm_MarketEntity + 1);
				cnt++;
				sent = 1;
				v.s3.vals[i] -= tmp;
				v.s2.ids[j] = id;
				if (v.s3.vals[i] == 0) {
					break;
				}
			}
			if (v.s3.vals[i] != 0) {
				continue;
			}
			cm_RequestClearLagerslot(*(int*) (bld + 2), id);
			v.s3.ids[i] = 0;
		}
	}

	/* 0x0d30-0x0f60: sell collected stock, town first */
	if (cnt < 3) {
		for (i = 0; cnt < 3; i++) {
			if (i >= ai_ProductionGoodsCount) {
				break;
			}
			t = (Town*) TOWN_STOCK_TABLE_BASE + i;
			if (t->sell_quantity == 0) {
				continue;
			}
			tmp = gm_GetStorageSlotCapacity((char*) q, t->object_id);
			if (t->sell_quantity == 0) {
				continue;
			}
			for (j = 0; j < v.s2.cap; j++) {
				if (v.s2.ids[j] != 0 && v.s2.ids[j] != t->object_id) {
					continue;
				}
				tmp = t->sell_quantity < tmp ? t->sell_quantity : tmp;
				if (tmp == 0) {
					break;
				}
				sprintf(
					v.line,
					(char*) MEISTER_TRADE_ADDR_67E358,
					*(int*) (bld + 2),
					q->entity_id.s32,
					t->object_id,
					tmp,
					gm_ActiveTownIndex,
					0
				);
				cm_SendSellObjekt(*(int*) (bld + 2), q->entity_id.s32, t->object_id, tmp, gm_ActiveTownIndex, 0);
				v.m.ids[cnt] = t->object_id;
				v.m.slots[cnt] = *(int*) (gm_MarketEntity + 1);
				cnt++;
				sent = 1;
				t->sell_quantity -= tmp;
				v.s2.ids[j] = t->object_id;
				if (t->sell_quantity == 0) {
					break;
				}
			}
		}
	}
	if (cnt < 3) {
		for (i = 0; cnt < 3; i++) {
			if (i >= ai_ResourceCount) {
				break;
			}
			pr = (Prod*) PRODUCER_TABLE_BASE + i;
			if (pr->sell_quantity == 0) {
				continue;
			}
			if (!gm_FindCityItemHolder(pr->object_id)) {
				sprintf(
					v.line,
					(char*) MEISTER_TRADE_ADDR_67E4E8,
					((ENTITY_SLOT*) o)->home_building.p + 5,
					pr->sell_quantity,
					(char*) &((OBJECT_PROTOTYPE*) lpObjektePROT)[pr->object_id] + 1
				);
				price = gm_GetSeasonPrice(pr->object_id, gm_ActiveTownIndex);
				sprintf(
					v.line,
					(char*) MEISTER_TRADE_ADDR_67E358,
					-1,
					*(int*) (bld + 2),
					pr->object_id,
					pr->sell_quantity,
					gm_ActiveTownIndex,
					(double) price
				);
				tmp = gm_GetSeasonPrice(pr->object_id, gm_ActiveTownIndex);
				cm_SendSellObjekt(-1, *(int*) (bld + 2), pr->object_id, pr->sell_quantity, gm_ActiveTownIndex, tmp);
				pr->sell_quantity = 0;
				continue;
			}
			tmp = gm_GetStorageSlotCapacity((char*) q, pr->object_id);
			if (pr->sell_quantity == 0) {
				continue;
			}
			for (j = 0; j < v.s2.cap; j++) {
				if (v.s2.ids[j] != 0 && v.s2.ids[j] != pr->object_id) {
					continue;
				}
				tmp = pr->sell_quantity < tmp ? pr->sell_quantity : tmp;
				if (tmp == 0) {
					break;
				}
				sprintf(
					v.line,
					(char*) MEISTER_TRADE_ADDR_67E358,
					*(int*) (bld + 2),
					q->entity_id.s32,
					pr->object_id,
					tmp,
					gm_ActiveTownIndex,
					0
				);
				cm_SendSellObjekt(*(int*) (bld + 2), q->entity_id.s32, pr->object_id, tmp, gm_ActiveTownIndex, 0);
				v.m.ids[cnt] = pr->object_id;
				v.m.slots[cnt] = *(int*) (gm_MarketEntity + 1);
				cnt++;
				sent = 1;
				pr->sell_quantity -= tmp;
				v.s2.ids[j] = pr->object_id;
				if (pr->sell_quantity == 0) {
					break;
				}
			}
		}
	}

	/* 0x0f60-0x136f: leftover producer stock becomes a request */
	cnt = 0;
	n = 0;
	for (i = 0, pr = (Prod*) PRODUCER_TABLE_BASE; n < 3; i++, pr++) {
		if (i >= ai_ResourceCount) {
			break;
		}
		if (pr->f14 == 0) {
			continue;
		}
		tmp = gm_GetStorageSlotCapacity((char*) q, (unsigned short) pr->object_id);
		if (pr->f08 == 0) {
			continue;
		}
		v.m.ids[3 + n] = (unsigned short) pr->object_id;
		v.m.slots[3 + n] = *(int*) (((char*) pr->f08) + 1);
		v.m.f88[n] = tmp < pr->f14 ? tmp : pr->f14;
		n++;
		pr->f14 = 0;
		sent = 1;
	}

	/* 0x136f-0x1483: log and send the request */
	if (sent) {
		if (o == ai_CurrentMeisterBuilding) {
			for (i = 0; i < 3; i++) {
				if (v.m.ids[i] != 0) {
					sprintf(v.line, (char*) ADDR_67E4D8, (char*) &((OBJECT_PROTOTYPE*) lpObjektePROT)[v.m.ids[i]] + 1);
				}
			}
			for (i = 0; i < 3; i++) {
				if (v.m.ids[3 + i] != 0) {
					sprintf(
						v.line,
						(char*) MEISTER_TRADE_ADDR_67E4B8,
						v.m.f88[i],
						(char*) &((OBJECT_PROTOTYPE*) lpObjektePROT)[v.m.ids[3 + i]] + 1
					);
				}
			}
		}
		{
			BUILDING_RECORD* tpx = (BUILDING_RECORD*) ((ENTITY_SLOT*) o)->home_building.p;
			int s = v.m.slots[0];

			if (s == -1) {
				s = v.m.slots[3];
			}
			v.m.type = 0xb;
			v.m.state = *(int*) (MEISTER_TRADE_ADDR_7F4CA0 + tpx->slot_index.u16 * 0x21c + 4);
			v.m.f0c = tpx->entity_id.s32;
			v.m.p28 = gm_GameTime;
			v.m.p2c = gm_GameTimeHour;
			v.m.p30 = gm_GameTimeSliceDword;
			v.m.p34 = gm_GameTimeTailWord;
			v.m.flag2 = 1;
			v.m.f58 = r->entity_id.s32;
			v.m.f5c = s;
			v.m.f60 = ((ENTITY_SLOT*) o)->entity_id.s32;
			if (*(int*) MEISTER_TRADE_ADDR_100B0A4 == 0) {
				cm_SendCopyEntityData((int) &v.m);
				ai_DispatchedTradeCount = ai_DispatchedTradeCount + 1;
			}
		}
	}

tail:
	{
		BUILDING_RECORD* tpx = (BUILDING_RECORD*) ((ENTITY_SLOT*) o)->home_building.p;
		char* nx = (char*) gm_QueryEntities(tpx->object_list_head.s32, 3, 6, 4, 0x1d, 3, tpx->slot_index.u16);

		if (nx != ((char*) r)) {
			while (gm_NextEntityQueryMatch() != ((char*) r)) {
				;
			}
		}
		r = (OBJECT_INSTANCE*) gm_NextEntityQueryMatch();
	}
	goto next_request;
}
