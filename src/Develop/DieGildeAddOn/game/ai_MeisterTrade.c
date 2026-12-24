#include "Develop/DieGildeAddOn/game/building_record.h"
#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/DieGildeAddOn/game/he_action_record.h"
#include "Develop/DieGildeAddOn/game/object_instance.h"

/*
 * ai_MeisterTrade - master trade decisions for one building: prices and sells
 * town stock, fills the cart requests, unloads carts, routes stock into the
 * request message and sells leftovers.
 *
 * Native body 0x489a70-0x48b1f4 (1785 instructions, frame 0x74c, kept EBP
 * frame with 8-byte stack alignment). Block comments use native offsets.
 * Special request type 0x116 delegates to ai_MeisterTradeAllgemein.
 */
#include "Develop/DieGildeAddOn/game/building_prototype.h"
#include "Develop/DieGildeAddOn/game/object_prototype.h"

#include <stdio.h>
#include <string.h>
extern char gm_EntitySlotTable[];
extern char ai_ProductionGoodsPlans[];
extern char ai_ResourceRequests[];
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
extern char* gm_MarketEntity;
static const float flt_1_0 = 1.0f;
static const float flt_1_25 = 1.25f;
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
void cm_RequestClearLagerslot(int entity_id, int item_id);
int cm_SendSellObjekt(int targetId, int buildingId, int itemId, int amount, unsigned char marketId, int flags);
void cm_SendCopyEntityData(int a1);
char* gm_FindCityItemHolder(int who);
double gm_RandomFloat01(void);

#define MIN(a, b) ((a) < (b) ? (a) : (b))
#define MAX(a, b) ((a) < (b) ? (b) : (a))
#define PRODUCERS ((Prod*) ai_ResourceRequests)
#define TOWN_STOCK ((Town*) ai_ProductionGoodsPlans)
#define ENTITIES ((ENTITY_SLOT*) gm_EntitySlotTable)
#define HOME ((BUILDING_RECORD*) besitzer->home_building.p)
#define OBJECT_NAME(id) (((OBJECT_PROTOTYPE*) lpObjektePROT)[id].name_bytes)

/* ADDRESS: GOLDTL 0x00489a70 */
/* ADDRESS: GOLDDETL 0x00478940 */
/* ADDRESS: GOLDDE 0x0048a4d0 */
int ai_MeisterTrade(ENTITY_SLOT* besitzer, OBJECT_INSTANCE* anfrage)
{
	OBJECT_INSTANCE* objekt_b;
	OBJECT_INSTANCE* objekt_a;
	HE_ACTION_RECORD* handlung;
	Prod* produzent;
	int i;
	int j;
	int k;
	int n;
	int anzahl;
	int anzahl_einheiten;
	int kapazitaet;
	int menge;
	int gesendet;
	int gefunden;
	int preis;
	unsigned char type;
	float preis_faktor;
	struct {
		Msg m;
		Stock s1;
		Stock s2;
		Stock s3;
		char line[0x400];
	} v;

	/* 0x0000: general trade for special request type 0x116 */
	if (anfrage->type.u16 == 0x116) {
		return ai_MeisterTradeAllgemein((char*) besitzer, (char*) anfrage);
	}

	/* 0x002d-0x00b0: producer records holding more than a third of demand */
	for (i = 0; i < ai_ResourceRequestCount; i++) {
		if (!(PRODUCERS[i].flags & 6) && (PRODUCERS[i].flags & 8)) {
			if (PRODUCERS[i].qty28 > gm_GetStorageSlotCapacity((char*) anfrage, PRODUCERS[i].object_id) / 3) {
				if (((BUILDING_PROTOTYPE*) lpGebaeudePROT)[HOME->type.u8].category == 0x16) {
					PRODUCERS[i].sell_quantity = PRODUCERS[i].qty28 / 2;
				}
				else {
					PRODUCERS[i].sell_quantity = PRODUCERS[i].qty28;
				}
			}
		}
	}

	/* 0x00b0-0x00c0: building busy flag; the pricing pass runs once */
	if ((gm_GameTimeHour & 0xffff) % 2) {
		if (!(besitzer->f_1b4.s32 & 0x200)) {
			/* 0x00c0-0x0247: sell town stock on a good price */
			for (i = 0; i < ai_ProductionGoodsCount; i++) {
				if ((TOWN_STOCK[i].flags54 & 6) ||
					((TOWN_STOCK[i].flags54 & 8) && TOWN_STOCK[i].available_quantity <= 3)) {
					continue;
				}
				if (ENTITIES[HOME->slot_index.u16].entity_state.u8 == 6) {
					preis_faktor = hp_GetProdSellPriceFactor((char*) HOME);
					if (preis_faktor <= gm_GetSeasonPrice(TOWN_STOCK[i].object_id, gm_ActiveTownIndex) /
											eval_ObjektPreis2Credits(TOWN_STOCK[i].object_id, 100)) {
						TOWN_STOCK[i].sell_quantity = TOWN_STOCK[i].available_quantity;
						if ((char*) besitzer == ai_CurrentMeisterBuilding) {
							sprintf(
								v.line,
								"Verkauf von %li Einheiten %s, weil der Preis f\374r den Boss ok ist",
								TOWN_STOCK[i].sell_quantity,
								OBJECT_NAME(TOWN_STOCK[i].object_id)
							);
						}
					}
				}
				else {
					preis_faktor = eval_ObjektPreis2Credits(TOWN_STOCK[i].object_id, 100) /
								   gm_GetSeasonPrice(TOWN_STOCK[i].object_id, gm_ActiveTownIndex);
					if (preis_faktor < flt_1_0 && gm_RandomFloat01() * flt_1_25 + 0.25 >= preis_faktor) {
						TOWN_STOCK[i].sell_quantity = TOWN_STOCK[i].available_quantity;
						if ((char*) besitzer == ai_CurrentMeisterBuilding) {
							sprintf(
								v.line,
								"Verkauf wegen guter Gewinnspanne von %li Einheiten %s",
								TOWN_STOCK[i].sell_quantity,
								OBJECT_NAME(TOWN_STOCK[i].object_id)
							);
						}
					}
				}
			}

			/* 0x0247-0x0391: emergency sales until the budget reaches 32000 */
			if (besitzer->ai_spending_budget < 0xc80 || gm_AccumulateTyped2(&ENTITIES[HOME->slot_index.u16]) < 0x1f40) {
				anzahl_einheiten =
					MIN(besitzer->ai_spending_budget, gm_AccumulateTyped2(&ENTITIES[HOME->slot_index.u16]));
				for (i = 0; anzahl_einheiten < 0x7d00 && i < ai_ProductionGoodsCount; i++) {
					if (!(TOWN_STOCK[i].flags54 & 6)) {
						preis = (int) gm_GetSeasonPrice(TOWN_STOCK[i].object_id, gm_ActiveTownIndex);
						j = MAX(0x7d00 / preis, 1);
						TOWN_STOCK[i].sell_quantity = MIN(j, TOWN_STOCK[i].available_quantity);
						anzahl_einheiten += j * preis;
						if ((char*) besitzer == ai_CurrentMeisterBuilding) {
							sprintf(
								v.line,
								"Notverkauf von %li Einheiten %s",
								TOWN_STOCK[i].sell_quantity,
								OBJECT_NAME(TOWN_STOCK[i].object_id)
							);
						}
					}
				}
			}

			/* 0x0391-0x0436: sell a quarter of an overfull store */
			for (i = 0; i < ai_ProductionGoodsCount; i++) {
				if (!(TOWN_STOCK[i].flags54 & 6)) {
					if (TOWN_STOCK[i].available_quantity >
						gm_GetStorageSlotCapacity((char*) anfrage, TOWN_STOCK[i].object_id) * 3 / 4) {
						TOWN_STOCK[i].sell_quantity = MAX(TOWN_STOCK[i].available_quantity / 4, 5);
						TOWN_STOCK[i].sell_quantity =
							MIN(TOWN_STOCK[i].sell_quantity, TOWN_STOCK[i].available_quantity);
						if ((char*) besitzer == ai_CurrentMeisterBuilding) {
							sprintf(
								v.line,
								"Notverkauf von %li Einheiten %s wegen \374berf\374lltem Lager",
								TOWN_STOCK[i].sell_quantity,
								OBJECT_NAME(TOWN_STOCK[i].object_id)
							);
						}
					}
				}
			}
		}
		besitzer->f_1b4.s32 |= 0x200;
	}
	else {
		besitzer->f_1b4.s32 &= ~0x200;
	}

	/* 0x0450: collect the own stock lanes */
	gm_CollectBuildingStock((char*) HOME, &v.s1, 1);
	gm_CollectBuildingStock((char*) HOME, &v.s3, 0);

	/* 0x0498-0x0503: mark the store slots of requested goods */
	for (i = 0; i < ai_ResourceRequestCount; i++) {
		if (PRODUCERS[i].flags & 6) {
			objekt_b = gm_QueryEntities(anfrage->children, 1, 0, PRODUCERS[i].object_id);
			if (objekt_b) {
				anzahl_einheiten = 4;
				if (objekt_b->f_1c.s32 != 4) {
					cm_BeginPacketFieldDelta((char*) objekt_b, objekt_b->entity_id.s32);
					cm_AppendPacketFieldDelta(
						4,
						1,
						(char*) &objekt_b->f_1c - cm_PacketDeltaBase,
						(char*) &anzahl_einheiten
					);
					cm_RequestChangeAttribute();
				}
			}
		}
	}

	/* 0x0503-0x05ac: clear the marks of produced goods */
	type = ((BUILDING_PROTOTYPE*) lpGebaeudePROT)[HOME->type.u8].category;
	if (type == 0xd || type == 0xb || type == 0xc) {
		for (i = 0; i < ai_ProductionGoodsCount; i++) {
			if (!(TOWN_STOCK[i].flags54 & 6)) {
				objekt_b = gm_QueryEntities(anfrage->children, 1, 0, TOWN_STOCK[i].object_id);
				if (objekt_b) {
					if (objekt_b->f_1c.s32) {
						anzahl_einheiten = 0;
						cm_BeginPacketFieldDelta((char*) objekt_b, objekt_b->entity_id.s32);
						cm_AppendPacketFieldDelta(
							4,
							1,
							(char*) &objekt_b->f_1c - cm_PacketDeltaBase,
							(char*) &anzahl_einheiten
						);
						cm_RequestChangeAttribute();
					}
				}
			}
		}
	}

	/* 0x05ac: every cart of the building */
	for (objekt_b = gm_QueryEntities(HOME->object_list_head.s32, 3, 6, 4, 0x1d, 3, HOME->slot_index.u16); objekt_b;
		 objekt_b = (OBJECT_INSTANCE*) gm_NextEntityQueryMatch()) {
		if (objekt_b->f_1c.s32 == HOME->entity_id.s32) {
			if (objekt_b->f_12.u8 < 0x21) {
				/* 0x0602-0x06b5: repair the cart */
				memset(&v.m, 0, sizeof(v.m));
				v.m.type = 0x10;
				v.m.state = ENTITIES[HOME->slot_index.u16].entity_id.s32;
				v.m.f0c = HOME->entity_id.s32;
				v.m.flag2 = 1;
				v.m.p28 = gm_GameTime;
				v.m.p2c = gm_GameTimeHour;
				v.m.p30 = gm_GameTimeSliceDword;
				v.m.p34 = gm_GameTimeTailWord;
				gm_AddTime(&v.m.p28, 0, 0, 0xa);
				v.m.f58 = objekt_b->entity_id.s32;
				v.m.slots[0] = 5;
				*(int*) ((char*) &v.m + 0x84) = 0;
				v.m.f5c = 0x64 - objekt_b->f_12.u8;
				cm_SendCopyEntityData((int) &v.m);
				continue;
			}

			/* 0x06b5-0x06e4: is the cart already in use? */
			handlung = he_StartHandlungSearch(2, 0, 0xb, 3, HOME->entity_id.s32);
			while (handlung && handlung->f_ac.s32 != objekt_b->entity_id.s32) {
				handlung = he_fn_Handlung();
			}
			if (!handlung) {
				/* 0x06e4-0x0780: prepare the cart stock and message */
				anzahl = 0;
				n = 0;
				memset(&v.m, 0, sizeof(v.m));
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
				if (!objekt_a) {
					objekt_a = gm_QueryEntities(objekt_b->children, 1, 0, 0x1dd);
				}

				/* 0x0780-0x0dcf: unload every cart position */
				gesendet = 0;
				for (i = 0; i < v.s2.cap; i++) {
					if (v.s2.ids[i]) {
						sprintf(
							v.line,
							"ai_MeisterTrade(): Von Auto in \"%s\" %li Einheiten %s entladen",
							&HOME->name_first_byte,
							v.s2.vals[i],
							OBJECT_NAME(v.s2.ids[i])
						);
						produzent = 0;
						for (j = 0; !produzent && j < 128; j++) {
							if (PRODUCERS[j].object_id == v.s2.ids[i]) {
								produzent = &PRODUCERS[j];
							}
						}
						if (produzent && (produzent->flags & 2)) {
							gefunden = 0;
							for (j = 0; !gefunden && j < v.s1.cap; j++) {
								if (v.s1.ids[j] == v.s2.ids[i]) {
									sprintf(
										v.line,
										"ai_MeisterTrade(): %s ist in \"%s\" schon vorhanden",
										OBJECT_NAME(v.s2.ids[i]),
										&HOME->name_first_byte
									);
									menge = MIN(v.s2.vals[i], v.s1.caps[j] - v.s1.vals[j]);
									if (menge) {
										sprintf(
											v.line,
											"cm_RequestSellObjekt(%i, %i, %i, %i, %i, %i)",
											anfrage->entity_id.s32,
											objekt_a->entity_id.s32,
											v.s2.ids[i],
											menge,
											gm_ActiveTownIndex,
											0
										);
										cm_SendSellObjekt(
											anfrage->entity_id.s32,
											objekt_a->entity_id.s32,
											v.s2.ids[i],
											menge,
											gm_ActiveTownIndex,
											0
										);
									}
									v.s2.vals[i] -= menge;
									if (!v.s2.vals[i]) {
										v.s2.ids[i] = 0;
									}
									v.s1.vals[j] += menge;
									gefunden = 1;
								}
							}
							for (j = 0; !gefunden && j < v.s1.cap; j++) {
								if (!v.s1.ids[j]) {
									sprintf(
										v.line,
										"ai_MeisterTrade(): \"%s\" hat leeren Slot f\374r %s",
										&HOME->name_first_byte,
										OBJECT_NAME(v.s2.ids[i])
									);
									menge = gm_GetStorageSlotCapacity((char*) anfrage, v.s2.ids[i]);
									menge = MIN(v.s2.vals[i], menge);
									sprintf(
										v.line,
										"cm_RequestSellObjekt(%i, %i, %i, %i, %i, %i)",
										anfrage->entity_id.s32,
										objekt_a->entity_id.s32,
										v.s2.ids[i],
										menge,
										gm_ActiveTownIndex,
										0
									);
									cm_SendSellObjekt(
										anfrage->entity_id.s32,
										objekt_a->entity_id.s32,
										v.s2.ids[i],
										menge,
										gm_ActiveTownIndex,
										0
									);
									v.s2.vals[i] -= menge;
									if (!v.s2.vals[i]) {
										v.s2.ids[i] = 0;
									}
									v.s1.ids[j] = v.s2.ids[i];
									v.s1.vals[j] += menge;
									gefunden = 1;
								}
							}
							/* 0x0a61-0x0cab: free a slot with a fake sale out of the store */
							for (j = 0; !gefunden && j < v.s1.cap; j++) {
								for (k = 0; !gefunden && k < 128; k++) {
									if (PRODUCERS[k].object_id == v.s1.ids[j]) {
										if (!(PRODUCERS[k].flags & 2) || PRODUCERS[k].f30 > produzent->f30) {
											sprintf(
												v.line,
												"ai_MeisterTrade(): Fake-Verkauf aus Lager in \"%s\" von %li Einheiten "
												"%s",
												&HOME->name_first_byte,
												v.s1.vals[j],
												OBJECT_NAME(v.s1.ids[j])
											);
											preis = (int) gm_GetSeasonPrice(v.s1.ids[j], gm_ActiveTownIndex);
											sprintf(
												v.line,
												"cm_RequestSellObjekt(%i, %i, %i, %i, %i, %i)",
												-1,
												anfrage->entity_id.s32,
												v.s1.ids[j],
												v.s1.vals[j],
												gm_ActiveTownIndex,
												(double) preis
											);
											cm_SendSellObjekt(
												-1,
												anfrage->entity_id.s32,
												v.s1.ids[j],
												v.s1.vals[j],
												gm_ActiveTownIndex,
												(int) gm_GetSeasonPrice(v.s1.ids[j], gm_ActiveTownIndex)
											);
											besitzer->ai_spending_budget +=
												gm_GetSeasonPrice(v.s1.ids[j], gm_ActiveTownIndex);
											v.s1.ids[j] = 0;
											v.s1.vals[j] = 0;
											menge = gm_GetStorageSlotCapacity((char*) anfrage, v.s2.ids[i]);
											menge = MIN(v.s2.vals[i], menge);
											sprintf(
												v.line,
												"cm_RequestSellObjekt(%i, %i, %i, %i, %i, %i)",
												anfrage->entity_id.s32,
												objekt_a->entity_id.s32,
												v.s2.ids[i],
												menge,
												gm_ActiveTownIndex,
												0
											);
											cm_SendSellObjekt(
												anfrage->entity_id.s32,
												objekt_a->entity_id.s32,
												v.s2.ids[i],
												menge,
												gm_ActiveTownIndex,
												0
											);
											v.s2.vals[i] -= menge;
											if (!v.s2.vals[i]) {
												v.s2.ids[i] = 0;
											}
											v.s1.ids[j] = v.s2.ids[i];
											v.s1.vals[j] += menge;
											gefunden = 1;
										}
									}
								}
							}
						}
						/* 0x0cab-0x0dcf: fake sale of what is left on the cart */
						if (v.s2.vals[i]) {
							sprintf(
								v.line,
								"ai_MeisterTrade(): Fake-Verkauf aus Auto in \"%s\" von %li Einheiten %s",
								&HOME->name_first_byte,
								v.s2.vals[i],
								OBJECT_NAME(v.s2.ids[i])
							);
							preis = (int) gm_GetSeasonPrice(v.s2.ids[i], gm_ActiveTownIndex);
							sprintf(
								v.line,
								"cm_RequestSellObjekt(%i, %i, %i, %i, %i, %i)",
								-1,
								objekt_a->entity_id.s32,
								v.s2.ids[i],
								v.s2.vals[i],
								gm_ActiveTownIndex,
								(double) preis
							);
							cm_SendSellObjekt(
								-1,
								objekt_a->entity_id.s32,
								v.s2.ids[i],
								v.s2.vals[i],
								gm_ActiveTownIndex,
								(int) gm_GetSeasonPrice(v.s2.ids[i], gm_ActiveTownIndex)
							);
							besitzer->ai_spending_budget += gm_GetSeasonPrice(v.s2.ids[i], gm_ActiveTownIndex);
							v.s2.ids[i] = 0;
							v.s2.vals[i] = 0;
						}
					}
				}

				/* 0x0dcf-0x0ffe: load stored goods the building neither makes nor needs */
				for (i = 0; anzahl < 3 && i < v.s1.cap; i++) {
					if (v.s1.ids[i]) {
						gefunden = 0;
						for (j = 0; !gefunden && j < ai_ProductionGoodsCount; j++) {
							if (v.s1.ids[i] == TOWN_STOCK[j].object_id) {
								gefunden = 1;
							}
						}
						for (j = 0; !gefunden && j < ai_ResourceRequestCount; j++) {
							if (v.s1.ids[i] == PRODUCERS[j].object_id) {
								gefunden = 1;
							}
						}
						if (!gefunden) {
							kapazitaet = gm_GetStorageSlotCapacity((char*) objekt_a, v.s1.ids[i]);
							for (j = 0; v.s1.vals[i] && j < v.s2.cap; j++) {
								if (!v.s2.ids[j] || v.s2.ids[j] == v.s1.ids[i]) {
									anzahl_einheiten = MIN(kapazitaet, v.s1.vals[i]);
									sprintf(
										v.line,
										"cm_RequestSellObjekt(%i, %i, %i, %i, %i, %i)",
										objekt_a->entity_id.s32,
										anfrage->entity_id.s32,
										v.s1.ids[i],
										anzahl_einheiten,
										gm_ActiveTownIndex,
										0
									);
									cm_SendSellObjekt(
										objekt_a->entity_id.s32,
										anfrage->entity_id.s32,
										v.s1.ids[i],
										anzahl_einheiten,
										gm_ActiveTownIndex,
										0
									);
									v.m.ids[anzahl] = v.s1.ids[i];
									v.m.slots[anzahl] = *(int*) (gm_MarketEntity + 1);
									anzahl++;
									v.s1.vals[i] -= anzahl_einheiten;
									gesendet = 1;
									v.s2.ids[j] = v.s1.ids[i];
								}
							}
							if (!v.s1.vals[i]) {
								cm_RequestClearLagerslot(anfrage->entity_id.s32, v.s1.ids[i]);
								v.s1.ids[i] = 0;
							}
						}
					}
				}
				/* 0x0ffe-0x1229: the same for the second stock */
				for (i = 0; anzahl < 3 && i < v.s3.cap; i++) {
					if (v.s3.ids[i]) {
						gefunden = 0;
						for (j = 0; !gefunden && j < ai_ProductionGoodsCount; j++) {
							if (v.s3.ids[i] == TOWN_STOCK[j].object_id) {
								gefunden = 1;
							}
						}
						for (j = 0; !gefunden && j < ai_ResourceRequestCount; j++) {
							if (v.s3.ids[i] == PRODUCERS[j].object_id) {
								gefunden = 1;
							}
						}
						if (!gefunden) {
							kapazitaet = gm_GetStorageSlotCapacity((char*) objekt_a, v.s3.ids[i]);
							for (j = 0; v.s3.vals[i] && j < v.s2.cap; j++) {
								if (!v.s2.ids[j] || v.s2.ids[j] == v.s3.ids[i]) {
									anzahl_einheiten = MIN(kapazitaet, v.s3.vals[i]);
									sprintf(
										v.line,
										"cm_RequestSellObjekt(%i, %i, %i, %i, %i, %i)",
										objekt_a->entity_id.s32,
										anfrage->entity_id.s32,
										v.s3.ids[i],
										anzahl_einheiten,
										gm_ActiveTownIndex,
										0
									);
									cm_SendSellObjekt(
										objekt_a->entity_id.s32,
										anfrage->entity_id.s32,
										v.s3.ids[i],
										anzahl_einheiten,
										gm_ActiveTownIndex,
										0
									);
									v.m.ids[anzahl] = v.s3.ids[i];
									v.m.slots[anzahl] = *(int*) (gm_MarketEntity + 1);
									anzahl++;
									v.s3.vals[i] -= anzahl_einheiten;
									gesendet = 1;
									v.s2.ids[j] = v.s3.ids[i];
								}
							}
							if (!v.s3.vals[i]) {
								cm_RequestClearLagerslot(anfrage->entity_id.s32, v.s3.ids[i]);
								v.s3.ids[i] = 0;
							}
						}
					}
				}

				/* 0x1229-0x1377: load the produced goods chosen above */
				for (i = 0; anzahl < 3 && i < ai_ProductionGoodsCount; i++) {
					if (TOWN_STOCK[i].sell_quantity) {
						kapazitaet = gm_GetStorageSlotCapacity((char*) objekt_a, TOWN_STOCK[i].object_id);
						for (j = 0; TOWN_STOCK[i].sell_quantity && j < v.s2.cap; j++) {
							if (!v.s2.ids[j] || v.s2.ids[j] == TOWN_STOCK[i].object_id) {
								anzahl_einheiten = MIN(kapazitaet, TOWN_STOCK[i].sell_quantity);
								sprintf(
									v.line,
									"cm_RequestSellObjekt(%i, %i, %i, %i, %i, %i)",
									objekt_a->entity_id.s32,
									anfrage->entity_id.s32,
									TOWN_STOCK[i].object_id,
									anzahl_einheiten,
									gm_ActiveTownIndex,
									0
								);
								cm_SendSellObjekt(
									objekt_a->entity_id.s32,
									anfrage->entity_id.s32,
									TOWN_STOCK[i].object_id,
									anzahl_einheiten,
									gm_ActiveTownIndex,
									0
								);
								v.m.ids[anzahl] = TOWN_STOCK[i].object_id;
								v.m.slots[anzahl] = *(int*) (gm_MarketEntity + 1);
								anzahl++;
								TOWN_STOCK[i].sell_quantity -= anzahl_einheiten;
								gesendet = 1;
								v.s2.ids[j] = TOWN_STOCK[i].object_id;
							}
						}
					}
				}
				/* 0x1377-0x1590: load the requested goods chosen above */
				for (i = 0; anzahl < 3 && i < ai_ResourceRequestCount; i++) {
					if (PRODUCERS[i].sell_quantity) {
						if (!gm_FindCityItemHolder(PRODUCERS[i].object_id)) {
							sprintf(
								v.line,
								"ai_MeisterTrade(): Fake-Verkauf in \"%s\" von %li Einheiten %s, weil kein Marktlager",
								&HOME->name_first_byte,
								PRODUCERS[i].sell_quantity,
								OBJECT_NAME(PRODUCERS[i].object_id)
							);
							sprintf(
								v.line,
								"cm_RequestSellObjekt(%i, %i, %i, %i, %i, %i)",
								-1,
								anfrage->entity_id.s32,
								PRODUCERS[i].object_id,
								PRODUCERS[i].sell_quantity,
								gm_ActiveTownIndex,
								(int) gm_GetSeasonPrice(PRODUCERS[i].object_id, gm_ActiveTownIndex)
							);
							cm_SendSellObjekt(
								-1,
								anfrage->entity_id.s32,
								PRODUCERS[i].object_id,
								PRODUCERS[i].sell_quantity,
								gm_ActiveTownIndex,
								(int) gm_GetSeasonPrice(PRODUCERS[i].object_id, gm_ActiveTownIndex)
							);
							PRODUCERS[i].sell_quantity = 0;
						}
						else {
							kapazitaet = gm_GetStorageSlotCapacity((char*) objekt_a, PRODUCERS[i].object_id);
							for (j = 0; PRODUCERS[i].sell_quantity && j < v.s2.cap; j++) {
								if (!v.s2.ids[j] || v.s2.ids[j] == PRODUCERS[i].object_id) {
									anzahl_einheiten = MIN(kapazitaet, PRODUCERS[i].sell_quantity);
									sprintf(
										v.line,
										"cm_RequestSellObjekt(%i, %i, %i, %i, %i, %i)",
										objekt_a->entity_id.s32,
										anfrage->entity_id.s32,
										PRODUCERS[i].object_id,
										anzahl_einheiten,
										gm_ActiveTownIndex,
										0
									);
									cm_SendSellObjekt(
										objekt_a->entity_id.s32,
										anfrage->entity_id.s32,
										PRODUCERS[i].object_id,
										anzahl_einheiten,
										gm_ActiveTownIndex,
										0
									);
									v.m.ids[anzahl] = PRODUCERS[i].object_id;
									v.m.slots[anzahl] = *(int*) (gm_MarketEntity + 1);
									anzahl++;
									PRODUCERS[i].sell_quantity -= anzahl_einheiten;
									gesendet = 1;
									v.s2.ids[j] = PRODUCERS[i].object_id;
								}
							}
						}
					}
				}

				/* 0x1590-0x15fd: order the missing goods */
				for (i = 0; n < 3 && i < ai_ResourceRequestCount; i++) {
					if (PRODUCERS[i].f14) {
						kapazitaet = gm_GetStorageSlotCapacity((char*) objekt_a, PRODUCERS[i].object_id);
						if (PRODUCERS[i].f08) {
							v.m.ids[3 + n] = PRODUCERS[i].object_id;
							v.m.slots[3 + n] = *(int*) (PRODUCERS[i].f08 + 1);
							v.m.f88[n] = MIN(kapazitaet, PRODUCERS[i].f14);
							n++;
							PRODUCERS[i].f14 = 0;
							gesendet = 1;
						}
					}
				}

				/* 0x15fd-0x1755: log and send the request */
				if (gesendet) {
					if ((char*) besitzer == ai_CurrentMeisterBuilding) {
						for (i = 0; i < 3; i++) {
							if (v.m.ids[i]) {
								sprintf(v.line, "Verkauf von %s", OBJECT_NAME(v.m.ids[i]));
							}
						}
						for (i = 0; i < 3; i++) {
							if (v.m.ids[3 + i]) {
								sprintf(
									v.line,
									"Einkauf von %li Einheiten %s",
									v.m.f88[i],
									OBJECT_NAME(v.m.ids[3 + i])
								);
							}
						}
					}
					n = v.m.slots[0];
					if (n == -1) {
						n = v.m.slots[3];
					}
					v.m.type = 0xb;
					v.m.state = ENTITIES[HOME->slot_index.u16].entity_id.s32;
					v.m.f0c = HOME->entity_id.s32;
					v.m.p28 = gm_GameTime;
					v.m.p2c = gm_GameTimeHour;
					v.m.p30 = gm_GameTimeSliceDword;
					v.m.p34 = gm_GameTimeTailWord;
					v.m.flag2 = 1;
					v.m.f58 = objekt_b->entity_id.s32;
					v.m.f5c = n;
					v.m.f60 = besitzer->entity_id.s32;
					if (!ai_MeisterTradeAbortFlag) {
						cm_SendCopyEntityData((int) &v.m);
						ai_DispatchedTradeCount++;
					}
				}
			}
		}

		/* 0x1755-0x1788: put the nested query back on this cart */
		if (gm_QueryEntities(HOME->object_list_head.s32, 3, 6, 4, 0x1d, 3, HOME->slot_index.u16) != objekt_b) {
			while ((OBJECT_INSTANCE*) gm_NextEntityQueryMatch() != objekt_b) {
				;
			}
		}
	}
	return 1;
}
