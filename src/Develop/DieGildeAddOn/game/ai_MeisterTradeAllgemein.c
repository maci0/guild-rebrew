/*
 * General master trade decisions: the master walks the producer records and
 * the town stock, prices the goods, fills a request message and sends it.
 *
 * Entire native body 0x48b220-0x48c5a0 transcribed (1446 instructions,
 * frame 0x694). Block boundaries in comments are offsets into that range.
 */

#include "Develop/DieGildeAddOn/game/building_record.h"
#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/DieGildeAddOn/game/object_instance.h"

#include <stdio.h>
#include <string.h>
extern char str_Verkauf_wegen_guter_Gewinnspanne_von_li_Einheite[54];
extern char str_Notverkauf_von_li_Einheiten_s[32];
extern char str_Notverkauf_von_li_Einheiten_s_wegen_ueberfuellte[56];
extern char str_ai_MeisterTradeAllgemein_Von_Auto_in_s_li_Einhei[71];
extern char str_ai_MeisterTradeAllgemein_s_ist_in_s_schon_vorhan[59];
extern char str_ai_MeisterTradeAllgemein_s_hat_leeren_Slot_fuer[56];
extern char str_ai_MeisterTradeAllgemein_Fake_Verkauf_aus_Lager[80];
extern char str_ai_MeisterTradeAllgemein_Fake_Verkauf_aus_Auto_i[79];
extern char str_ai_MeisterTrade_Fake_Verkauf_in_s_von_li_Einheit[83];
extern char str_Verkauf_von_s[15];
extern char str_Einkauf_von_li_Einheiten_s[29];
extern int ai_ResourceRequestCount;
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
	int f5c;
	int f60;               /* +0x60 */
	int slots[6];          /* +0x64 */
	unsigned short ids[6]; /* +0x7c */
	int f88[4];            /* +0x88 */
	char pad98[0x9d - 0x98];
	unsigned char skip; /* +0x9d */
	char pad9e[0xf8 - 0x9e];
} Msg; /* 0xf8 */

typedef struct { /* producer record, 0x40 bytes */
	int id;      /* +0x00 */
	int f04;
	int f08; /* +0x08 */
	int f0c;
	int f10;
	int f14;   /* +0x14 */
	int qty18; /* +0x18 */
	int f1c;
	int f20;
	int f24;
	int qty28; /* +0x28 */
	int f2c;
	int f30; /* +0x30 */
	int f34;
	int f38;
	int flags; /* +0x3c */
} Prod;

typedef struct { /* town record, 0x58 bytes */
	int id;      /* +0x00 */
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
	int f38;   /* +0x38 */
	int qty3c; /* +0x3c */
	int f40;   /* +0x40 */
	int qty44; /* +0x44 */
	int f48;
	int f4c;
	int f50;
	int flags54; /* +0x54 */
} Town;

extern unsigned char gm_ActiveTownIndex;
extern char* gm_MarketEntity;
extern int gm_GameTime;
extern int gm_GameTimeHour;
extern char* lpObjektePROT;
extern int gm_GameTimeSliceDword;
extern short gm_GameTimeTailWord;
extern int ai_DispatchedTradeCount;
extern float flt_1_0;
extern float flt_1_25;

double gm_RandomFloat01(void);
int ai_GetMaxActiveTradeActions(void);
int he_CountActiveTradeActions(void);
int cm_SendSellObjekt(int, int, int, int, int, int);
int cm_RequestClearLagerslot(int, int);
int cm_SendCopyEntityData(void*);
int gm_AddTime(void*, int, int, int);
char* gm_QueryEntities(int, int, int, ...);
char* gm_NextEntityQueryMatch(void);
int gm_FindCityItemHolder(int);
float eval_ObjektPreis2Credits(int, int);
float gm_GetSeasonPrice(int, unsigned char);
int gm_CollectBuildingStock(char*, void*, int);
int gm_AccumulateTyped2(void*);
int gm_CalcEntityInventoryStats(char*, Stats*);
int gm_GetStorageSlotCapacity(void*, int);
char* he_fn_Handlung(void);
char* he_StartHandlungSearch(int, int, int, int, int);

#if defined(REBREW_GOLDDETL) /* German twin GOLDDETL 0x47a0f0: addresses read from its body (D18) */
#define ADDR_100B0FC 0xfb2c3c
#define PRODUCTION_GOODS_COUNT_ADDR 0xfb2bec
#define ADDR_100B0C0 0xfb2c00
#define ADDR_67E358 0x6289a8
#elif defined(REBREW_GOLD)
#define ADDR_100B0FC 0xf86a7c
#define PRODUCTION_GOODS_COUNT_ADDR 0xf86a2c
#define ADDR_100B0C0 0xf86a40
#define ADDR_67E358 0x5ff6f0
#else
#define ADDR_100B0FC 0x100b0fc
#define PRODUCTION_GOODS_COUNT_ADDR 0x100b0ac
#define ADDR_100B0C0 0x100b0c0
#define ADDR_67E358 0x67e358
#endif
#if defined(REBREW_GOLD)
#define TOWN_STOCK_TABLE_BASE 0xf88a40
#elif defined(REBREW_GOLDDETL)
#define TOWN_STOCK_TABLE_BASE 0xfb4c00
#else
#define TOWN_STOCK_TABLE_BASE 0x100d0c0
#endif
#if defined(REBREW_GOLDDETL)
#define TRADE_MARKET 0xfb6288
#define TRADE_ENTITIES 0x79cd40
#define TRADE_PRODUCER_END 0xfb4c3c
#define TRADE_QUANTITY 0xfb2c14
#define TRADE_COUNT 0xfb2be4
#elif defined(REBREW_GOLD)
#define TRADE_MARKET 0xf8a0c8
#define TRADE_ENTITIES 0x770b80
#define TRADE_PRODUCER_END 0xf88a7c
#define TRADE_QUANTITY 0xf86a54
#define TRADE_COUNT 0xf86a24
#else
#define TRADE_MARKET 0x100e748
#define TRADE_ENTITIES 0x7f4ca0
#define TRADE_PRODUCER_END 0x100d0fc
#define TRADE_QUANTITY 0x100b0d4
#define TRADE_COUNT 0x100b0a4
#endif
/* ADDRESS: GOLDTL 0x0048b220 */
/* ADDRESS: GOLDDETL 0x0047a0f0 */
int ai_MeisterTradeAllgemein(ENTITY_SLOT* o, char* bld)
{
	int j;
	int i;
	float fr;
	OBJECT_INSTANCE* q;
	int* p;
	int cnt;
	volatile int acc;
	OBJECT_INSTANCE* r;
	Prod* pr;
	int price;
	int tmp;
	int found;
	unsigned short* ip;
	int n;
	struct {
		Msg m;
		int nslot[2];
		int a1[16];
		unsigned short ids[16];
		int a2[20];
		Stats st;
		char line[0x400];
	} v;

	/* 0x000-0x06e: producer records holding more than a third of demand */
	{
		Prod* w = (Prod*) ADDR_100B0C0;

		for (i = 0; i < ai_ResourceRequestCount; i++, w = (Prod*) ((char*) w + 0x40)) {
			if ((w->flags & 6) != 0) {
				continue;
			}
			if ((w->flags & 8) == 0) {
				continue;
			}
			tmp = w->qty28;
			if (tmp > gm_GetStorageSlotCapacity(bld, w->id) / 3) {
				w->qty18 = tmp;
			}
		}
	}

	/* 0x06f-0x0a0: own building busy flag */
	if ((gm_GameTimeHour & 0xffff) % 2) {
		if ((o->f_1b4.s32 & 0x200) == 0) {
			/* 0x0a0-0x198: town stock, selling on a good margin */
			{
				Town* w = (Town*) TOWN_STOCK_TABLE_BASE;

				for (i = 0; i < *(int*) PRODUCTION_GOODS_COUNT_ADDR; i++, w = (Town*) ((char*) w + 0x58)) {
					if ((w->flags54 & 6) != 0) {
						continue;
					}
					if ((w->flags54 & 8) != 0 && w->qty3c <= gm_GetStorageSlotCapacity(bld, w->id) / 3) {
						continue;
					}
					if ((fr = eval_ObjektPreis2Credits(w->id, 100) / gm_GetSeasonPrice(w->id, gm_ActiveTownIndex)) <
							flt_1_0 &&
						fr <= gm_RandomFloat01() * flt_1_25) {
						w->qty44 = w->qty3c;
						if (((char*) o) == *(char**) TRADE_MARKET) {
							sprintf(
								v.line,
								str_Verkauf_wegen_guter_Gewinnspanne_von_li_Einheite,
								w->qty44,
								lpObjektePROT + w->id * 0x40 + w->id + 1
							);
						}
					}
				}
			}

			/* 0x198-0x2a5: market stock of the own slot */
			{
				if (o->ai_spending_budget >= 0xc80) {
					if (gm_AccumulateTyped2(
							(char*) TRADE_ENTITIES + ((BUILDING_RECORD*) o->home_building.p)->slot_index.u16 * 0x21c
						) >= 0x1f40) {
						goto clear_stack;
					}
				}
				acc = o->ai_spending_budget < gm_AccumulateTyped2(
												  (char*) TRADE_ENTITIES +
												  ((BUILDING_RECORD*) o->home_building.p)->slot_index.u16 * 0x21c
											  )
						  ? o->ai_spending_budget
						  : gm_AccumulateTyped2(
								(char*) TRADE_ENTITIES + ((BUILDING_RECORD*) o->home_building.p)->slot_index.u16 * 0x21c
							);
				if (acc >= 0x7d00) {
					goto clear_stack;
				}
				i = 0;
				/* 0x2a5-0x334: fill the market up to 32000 */
				{
					Town* w = (Town*) TOWN_STOCK_TABLE_BASE;

					do {
						if (i >= *(int*) PRODUCTION_GOODS_COUNT_ADDR) {
							break;
						}
						if ((w->flags54 & 6) != 0) {
							goto m_next;
						}
						price = gm_GetSeasonPrice(w->id, gm_ActiveTownIndex);
						tmp = 0x7d00 / price;
						if (tmp <= 0) {
							tmp = 1;
						}
						w->qty44 = w->qty3c;
						if (tmp < w->qty44) {
							w->qty44 = tmp;
						}
						acc += tmp * price;
						if (((char*) o) == *(char**) TRADE_MARKET) {
							sprintf(
								v.line,
								str_Notverkauf_von_li_Einheiten_s,
								w->qty44,
								lpObjektePROT + w->id * 0x40 + w->id + 1
							);
						}
					m_next:
						i++;
						w++;
					} while (acc < 0x7d00);
				}
			}

		clear_stack:
			/* 0x334-0x3a7: dump full town stock */
			{
				Town* w = (Town*) TOWN_STOCK_TABLE_BASE;

				for (i = 0; i < *(int*) PRODUCTION_GOODS_COUNT_ADDR; i++, w++) {
					if ((w->flags54 & 6) != 0) {
						continue;
					}
					price = w->qty3c;
					if (price <= gm_GetStorageSlotCapacity(bld, w->id) * 3 / 4) {
						continue;
					}
					tmp = price / 4;
					if (tmp < 5) {
						tmp = 5;
					}
					w->qty44 = tmp;
					if (tmp < price) {
						price = tmp;
					}
					w->qty44 = price;
					if (((char*) o) == *(char**) TRADE_MARKET) {
						sprintf(
							v.line,
							str_Notverkauf_von_li_Einheiten_s_wegen_ueberfuellte,
							price,
							lpObjektePROT + w->id * 0x40 + w->id + 1
						);
					}
				}
			}
		}
		o->f_1b4.s32 |= 0x200;
	}
	else {
		o->f_1b4.s32 &= ~0x200;
	}

	/* 0x3a7-0x572: request loop */
	{
		gm_CollectBuildingStock(o->home_building.p, v.nslot, 0);
		r = (OBJECT_INSTANCE*) gm_QueryEntities(
			((BUILDING_RECORD*) o->home_building.p)->object_list_head.s32,
			3,
			6,
			4,
			0x1d,
			3,
			((BUILDING_RECORD*) o->home_building.p)->slot_index.u16
		);
	}
	if (r == 0) {
		return 1;
	}
	do {
	next_request:
		if (r->f_1c.s32 != *(int*) (o->home_building.p + 1)) {
			goto Tail;
		}
		if (r->f_12.u8 < 0x21) {
			/* 0x3bd-0x572: unload the cart */
			memset(&v.m, 0, sizeof(v.m));
			v.m.type = 0x10;
			v.m.state = *(int*) (TRADE_ENTITIES + ((BUILDING_RECORD*) o->home_building.p)->slot_index.u16 * 0x21c + 4);
			v.m.f0c = ((BUILDING_RECORD*) o->home_building.p)->entity_id.s32;
			v.m.p28 = gm_GameTime;
			v.m.p2c = gm_GameTimeHour;
			v.m.p30 = gm_GameTimeSliceDword;
			v.m.p34 = gm_GameTimeTailWord;
			v.m.flag2 = 1;
			gm_AddTime(&v.m.p28, 0, 0, 0xa);
			v.m.f58 = r->entity_id.s32;
			v.m.slots[0] = 5;
			*(int*) ((char*) &v.m + 0x84) = 0;
			v.m.f5c = 0x64 - r->f_12.u8;
			cm_SendCopyEntityData(&v.m);
			goto advance;
		}
		/* 0x572-0x5f0: is the cart already unloaded? */
		{
			char* x = he_StartHandlungSearch(2, 0, 0xb, 3, *(int*) (o->home_building.p + 1));

			while (x != 0 && *(int*) (x + 0xac) != r->entity_id.s32) {
				x = he_fn_Handlung();
			}
			if (x != 0) {
				goto Tail;
			}
		}
		/* 0x572-0x975: collect the cart's stock */
		memset(&v.m, 0, sizeof(v.m));
		cnt = 0;
		acc = 0;
		n = 0;
		if (he_CountActiveTradeActions() > ai_GetMaxActiveTradeActions()) {
			v.m.skip = 1;
		}
		for (i = 0; i < 3; i++) {
			v.m.ids[i] = 0;
			v.m.slots[i] = -1;
			v.m.ids[3 + i] = 0;
			v.m.slots[3 + i] = -1;
		}
		gm_CalcEntityInventoryStats((char*) r, &v.st);
		q = (OBJECT_INSTANCE*) gm_QueryEntities(r->children, 1, 0, 0x1dd);
		i = 0;
		if (v.st.slot_limit <= 0) {
			goto after_auto;
		}
		/* 0x5f0-0x975: unload every cart position */
		ip = v.st.goods_ids;
		p = v.st.quantities;
		do {
			if (*ip == 0) {
				goto next_slot;
			}
			sprintf(
				v.line,
				str_ai_MeisterTradeAllgemein_Von_Auto_in_s_li_Einhei,
				o->home_building.p + 5,
				*p,
				lpObjektePROT + *ip * 0x40 + *ip + 1
			);

			pr = 0;
			{
				Prod* w = (Prod*) ADDR_100B0C0;

				for (; pr == 0 && (int) (char*) w < (int) (char*) TRADE_PRODUCER_END; w = (Prod*) ((char*) w + 0x40)) {
					if (w->id == (int) *ip) {
						pr = w;
					}
				}
			}
			if (pr == 0) {
				goto fake_auto;
			}
			if ((*(unsigned char*) ((char*) pr + 0x3c) & 2) == 0) {
				goto fake_auto;
			}

			found = 0;
			j = 0;
			/* 0x975-0x7a: amount already routed to this id */
			for (; !found && j < v.nslot[0]; j++) {
				if (v.ids[j] != *ip) {
					continue;
				}
				sprintf(
					v.line,
					str_ai_MeisterTradeAllgemein_s_ist_in_s_schon_vorhan,
					lpObjektePROT + *ip * 0x40 + *ip + 1,
					o->home_building.p + 5
				);
				tmp = *p < v.a1[j] - v.a2[j] ? *p : v.a1[j] - v.a2[j];
				if (tmp != 0) {
					sprintf(
						v.line,
						(char*) ADDR_67E358,
						*(int*) (bld + 2),
						q->entity_id.s32,
						(int) *ip,
						tmp,
						gm_ActiveTownIndex,
						0
					);
					cm_SendSellObjekt(*(int*) (bld + 2), q->entity_id.s32, *ip, tmp, gm_ActiveTownIndex, 0);
				}
				*p -= tmp;
				if (*p == 0) {
					*ip = 0;
				}
				v.a2[j] += tmp;
				found = 1;
			}
			if (found) {
				goto after_slot;
			}
			j = 0;
			/* 0x7a-0x8b: amount that still fits a free slot */
			for (; !found && j < v.nslot[0]; j++) {
				if (v.ids[j] != 0) {
					continue;
				}
				sprintf(
					v.line,
					str_ai_MeisterTradeAllgemein_s_hat_leeren_Slot_fuer,
					o->home_building.p + 5,
					lpObjektePROT + *ip * 0x40 + *ip + 1
				);
				tmp = gm_GetStorageSlotCapacity(bld, *ip);
				tmp = *p < tmp ? *p : tmp;
				sprintf(
					v.line,
					(char*) ADDR_67E358,
					*(int*) (bld + 2),
					q->entity_id.s32,
					(int) *ip,
					tmp,
					gm_ActiveTownIndex,
					0
				);
				cm_SendSellObjekt(*(int*) (bld + 2), q->entity_id.s32, *ip, tmp, gm_ActiveTownIndex, 0);
				*p -= tmp;
				if (*p == 0) {
					*ip = 0;
				}
				v.ids[j] = *ip;
				v.a2[j] += tmp;
				found = 1;
			}
			if (found) {
				goto fake_auto;
			}
			j = 0;
			/* 0x8b-0xa7b: fake sale out of the store */
			for (; !found && j < v.nslot[0]; j++) {
				Prod* w;
				for (w = (Prod*) ADDR_100B0FC; !found && (int) (char*) w < (int) (char*) TRADE_PRODUCER_END;
					 w = (Prod*) ((char*) w + 0x40)) {
					if (*(int*) ((char*) w - 0x3c) != (int) v.ids[j]) {
						continue;
					}
					if (*(unsigned char*) w & 2) {
						if (*(int*) ((char*) w - 0xc) <= *(int*) ((char*) pr + 0x30)) {
							continue;
						}
					}
					sprintf(
						v.line,
						str_ai_MeisterTradeAllgemein_Fake_Verkauf_aus_Lager,
						o->home_building.p + 5,
						v.a2[j],
						lpObjektePROT + (int) v.ids[j] * 0x40 + (int) v.ids[j] + 1
					);
					tmp = gm_GetSeasonPrice(v.ids[j], gm_ActiveTownIndex);
					price = tmp;
					sprintf(
						v.line,
						(char*) ADDR_67E358,
						-1,
						*(int*) (bld + 2),
						(int) v.ids[j],
						v.a2[j],
						gm_ActiveTownIndex,
						(double) price
					);
					tmp = gm_GetSeasonPrice(v.ids[j], gm_ActiveTownIndex);
					cm_SendSellObjekt(-1, *(int*) (bld + 2), v.ids[j], v.a2[j], gm_ActiveTownIndex, tmp);
					price = (gm_GetSeasonPrice(v.ids[j], gm_ActiveTownIndex) + o->ai_spending_budget);
					o->ai_spending_budget = price;
					v.ids[j] = 0;
					v.a2[j] = 0;
					tmp = gm_GetStorageSlotCapacity(bld, *ip);
					tmp = *p < tmp ? *p : tmp;
					sprintf(
						v.line,
						(char*) ADDR_67E358,
						*(int*) (bld + 2),
						q->entity_id.s32,
						(int) *ip,
						tmp,
						gm_ActiveTownIndex,
						0
					);
					cm_SendSellObjekt(*(int*) (bld + 2), q->entity_id.s32, *ip, tmp, gm_ActiveTownIndex, 0);
					*p -= tmp;
					if (*p == 0) {
						*ip = 0;
					}
					v.ids[j] = *ip;
					v.a2[j] += tmp;
					found = 1;
				}
			}
		after_slot:
			if (*p != 0) {
				goto fake_auto;
			}
		fake_auto:
			/* 0xa7b-0xbe0: cart without a market place */
			if (*p != 0) {
				sprintf(
					v.line,
					str_ai_MeisterTradeAllgemein_Fake_Verkauf_aus_Auto_i,
					o->home_building.p + 5,
					*p,
					lpObjektePROT + (int) *ip * 0x40 + (int) *ip + 1
				);
				price = gm_GetSeasonPrice(*ip, gm_ActiveTownIndex);
				sprintf(
					v.line,
					(char*) ADDR_67E358,
					-1,
					*(int*) (bld + 2),
					(int) *ip,
					*p,
					gm_ActiveTownIndex,
					(double) price
				);
				tmp = gm_GetSeasonPrice(*ip, gm_ActiveTownIndex);
				cm_SendSellObjekt(-1, *(int*) (bld + 2), *ip, *p, gm_ActiveTownIndex, tmp);
				price = (gm_GetSeasonPrice(*ip, gm_ActiveTownIndex) + o->ai_spending_budget);
				*ip = 0;
				*p = 0;
				o->ai_spending_budget = price;
			}
		next_slot:;
		} while (++i, ip++, p++, i < v.st.slot_limit);
	after_auto:
		i = 0;
		p = v.a2;
		ip = v.ids;
		/* 0xbe0-0x136f: route the amounts into request slots */
		for (; i < v.nslot[0]; i++, ip++, p++) {
			int id = *ip;
			if (id == 0) {
				goto next_collect;
			}
			found = 0;
			{
				Town* w = (Town*) TOWN_STOCK_TABLE_BASE;

				for (j = 0; !found && j < *(int*) PRODUCTION_GOODS_COUNT_ADDR; j++, w = (Town*) ((char*) w + 0x58)) {
					if (w->id == id) {
						found = 1;
					}
				}
			}
			if (found) {
				goto next_collect;
			}
			found = 0;
			{
				Prod* w = (Prod*) ADDR_100B0C0;

				for (j = 0; !found && j < ai_ResourceRequestCount; j++, w = (Prod*) ((char*) w + 0x40)) {
					if (w->id == id) {
						found = 1;
					}
				}
			}
			if (found) {
				goto next_collect;
			}
			price = gm_GetStorageSlotCapacity(q, id);
			j = 0;
			if (*p == 0) {
				goto clear_slot;
			}
			for (; j < v.st.slot_limit; j++) {
				if (v.st.goods_ids[j] != 0 && v.st.goods_ids[j] != id) {
					continue;
				}
				tmp = *p < price ? *p : price;
				sprintf(
					v.line,
					(char*) ADDR_67E358,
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
				acc = 1;
				*p -= tmp;
				v.st.goods_ids[j] = id;
				if (*p == 0) {
					break;
				}
			}
			if (*p != 0) {
				goto next_collect;
			}
		clear_slot:
			cm_RequestClearLagerslot(*(int*) (bld + 2), id);
			*ip = 0;
		next_collect:
			if (cnt >= 3) {
				break;
			}
		}

		/* 0x136f-0x1483: sell the collected slots */
		if (cnt < 3) {
			{
				Town* w = (Town*) ((char*) TOWN_STOCK_TABLE_BASE + 0x44);

				for (i = 0; i < *(int*) PRODUCTION_GOODS_COUNT_ADDR; i++, w = (Town*) ((char*) w + 0x58)) {
					if (*(int*) w == 0) {
						continue;
					}
					price = gm_GetStorageSlotCapacity(q, *(int*) ((char*) w - 0x44));
					j = 0;
					if (*(int*) w == 0) {
						continue;
					}
					for (; j < v.st.slot_limit; j++) {
						if (v.st.goods_ids[j] != 0 && v.st.goods_ids[j] != *(int*) ((char*) w - 0x44)) {
							continue;
						}
						tmp = *(int*) w < price ? *(int*) w : price;
						sprintf(
							v.line,
							(char*) ADDR_67E358,
							q->entity_id.s32,
							*(int*) (bld + 2),
							*(int*) ((char*) w - 0x44),
							tmp,
							gm_ActiveTownIndex,
							0
						);
						cm_SendSellObjekt(
							q->entity_id.s32,
							*(int*) (bld + 2),
							*(int*) ((char*) w - 0x44),
							tmp,
							gm_ActiveTownIndex,
							0
						);
						v.m.ids[cnt] = *(int*) ((char*) w - 0x44);
						v.m.slots[cnt] = *(int*) (gm_MarketEntity + 1);
						cnt++;
						acc = 1;
						*(int*) w -= tmp;
						v.st.goods_ids[j] = *(int*) ((char*) w - 0x44);
						if (*(int*) w == 0) {
							break;
						}
					}
					if (cnt >= 3) {
						break;
					}
				}
			}
		}
		if (cnt < 3) {
			{
				Prod* w = (Prod*) ADDR_100B0C0;

				for (i = 0; i < ai_ResourceRequestCount; i++, w = (Prod*) ((char*) w + 0x40)) {
					if (w->qty18 == 0) {
						continue;
					}
					if (!gm_FindCityItemHolder(w->id)) {
						sprintf(
							v.line,
							str_ai_MeisterTrade_Fake_Verkauf_in_s_von_li_Einheit,
							o->home_building.p + 5,
							w->qty18,
							lpObjektePROT + w->id * 0x40 + w->id + 1
						);
						tmp = gm_GetSeasonPrice(w->id, gm_ActiveTownIndex);
						price = tmp;
						sprintf(
							v.line,
							(char*) ADDR_67E358,
							-1,
							*(int*) (bld + 2),
							w->id,
							w->qty18,
							gm_ActiveTownIndex,
							price
						);
						tmp = gm_GetSeasonPrice(w->id, gm_ActiveTownIndex);
						cm_SendSellObjekt(-1, *(int*) (bld + 2), w->id, w->qty18, gm_ActiveTownIndex, tmp);
						w->qty18 = 0;
						continue;
					}
					price = gm_GetStorageSlotCapacity(q, w->id);
					j = 0;
					if (w->qty18 == 0) {
						continue;
					}
					for (; j < v.st.slot_limit; j++) {
						if (v.st.goods_ids[j] != 0 && v.st.goods_ids[j] != w->id) {
							continue;
						}
						tmp = w->qty18 < price ? w->qty18 : price;
						sprintf(
							v.line,
							(char*) ADDR_67E358,
							*(int*) (bld + 2),
							q->entity_id.s32,
							w->id,
							tmp,
							gm_ActiveTownIndex,
							0
						);
						cm_SendSellObjekt(*(int*) (bld + 2), q->entity_id.s32, w->id, tmp, gm_ActiveTownIndex, 0);
						v.m.ids[cnt] = w->id;
						v.m.slots[cnt] = *(int*) (gm_MarketEntity + 1);
						cnt++;
						acc = 1;
						w->qty18 -= tmp;
						v.st.goods_ids[j] = w->id;
						if (w->qty18 == 0) {
							break;
						}
					}
					if (cnt >= 3) {
						break;
					}
				}
			}
		}
		/* 0x1483-0x14ff: leftover producer stock becomes a request */
		cnt = 0;
		{
			int* w = (int*) TRADE_QUANTITY;

			for (i = 0; i < ai_ResourceRequestCount; i++, w = (int*) ((char*) w + 0x40)) {
				if (*w == 0) {
					continue;
				}
				tmp = gm_GetStorageSlotCapacity(q, *(int*) ((char*) w - 0x14));
				{
					int* x = *(int**) ((char*) w - 0xc);

					if (x == 0) {
						continue;
					}
					v.m.ids[3 + n] = *(unsigned short*) ((char*) w - 0x14);
					v.m.slots[3 + n] = *(int*) ((char*) x + 1);
					v.m.f88[n] = (tmp < *w) ? (tmp) : (*w);
					n++;
					*w = 0;
					acc = 1;
				}
				if (n >= 3) {
					break;
				}
			}
		}
		/* 0x14ff-0x1550: log and send */
		if (acc) {
			if (((char*) o) == *(char**) TRADE_MARKET) {
				for (i = 0; i < 3; i++) {
					if (v.m.ids[i] != 0) {
						sprintf(
							v.line,
							str_Verkauf_von_s,
							lpObjektePROT + (int) v.m.ids[i] * 0x40 + (int) v.m.ids[i] + 1
						);
					}
				}
				for (i = 0; i < 3; i++) {
					if (v.m.ids[3 + i] != 0) {
						sprintf(
							v.line,
							str_Einkauf_von_li_Einheiten_s,
							v.m.f88[i],
							lpObjektePROT + (int) v.m.ids[3 + i] * 0x40 + (int) v.m.ids[3 + i] + 1
						);
					}
				}
			}
			{
				int x = v.m.slots[0];

				if (x == -1) {
					x = v.m.slots[3];
				}
				v.m.type = 0xb;
				v.m.state =
					*(int*) (TRADE_ENTITIES + ((BUILDING_RECORD*) o->home_building.p)->slot_index.u16 * 0x21c + 4);
				v.m.f0c = ((BUILDING_RECORD*) o->home_building.p)->entity_id.s32;
				v.m.p28 = gm_GameTime;
				v.m.p2c = gm_GameTimeHour;
				v.m.p30 = gm_GameTimeSliceDword;
				v.m.p34 = gm_GameTimeTailWord;
				v.m.flag2 = 1;
				v.m.f58 = r->entity_id.s32;
				v.m.f5c = x;
				v.m.f60 = o->entity_id.s32;
				if (*(int*) TRADE_COUNT == 0) {
					cm_SendCopyEntityData(&v.m);
					ai_DispatchedTradeCount++;
				}
			}
		}
	Tail:
		if ((OBJECT_INSTANCE*) gm_QueryEntities(
				((BUILDING_RECORD*) o->home_building.p)->object_list_head.s32,
				3,
				6,
				4,
				0x1d,
				3,
				((BUILDING_RECORD*) o->home_building.p)->slot_index.u16
			) != r) {
			while (gm_NextEntityQueryMatch() != ((char*) r)) {
				;
			}
		}
	advance:
		r = (OBJECT_INSTANCE*) gm_NextEntityQueryMatch();
	} while (r != 0);

	return 1;
}
