#include "Develop/DieGildeAddOn/game/building_record.h"
#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/DieGildeAddOn/game/he_action_record.h"
#include "Develop/DieGildeAddOn/game/object_instance.h"
#if defined(REBREW_GOLDDETL)
#define MEISTER_TRADE_ADDR_7F4CA2 ((int) gm_EntitySlotTable + 0x2)
#define MEISTER_TRADE_ADDR_7F4CA0 ((int) gm_EntitySlotTable)
#define MEISTER_TRADE_ADDR_7F4CA4 0x79cd44
#define MEISTER_TRADE_ADDR_AED32C ((int) &cm_PacketDeltaBase)
#define MEISTER_TRADE_ADDR_100B0A4 ((int) &ai_MeisterTradeAbortFlag)
#define MEISTER_TRADE_ADDR_67E708 ((int) "Verkauf von %li Einheiten %s, weil der Preis f\374r den Boss ok ist")
#define MEISTER_TRADE_ADDR_67E6CC ((int) "Verkauf wegen guter Gewinnspanne von %li Einheiten %s")
#define MEISTER_TRADE_ADDR_67E6AC ((int) "Notverkauf von %li Einheiten %s")
#define MEISTER_TRADE_ADDR_67E674 ((int) "Notverkauf von %li Einheiten %s wegen \374berf\374lltem Lager")
#define MEISTER_TRADE_ADDR_67E634 ((int) "ai_MeisterTrade(): Von Auto in \"%s\" %li Einheiten %s entladen")
#define MEISTER_TRADE_ADDR_67E600 0x628c50
#define MEISTER_TRADE_ADDR_67E358 ((int) "cm_RequestSellObjekt(%i, %i, %i, %i, %i, %i)")
#define MEISTER_TRADE_ADDR_67E5D0 ((int) "ai_MeisterTrade(): \"%s\" hat leeren Slot f\374r %s")
#define MEISTER_TRADE_ADDR_67E588 ((int) "ai_MeisterTrade(): Fake-Verkauf aus Lager in \"%s\" von %li Einheiten %s")
#define MEISTER_TRADE_ADDR_67E540 0x628b90
#define MEISTER_TRADE_ADDR_67E4E8                                                                                      \
	((int) "ai_MeisterTrade(): Fake-Verkauf in \"%s\" von %li Einheiten %s, weil kein Marktlager")
#define MEISTER_TRADE_ADDR_67E4B8 ((int) "Einkauf von %li Einheiten %s")
#elif defined(REBREW_GOLD)
#define MEISTER_TRADE_ADDR_7F4CA2 ((int) gm_EntitySlotTable + 0x2)
#define MEISTER_TRADE_ADDR_7F4CA0 ((int) gm_EntitySlotTable)
#define MEISTER_TRADE_ADDR_7F4CA4 0x770b84
#define MEISTER_TRADE_ADDR_AED32C ((int) &cm_PacketDeltaBase)
#define MEISTER_TRADE_ADDR_100B0A4 0xf86a24
#define MEISTER_TRADE_ADDR_67E708 ((int) "Verkauf von %li Einheiten %s, weil der Preis f\374r den Boss ok ist")
#define MEISTER_TRADE_ADDR_67E6CC ((int) "Verkauf wegen guter Gewinnspanne von %li Einheiten %s")
#define MEISTER_TRADE_ADDR_67E6AC ((int) "Notverkauf von %li Einheiten %s")
#define MEISTER_TRADE_ADDR_67E674 ((int) "Notverkauf von %li Einheiten %s wegen \374berf\374lltem Lager")
#define MEISTER_TRADE_ADDR_67E634 ((int) "ai_MeisterTrade(): Von Auto in \"%s\" %li Einheiten %s entladen")
#define MEISTER_TRADE_ADDR_67E600 0x5ff998
#define MEISTER_TRADE_ADDR_67E358 ((int) "cm_RequestSellObjekt(%i, %i, %i, %i, %i, %i)")
#define MEISTER_TRADE_ADDR_67E5D0 ((int) "ai_MeisterTrade(): \"%s\" hat leeren Slot f\374r %s")
#define MEISTER_TRADE_ADDR_67E588 ((int) "ai_MeisterTrade(): Fake-Verkauf aus Lager in \"%s\" von %li Einheiten %s")
#define MEISTER_TRADE_ADDR_67E540 0x5ff8d8
#define MEISTER_TRADE_ADDR_67E4E8                                                                                      \
	((int) "ai_MeisterTrade(): Fake-Verkauf in \"%s\" von %li Einheiten %s, weil kein Marktlager")
#define MEISTER_TRADE_ADDR_67E4B8 ((int) "Einkauf von %li Einheiten %s")
#else
#define MEISTER_TRADE_ADDR_7F4CA2 ((int) gm_EntitySlotTable + 0x2)
#define MEISTER_TRADE_ADDR_7F4CA0 ((int) gm_EntitySlotTable)
#define MEISTER_TRADE_ADDR_7F4CA4 0x7f4ca4
#define MEISTER_TRADE_ADDR_AED32C ((int) &cm_PacketDeltaBase)
#define MEISTER_TRADE_ADDR_100B0A4 ((int) &ai_MeisterTradeAbortFlag)
#define MEISTER_TRADE_ADDR_67E708 ((int) "Verkauf von %li Einheiten %s, weil der Preis f\374r den Boss ok ist")
#define MEISTER_TRADE_ADDR_67E6CC ((int) "Verkauf wegen guter Gewinnspanne von %li Einheiten %s")
#define MEISTER_TRADE_ADDR_67E6AC ((int) "Notverkauf von %li Einheiten %s")
#define MEISTER_TRADE_ADDR_67E674 ((int) "Notverkauf von %li Einheiten %s wegen \374berf\374lltem Lager")
#define MEISTER_TRADE_ADDR_67E634 ((int) "ai_MeisterTrade(): Von Auto in \"%s\" %li Einheiten %s entladen")
#define MEISTER_TRADE_ADDR_67E600 ((int) "ai_MeisterTrade(): %s ist in \"%s\" schon vorhanden")
#define MEISTER_TRADE_ADDR_67E358 ((int) "cm_RequestSellObjekt(%i, %i, %i, %i, %i, %i)")
#define MEISTER_TRADE_ADDR_67E5D0 ((int) "ai_MeisterTrade(): \"%s\" hat leeren Slot f\374r %s")
#define MEISTER_TRADE_ADDR_67E588 ((int) "ai_MeisterTrade(): Fake-Verkauf aus Lager in \"%s\" von %li Einheiten %s")
#define MEISTER_TRADE_ADDR_67E540 ((int) "ai_MeisterTrade(): Fake-Verkauf aus Auto in \"%s\" von %li Einheiten %s")
#define MEISTER_TRADE_ADDR_67E4E8                                                                                      \
	((int) "ai_MeisterTrade(): Fake-Verkauf in \"%s\" von %li Einheiten %s, weil kein Marktlager")
#define MEISTER_TRADE_ADDR_67E4B8 ((int) "Einkauf von %li Einheiten %s")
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
extern char gm_EntitySlotTable[];
extern char ai_ProductionGoodsPlans[];
extern char ai_ResourceRequests[];
extern char gm_EntitySlotTable[];
extern char* cm_PacketDeltaBase;
extern int ai_MeisterTradeAbortFlag;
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
extern int ai_ResourceRequestCount, ai_ProductionGoodsCount;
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

int ai_MeisterTradeAllgemein(char* besitzer, char* anfrage);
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
#define PRODUCER_TABLE_BASE ((int) ai_ResourceRequests)
#define TOWN_STOCK_TABLE_BASE ((int) ai_ProductionGoodsPlans)
#elif defined(REBREW_GOLD)
#define PRODUCER_TABLE_BASE 0x00f86a40
#define TOWN_STOCK_TABLE_BASE ((int) ai_ProductionGoodsPlans)
#else
#define PRODUCER_TABLE_BASE ((int) ai_ResourceRequests)
#define TOWN_STOCK_TABLE_BASE ((int) ai_ProductionGoodsPlans)
#endif

#if defined(REBREW_GOLDDETL) /* German twin GOLDDETL 0x478940: addresses read from its body (D18) */
#define ADDR_67E4D8 ((int) "Verkauf von %s")
#elif defined(REBREW_GOLD)
#define ADDR_67E4D8 ((int) "Verkauf von %s")
#else
#define ADDR_67E4D8 ((int) "Verkauf von %s")
#endif
/* ADDRESS: GOLDTL 0x00489a70 */
/* ADDRESS: GOLDDETL 0x00478940 */
/* ADDRESS: GOLDDE 0x0048a4d0 */
int ai_MeisterTrade(char* besitzer, char* anfrage)
{
	OBJECT_INSTANCE* objekt_a;
	OBJECT_INSTANCE* objekt_b;
	HE_ACTION_RECORD* handlung;
	ENTITY_SLOT* besitzer_slot;
	BUILDING_RECORD* gebaeude_rec;
	Prod* produzent;
	Prod* produzent_b;
	Town* stadt_lager;
	unsigned short id;
	int i;
	int j;
	int n;
	int anzahl;
	int gesendet;
	int gefunden;
	int zwischen;
	int preis;
	char type;
	int slot;
	int off;
	float preis_faktor;
	struct {
		Msg m;
		Stock s1;
		Stock s2;
		Stock s3;
		char line[0x400];
	} v;

	/* 0x0000: general trade for special request type 0x116 */
	if (*(unsigned short*) anfrage == 0x116) {
		return ai_MeisterTradeAllgemein(besitzer, anfrage);
	}

	/* 0x002d-0x00b0: producer records holding more than a third of demand */
	for (i = 0; i < ai_ResourceRequestCount; i++) {
		int qty;
		produzent = (Prod*) PRODUCER_TABLE_BASE + i;
		if ((produzent->flags & 6) != 0) {
			continue;
		}
		if ((produzent->flags & 8) == 0) {
			continue;
		}
		qty = produzent->object_id;
		if (produzent->qty28 <= gm_GetStorageSlotCapacity(anfrage, qty) / 3) {
			continue;
		}
		if (((BUILDING_PROTOTYPE*) lpGebaeudePROT)[(unsigned char) *(((ENTITY_SLOT*) besitzer)->home_building.p)]
				.category == 0x16) {
			produzent->sell_quantity = produzent->qty28 / 2;
		}
		else {
			produzent->sell_quantity = produzent->qty28;
		}
	}

	/* 0x00b0-0x00c0: building busy flag; the pricing pass runs once */
	besitzer_slot = (ENTITY_SLOT*) besitzer;
	if ((gm_GameTimeHour & 0xffff) % 2) {
		if ((besitzer_slot->f_1b4.s32 & 0x200) == 0) {
			/* 0x00c0-0x0198: sell town stock on a good preis */
			for (i = 0; i < ai_ProductionGoodsCount; i++) {
				stadt_lager = (Town*) TOWN_STOCK_TABLE_BASE + i;
				if ((stadt_lager->flags54 & 6) != 0) {
					continue;
				}
				if ((stadt_lager->flags54 & 8) != 0 && stadt_lager->available_quantity <= 3) {
					continue;
				}
				if (*(unsigned char*) (MEISTER_TRADE_ADDR_7F4CA2 +
									   ((BUILDING_RECORD*) besitzer_slot->home_building.p)->slot_index.u16 * 0x21c) ==
					6) {
					preis_faktor = hp_GetProdSellPriceFactor((char*) besitzer_slot->home_building.p);
					if (preis_faktor <= gm_GetSeasonPrice(stadt_lager->object_id, gm_ActiveTownIndex) /
											eval_ObjektPreis2Credits(stadt_lager->object_id, 100)) {
						stadt_lager->sell_quantity = stadt_lager->available_quantity;
						if ((char*) besitzer_slot == ai_CurrentMeisterBuilding) {
							sprintf(
								v.line,
								(char*) MEISTER_TRADE_ADDR_67E708,
								stadt_lager->sell_quantity,
								(char*) &((OBJECT_PROTOTYPE*) lpObjektePROT)[stadt_lager->object_id] + 1
							);
						}
					}
				}
				else {
					preis_faktor = eval_ObjektPreis2Credits(stadt_lager->object_id, 100) /
								   gm_GetSeasonPrice(stadt_lager->object_id, gm_ActiveTownIndex);
					if (preis_faktor < flt_1_0 && gm_RandomFloat01() * flt_1_25 + 0.25 >= preis_faktor) {
						stadt_lager->sell_quantity = stadt_lager->available_quantity;
						if ((char*) besitzer_slot == ai_CurrentMeisterBuilding) {
							sprintf(
								v.line,
								(char*) MEISTER_TRADE_ADDR_67E6CC,
								stadt_lager->sell_quantity,
								(char*) &((OBJECT_PROTOTYPE*) lpObjektePROT)[stadt_lager->object_id] + 1
							);
						}
					}
				}
			}

			{
				/* 0x0198-0x02a5: fill the own market stall to 32000 */
				if (besitzer_slot->ai_spending_budget >= 0xc80) {
					if (gm_AccumulateTyped2((void*) (MEISTER_TRADE_ADDR_7F4CA0 +
													 *(unsigned short*) (besitzer_slot->home_building.p + 0x27) *
														 0x21c)) >= 0x1f40) {
						goto dump_stock;
					}
				}
				zwischen = besitzer_slot->ai_spending_budget;
				if (zwischen >=
					gm_AccumulateTyped2((void*) (MEISTER_TRADE_ADDR_7F4CA0 +
												 *(unsigned short*) (besitzer_slot->home_building.p + 0x27) * 0x21c))) {
					zwischen = gm_AccumulateTyped2((void*) (MEISTER_TRADE_ADDR_7F4CA0 +
															*(unsigned short*) (besitzer_slot->home_building.p + 0x27) *
																0x21c));
				}
			}
			if (zwischen >= 0x7d00) {
				goto dump_stock;
			}
			i = 0;
			for (; zwischen < 0x7d00; i++) {
				if (i >= ai_ProductionGoodsCount) {
					break;
				}
				stadt_lager = (Town*) TOWN_STOCK_TABLE_BASE + i;
				if ((stadt_lager->flags54 & 6) != 0) {
					continue;
				}
				preis = (int) gm_GetSeasonPrice(stadt_lager->object_id, gm_ActiveTownIndex);
				j = 0x7d00 / preis;
				if (j < 1) {
					j = 1;
				}
				stadt_lager->sell_quantity = j < stadt_lager->available_quantity ? j : stadt_lager->available_quantity;
				zwischen += preis * j;
				if (besitzer == ai_CurrentMeisterBuilding) {
					sprintf(
						v.line,
						(char*) MEISTER_TRADE_ADDR_67E6AC,
						stadt_lager->sell_quantity,
						(char*) &((OBJECT_PROTOTYPE*) lpObjektePROT)[stadt_lager->object_id] + 1
					);
				}
			}

		dump_stock:
			/* 0x02a5-0x0334: dump full town stock */
			for (i = 0; i < ai_ProductionGoodsCount; i++) {
				stadt_lager = (Town*) TOWN_STOCK_TABLE_BASE + i;
				if ((stadt_lager->flags54 & 6) != 0) {
					continue;
				}
				if (stadt_lager->available_quantity <=
					gm_GetStorageSlotCapacity(anfrage, stadt_lager->object_id) * 3 / 4) {
					continue;
				}
				zwischen = stadt_lager->available_quantity / 4;
				if (zwischen < 5) {
					zwischen = 5;
				}
				stadt_lager->sell_quantity = zwischen;
				if (stadt_lager->available_quantity < zwischen) {
					stadt_lager->sell_quantity = stadt_lager->available_quantity;
					zwischen = stadt_lager->available_quantity;
				}
				if (besitzer == ai_CurrentMeisterBuilding) {
					sprintf(
						v.line,
						(char*) MEISTER_TRADE_ADDR_67E674,
						zwischen,
						(char*) &((OBJECT_PROTOTYPE*) lpObjektePROT)[stadt_lager->object_id] + 1
					);
				}
			}
		}
		besitzer_slot->f_1b4.s32 |= 0x200;
	}
	else {
		besitzer_slot->f_1b4.s32 &= ~0x200;
	}

	/* 0x0334-0x03a7: collect the own stock lanes */
	gm_CollectBuildingStock(((ENTITY_SLOT*) besitzer)->home_building.p, &v.s1, 1);
	gm_CollectBuildingStock(((ENTITY_SLOT*) besitzer)->home_building.p, &v.s3, 0);

	/* 0x03a7-0x0420: drop producer requests already being handled */
	for (i = 0; i < ai_ResourceRequestCount; i++) {
		produzent = (Prod*) PRODUCER_TABLE_BASE + i;
		if ((produzent->flags & 6) == 0) {
			continue;
		}
		objekt_b = gm_QueryEntities(*(int*) (anfrage + 0x14), 1, 0, produzent->object_id);
		if (objekt_b == 0) {
			continue;
		}
		zwischen = 4;
		if (objekt_b->f_1c.s32 == 4) {
			continue;
		}
		cm_BeginPacketFieldDelta((char*) objekt_b, objekt_b->entity_id.s32);
		cm_AppendPacketFieldDelta(
			4,
			1,
			(int) (char*) objekt_b - *(int*) MEISTER_TRADE_ADDR_AED32C + 0x1c,
			(char*) &zwischen
		);
		cm_RequestChangeAttribute();
	}

	gebaeude_rec = (BUILDING_RECORD*) ((ENTITY_SLOT*) besitzer)->home_building.p;
	type = ((BUILDING_PROTOTYPE*) lpGebaeudePROT)[(unsigned char) gebaeude_rec->type.c].category;
	if (type == 0xd || type == 0xb || type == 0xc) {
		/* 0x0420-0x04b7: drop town requests already being handled */
		for (i = 0; i < ai_ProductionGoodsCount; i++) {
			stadt_lager = (Town*) TOWN_STOCK_TABLE_BASE + i;
			if ((stadt_lager->flags54 & 6) != 0) {
				continue;
			}
			objekt_b = gm_QueryEntities(*(int*) (anfrage + 0x14), 1, 0, stadt_lager->object_id);
			if (objekt_b == 0) {
				continue;
			}
			if (objekt_b->f_1c.s32 == 0) {
				continue;
			}
			zwischen = 0;
			cm_BeginPacketFieldDelta((char*) objekt_b, objekt_b->entity_id.s32);
			cm_AppendPacketFieldDelta(
				4,
				1,
				(int) (char*) objekt_b - *(int*) MEISTER_TRADE_ADDR_AED32C + 0x1c,
				(char*) &zwischen
			);
			cm_RequestChangeAttribute();
		}
	}

	/* 0x04b7: request loop head */
	gebaeude_rec = (BUILDING_RECORD*) ((ENTITY_SLOT*) besitzer)->home_building.p;
	objekt_b = gm_QueryEntities(gebaeude_rec->object_list_head.s32, 3, 6, 4, 0x1d, 3, gebaeude_rec->slot_index.u16);
next_request:
	if (objekt_b == 0) {
		return 1;
	}
	gebaeude_rec = (BUILDING_RECORD*) ((ENTITY_SLOT*) besitzer)->home_building.p;
	if (objekt_b->f_1c.s32 != gebaeude_rec->entity_id.s32) {
		goto tail;
	}
	if (objekt_b->f_12.u8 < 0x21) {
		/* 0x0520-0x0572: unload the cart into the store */
		slot = gebaeude_rec->slot_index.u16;
		memset(&v.m, 0, sizeof(v.m));
		v.m.type = 0x10;
		v.m.state = *(int*) (MEISTER_TRADE_ADDR_7F4CA4 + slot * 0x21c);
		v.m.p2c = gm_GameTimeHour;
		v.m.f0c = gebaeude_rec->entity_id.s32;
		v.m.p28 = gm_GameTime;
		v.m.flag2 = 1;
		v.m.p30 = gm_GameTimeSliceDword;
		v.m.p34 = gm_GameTimeTailWord;
		gm_AddTime(&v.m.p28, 0, 0, 0xa);
		v.m.f58 = objekt_b->entity_id.s32;
		v.m.slots[0] = 5;
		*(int*) ((char*) &v.m + 0x84) = 0;
		v.m.f5c = 0x64 - objekt_b->f_12.u8;
		cm_SendCopyEntityData((int) &v.m);
		goto tail;
	}

	/* 0x0572-0x05f0: is the cart already unloaded? */
	handlung = he_StartHandlungSearch(2, 0, 0xb, 3, *(int*) (((ENTITY_SLOT*) besitzer)->home_building.p + 1));
	while (handlung != 0) {
		if (objekt_b->entity_id.s32 == handlung->f_ac.s32) {
			goto tail;
		}
		handlung = he_fn_Handlung();
	}

	/* 0x05f0-0x0630: prepare the cart stock and message */
	anzahl = 0;
	memset(&v.m, 0, sizeof(v.m));
	gesendet = 0;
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
	gm_CalcEntityInventoryStats((char*) objekt_b, &v.s2);
	objekt_a = gm_QueryEntities(objekt_b->children, 1, 0, 0x1dd);
	if (objekt_a == 0) {
		objekt_a = gm_QueryEntities(objekt_b->children, 1, 0, 0x1dd);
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
			((ENTITY_SLOT*) besitzer)->home_building.p + 5,
			v.s2.vals[i],
			((char*) &((OBJECT_PROTOTYPE*) lpObjektePROT)[id]) + 1
		);
		produzent = 0;
		for (produzent_b = (Prod*) PRODUCER_TABLE_BASE;
			 (int) produzent_b < (int) TOWN_STOCK_TABLE_BASE && produzent == 0;
			 produzent_b++) {
			if (produzent_b->object_id == id) {
				produzent = produzent_b;
			}
		}
		if (produzent == 0) {
			goto no_market;
		}
		if ((produzent->flags & 2) == 0) {
			goto no_market;
		}
		gefunden = 0;
		for (j = 0; j < v.s1.cap && gefunden == 0; j++) {
			if (v.s1.ids[j] != id) {
				continue;
			}
			sprintf(
				v.line,
				(char*) MEISTER_TRADE_ADDR_67E600,
				((ENTITY_SLOT*) besitzer)->home_building.p + 5,
				((char*) &((OBJECT_PROTOTYPE*) lpObjektePROT)[id]) + 1
			);
			zwischen = v.s1.caps[j] - v.s1.vals[j];
			if (v.s2.vals[i] < zwischen) {
				zwischen = v.s2.vals[i];
			}
			if (zwischen != 0) {
				sprintf(
					v.line,
					(char*) MEISTER_TRADE_ADDR_67E358,
					*(int*) (anfrage + 2),
					objekt_a->entity_id.s32,
					id,
					zwischen,
					gm_ActiveTownIndex,
					0
				);
				cm_SendSellObjekt(*(int*) (anfrage + 2), objekt_a->entity_id.s32, id, zwischen, gm_ActiveTownIndex, 0);
			}
			v.s2.vals[i] -= zwischen;
			if (v.s2.vals[i] == 0) {
				v.s2.ids[i] = 0;
			}
			v.s1.vals[j] += zwischen;
			gefunden = 1;
		}
		for (j = 0; gefunden == 0 && j < v.s1.cap; j++) {
			if (v.s1.ids[j] != 0) {
				continue;
			}
			sprintf(
				v.line,
				(char*) MEISTER_TRADE_ADDR_67E5D0,
				((ENTITY_SLOT*) besitzer)->home_building.p + 5,
				((char*) &((OBJECT_PROTOTYPE*) lpObjektePROT)[id]) + 1
			);
			zwischen = gm_GetStorageSlotCapacity(anfrage, id);
			if (v.s2.vals[i] < zwischen) {
				zwischen = v.s2.vals[i];
			}
			sprintf(
				v.line,
				(char*) MEISTER_TRADE_ADDR_67E358,
				*(int*) (anfrage + 2),
				objekt_a->entity_id.s32,
				id,
				zwischen,
				gm_ActiveTownIndex,
				0
			);
			cm_SendSellObjekt(*(int*) (anfrage + 2), objekt_a->entity_id.s32, id, zwischen, gm_ActiveTownIndex, 0);
			v.s2.vals[i] -= zwischen;
			if (v.s2.vals[i] == 0) {
				v.s2.ids[i] = 0;
			}
			v.s1.ids[j] = v.s2.ids[i];
			v.s1.vals[j] += zwischen;
			gefunden = 1;
		}
		/* 0x08b0-0x0970: fake sale out of the store */
		for (j = 0; gefunden == 0 && j < v.s1.cap; j++) {
			for (produzent_b = (Prod*) PRODUCER_TABLE_BASE;
				 produzent_b < (Prod*) TOWN_STOCK_TABLE_BASE && gefunden == 0;
				 produzent_b++) {
				if (produzent_b->object_id != v.s1.ids[j]) {
					continue;
				}
				if ((produzent_b->flags & 2) != 0 && produzent_b->f30 <= produzent->f30) {
					continue;
				}
				sprintf(
					v.line,
					(char*) MEISTER_TRADE_ADDR_67E588,
					((ENTITY_SLOT*) besitzer)->home_building.p + 5,
					v.s1.vals[j],
					((char*) &((OBJECT_PROTOTYPE*) lpObjektePROT)[v.s1.ids[j]]) + 1
				);
				preis = gm_GetSeasonPrice(v.s1.ids[j], gm_ActiveTownIndex);
				sprintf(
					v.line,
					(char*) MEISTER_TRADE_ADDR_67E358,
					-1,
					*(int*) (anfrage + 2),
					v.s1.ids[j],
					v.s1.vals[j],
					gm_ActiveTownIndex,
					(double) preis
				);
				zwischen = gm_GetSeasonPrice(v.s1.ids[j], gm_ActiveTownIndex);
				cm_SendSellObjekt(-1, *(int*) (anfrage + 2), v.s1.ids[j], v.s1.vals[j], gm_ActiveTownIndex, zwischen);
				preis = (int) gm_GetSeasonPrice(v.s1.ids[j], gm_ActiveTownIndex) +
						((ENTITY_SLOT*) besitzer)->ai_spending_budget;
				v.s1.ids[j] = 0;
				((ENTITY_SLOT*) besitzer)->ai_spending_budget = preis;
				v.s1.vals[j] = 0;
				zwischen = gm_GetStorageSlotCapacity(anfrage, id);
				if (v.s2.vals[i] < zwischen) {
					zwischen = v.s2.vals[i];
				}
				sprintf(
					v.line,
					(char*) MEISTER_TRADE_ADDR_67E358,
					*(int*) (anfrage + 2),
					objekt_a->entity_id.s32,
					id,
					zwischen,
					gm_ActiveTownIndex,
					0
				);
				cm_SendSellObjekt(*(int*) (anfrage + 2), objekt_a->entity_id.s32, id, zwischen, gm_ActiveTownIndex, 0);
				v.s2.vals[i] -= zwischen;
				if (v.s2.vals[i] == 0) {
					v.s2.ids[i] = 0;
				}
				v.s1.ids[j] = v.s2.ids[i];
				gefunden = 1;
				v.s1.vals[j] += zwischen;
			}
		}
	no_market:
		/* 0x0970-0x0aa0: cart item without a market place */
		if (v.s2.vals[i] != 0) {
			sprintf(
				v.line,
				(char*) MEISTER_TRADE_ADDR_67E540,
				((ENTITY_SLOT*) besitzer)->home_building.p + 5,
				v.s2.vals[i],
				((char*) &((OBJECT_PROTOTYPE*) lpObjektePROT)[id]) + 1
			);
			preis = gm_GetSeasonPrice(id, gm_ActiveTownIndex);
			sprintf(
				v.line,
				(char*) MEISTER_TRADE_ADDR_67E358,
				-1,
				*(int*) (anfrage + 2),
				id,
				v.s2.vals[i],
				gm_ActiveTownIndex,
				(double) preis
			);
			zwischen = gm_GetSeasonPrice(id, gm_ActiveTownIndex);
			cm_SendSellObjekt(-1, *(int*) (anfrage + 2), id, v.s2.vals[i], gm_ActiveTownIndex, zwischen);
			preis = (int) gm_GetSeasonPrice(id, gm_ActiveTownIndex) + ((ENTITY_SLOT*) besitzer)->ai_spending_budget;
			((ENTITY_SLOT*) besitzer)->ai_spending_budget = preis;
			v.s2.ids[i] = 0;
			v.s2.vals[i] = 0;
		}
	}

	/* 0x0aa0-0x0bf0: route the own stock into the request */
	for (i = 0; i < v.s1.cap && anzahl < 3; i++) {
		id = v.s1.ids[i];
		if (id == 0) {
			continue;
		}
		gefunden = 0;
		stadt_lager = (Town*) TOWN_STOCK_TABLE_BASE;
		for (j = 0; j < ai_ProductionGoodsCount && gefunden == 0; j++, stadt_lager++) {
			if (id == stadt_lager->object_id) {
				gefunden = 1;
			}
		}
		if (gefunden) {
			continue;
		}
		gefunden = 0;
		produzent = (Prod*) PRODUCER_TABLE_BASE;
		for (j = 0; j < ai_ResourceRequestCount && gefunden == 0; j++, produzent++) {
			if (produzent->object_id == id) {
				gefunden = 1;
			}
		}
		if (gefunden) {
			continue;
		}
		zwischen = gm_GetStorageSlotCapacity((char*) objekt_a, id);
		for (j = 0; j < v.s2.cap; j++) {
			if (v.s2.ids[j] != 0 && v.s2.ids[j] != id) {
				continue;
			}
			zwischen = v.s1.vals[i] < zwischen ? v.s1.vals[i] : zwischen;
			if (zwischen == 0) {
				break;
			}
			sprintf(
				v.line,
				(char*) MEISTER_TRADE_ADDR_67E358,
				*(int*) (anfrage + 2),
				objekt_a->entity_id.s32,
				id,
				zwischen,
				gm_ActiveTownIndex,
				0
			);
			cm_SendSellObjekt(*(int*) (anfrage + 2), objekt_a->entity_id.s32, id, zwischen, gm_ActiveTownIndex, 0);
			v.m.ids[anzahl] = id;
			v.m.slots[anzahl] = *(int*) (gm_MarketEntity + 1);
			anzahl++;
			gesendet = 1;
			v.s1.vals[i] -= zwischen;
			v.s2.ids[j] = id;
			if (v.s1.vals[i] == 0) {
				break;
			}
		}
		if (v.s1.vals[i] != 0) {
			continue;
		}
		cm_RequestClearLagerslot(*(int*) (anfrage + 2), id);
		v.s1.ids[i] = 0;
	}

	/* 0x0bf0-0x0d30: route the cart ids reserved for the request */
	if (anzahl < 3) {
		for (i = 0; anzahl < 3 && i < v.s3.cap; i++) {
			id = v.s3.ids[i];
			if (id == 0) {
				continue;
			}
			gefunden = 0;
			stadt_lager = (Town*) TOWN_STOCK_TABLE_BASE;
			for (j = 0; j < ai_ProductionGoodsCount && gefunden == 0; j++, stadt_lager++) {
				if (stadt_lager->object_id == id) {
					gefunden = 1;
				}
			}
			if (gefunden) {
				continue;
			}
			gefunden = 0;
			produzent = (Prod*) PRODUCER_TABLE_BASE;
			for (j = 0; j < ai_ResourceRequestCount && gefunden == 0; j++, produzent++) {
				if (produzent->object_id == id) {
					gefunden = 1;
				}
			}
			if (gefunden) {
				continue;
			}
			zwischen = gm_GetStorageSlotCapacity((char*) objekt_a, id);
			if (v.s3.vals[i] == 0) {
				continue;
			}
			for (j = 0; v.s2.cap > j; j++) {
				if (v.s2.ids[j] != 0 && v.s2.ids[j] != id) {
					continue;
				}
				zwischen = v.s3.vals[i] < zwischen ? v.s3.vals[i] : zwischen;
				if (zwischen == 0) {
					break;
				}
				sprintf(
					v.line,
					(char*) MEISTER_TRADE_ADDR_67E358,
					*(int*) (anfrage + 2),
					objekt_a->entity_id.s32,
					id,
					zwischen,
					gm_ActiveTownIndex,
					0
				);
				cm_SendSellObjekt(*(int*) (anfrage + 2), objekt_a->entity_id.s32, id, zwischen, gm_ActiveTownIndex, 0);
				v.m.ids[anzahl] = id;
				v.m.slots[anzahl] = *(int*) (gm_MarketEntity + 1);
				anzahl++;
				gesendet = 1;
				v.s3.vals[i] -= zwischen;
				v.s2.ids[j] = id;
				if (v.s3.vals[i] == 0) {
					break;
				}
			}
			if (v.s3.vals[i] != 0) {
				continue;
			}
			cm_RequestClearLagerslot(*(int*) (anfrage + 2), id);
			v.s3.ids[i] = 0;
		}
	}

	/* 0x0d30-0x0f60: sell collected stock, town first */
	if (anzahl < 3) {
		for (i = 0; anzahl < 3; i++) {
			if (i >= ai_ProductionGoodsCount) {
				break;
			}
			stadt_lager = (Town*) TOWN_STOCK_TABLE_BASE + i;
			if (stadt_lager->sell_quantity == 0) {
				continue;
			}
			zwischen = gm_GetStorageSlotCapacity((char*) objekt_a, stadt_lager->object_id);
			if (stadt_lager->sell_quantity == 0) {
				continue;
			}
			for (j = 0; j < v.s2.cap; j++) {
				if (v.s2.ids[j] != 0 && v.s2.ids[j] != stadt_lager->object_id) {
					continue;
				}
				zwischen = stadt_lager->sell_quantity < zwischen ? stadt_lager->sell_quantity : zwischen;
				if (zwischen == 0) {
					break;
				}
				sprintf(
					v.line,
					(char*) MEISTER_TRADE_ADDR_67E358,
					*(int*) (anfrage + 2),
					objekt_a->entity_id.s32,
					stadt_lager->object_id,
					zwischen,
					gm_ActiveTownIndex,
					0
				);
				cm_SendSellObjekt(
					*(int*) (anfrage + 2),
					objekt_a->entity_id.s32,
					stadt_lager->object_id,
					zwischen,
					gm_ActiveTownIndex,
					0
				);
				v.m.ids[anzahl] = stadt_lager->object_id;
				v.m.slots[anzahl] = *(int*) (gm_MarketEntity + 1);
				anzahl++;
				gesendet = 1;
				stadt_lager->sell_quantity -= zwischen;
				v.s2.ids[j] = stadt_lager->object_id;
				if (stadt_lager->sell_quantity == 0) {
					break;
				}
			}
		}
	}
	if (anzahl < 3) {
		for (i = 0; anzahl < 3; i++) {
			if (i >= ai_ResourceRequestCount) {
				break;
			}
			produzent = (Prod*) PRODUCER_TABLE_BASE + i;
			if (produzent->sell_quantity == 0) {
				continue;
			}
			if (!gm_FindCityItemHolder(produzent->object_id)) {
				sprintf(
					v.line,
					(char*) MEISTER_TRADE_ADDR_67E4E8,
					((ENTITY_SLOT*) besitzer)->home_building.p + 5,
					produzent->sell_quantity,
					(char*) &((OBJECT_PROTOTYPE*) lpObjektePROT)[produzent->object_id] + 1
				);
				preis = gm_GetSeasonPrice(produzent->object_id, gm_ActiveTownIndex);
				sprintf(
					v.line,
					(char*) MEISTER_TRADE_ADDR_67E358,
					-1,
					*(int*) (anfrage + 2),
					produzent->object_id,
					produzent->sell_quantity,
					gm_ActiveTownIndex,
					(double) preis
				);
				zwischen = gm_GetSeasonPrice(produzent->object_id, gm_ActiveTownIndex);
				cm_SendSellObjekt(
					-1,
					*(int*) (anfrage + 2),
					produzent->object_id,
					produzent->sell_quantity,
					gm_ActiveTownIndex,
					zwischen
				);
				produzent->sell_quantity = 0;
				continue;
			}
			zwischen = gm_GetStorageSlotCapacity((char*) objekt_a, produzent->object_id);
			if (produzent->sell_quantity == 0) {
				continue;
			}
			for (j = 0; j < v.s2.cap; j++) {
				if (v.s2.ids[j] != 0 && v.s2.ids[j] != produzent->object_id) {
					continue;
				}
				zwischen = produzent->sell_quantity < zwischen ? produzent->sell_quantity : zwischen;
				if (zwischen == 0) {
					break;
				}
				sprintf(
					v.line,
					(char*) MEISTER_TRADE_ADDR_67E358,
					*(int*) (anfrage + 2),
					objekt_a->entity_id.s32,
					produzent->object_id,
					zwischen,
					gm_ActiveTownIndex,
					0
				);
				cm_SendSellObjekt(
					*(int*) (anfrage + 2),
					objekt_a->entity_id.s32,
					produzent->object_id,
					zwischen,
					gm_ActiveTownIndex,
					0
				);
				v.m.ids[anzahl] = produzent->object_id;
				v.m.slots[anzahl] = *(int*) (gm_MarketEntity + 1);
				produzent->sell_quantity -= zwischen;
				gesendet = 1;
				anzahl++;
				v.s2.ids[j] = produzent->object_id;
				if (produzent->sell_quantity == 0) {
					break;
				}
			}
		}
	}

	/* 0x0f60-0x136f: leftover producer stock becomes a request */
	anzahl = 0;
	n = 0;
	for (i = 0, produzent = (Prod*) PRODUCER_TABLE_BASE; n < 3; i++, produzent++) {
		if (i >= ai_ResourceRequestCount) {
			break;
		}
		if (produzent->f14 == 0) {
			continue;
		}
		zwischen = gm_GetStorageSlotCapacity((char*) objekt_a, (unsigned short) produzent->object_id);
		if (produzent->f08 == 0) {
			continue;
		}
		v.m.ids[3 + n] = (unsigned short) produzent->object_id;
		v.m.slots[3 + n] = *(int*) (((char*) produzent->f08) + 1);
		v.m.f88[n] = zwischen < produzent->f14 ? zwischen : produzent->f14;
		produzent->f14 = 0;
		gesendet = 1;
		n++;
	}

	/* 0x136f-0x1483: log and send the request */
	if (gesendet) {
		if (besitzer == ai_CurrentMeisterBuilding) {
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
			BUILDING_RECORD* tpx = (BUILDING_RECORD*) ((ENTITY_SLOT*) besitzer)->home_building.p;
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
			v.m.f58 = objekt_b->entity_id.s32;
			v.m.f5c = s;
			v.m.f60 = ((ENTITY_SLOT*) besitzer)->entity_id.s32;
			if (*(int*) MEISTER_TRADE_ADDR_100B0A4 == 0) {
				cm_SendCopyEntityData((int) &v.m);
				ai_DispatchedTradeCount = ai_DispatchedTradeCount + 1;
			}
		}
	}

tail:
	{
		BUILDING_RECORD* tpx = (BUILDING_RECORD*) ((ENTITY_SLOT*) besitzer)->home_building.p;
		char* nx = (char*) gm_QueryEntities(tpx->object_list_head.s32, 3, 6, 4, 0x1d, 3, tpx->slot_index.u16);

		if (nx != ((char*) objekt_b)) {
			while (gm_NextEntityQueryMatch() != ((char*) objekt_b)) {
				;
			}
		}
		objekt_b = (OBJECT_INSTANCE*) gm_NextEntityQueryMatch();
	}
	goto next_request;
}
