/*
 * Reports the goods stock of one town building to the server: collects the
 * producers, sums the segment stock and sends the message packet.
 */
#include <string.h>
#include <stdio.h>
#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/DieGildeAddOn/game/object_instance.h"
extern float g_100b0e0;
extern int g_100b0f4, ai_TradeCartCount, ai_ResourceCount, ai_ProductionGoodsCount;
extern char* ai_TradeCartList[];
typedef struct {
	int x0;
	int n;
	int x8[16];
	unsigned short x48[16];
	int x68[16];
	int xa8;
	int xac;
	int xb0;
	char* xb4;
} Stats; /* 0xb8 */
typedef struct {
	int f00;              /* +0x00 */
	unsigned char type;   /* +0x04 */
	unsigned char f05;
	unsigned char flag;   /* +0x06 */
	unsigned char f07;
	int state;            /* +0x08 */
	int f0c;              /* +0x0c */
	int f10;
	int f14;
	int f18;
	char pad1c[0x28 - 0x1c];
	int p28;
	int p2c;
	int p30;
	unsigned short p34;
	unsigned char flag2;  /* +0x36 */
	char pad37[0x58 - 0x37];
	int f58;
	int f5c;
	int f60;              /* +0x60 */
	int slots[6];         /* +0x64 */
	unsigned short ids[6];/* +0x7c */
	int f88[4];           /* +0x88 */
	char pad98[0x9d - 0x98];
	unsigned char skip;   /* +0x9d */
	char pad9e[0xf8 - 0x9e];
} Msg; /* 0xf8 */
extern int lpObjektePROT;
extern unsigned char gm_ActiveTownIndex;
extern int gm_GameTime;
extern int gm_GameTimeHour;
extern int gm_GameTimeSliceDword;
extern short gm_GameTimeTailWord;
extern int ai_DispatchedTradeCount;

int __cdecl gm_CollectBuildingStock(char*, void*, int);
int __cdecl gm_CalcEntityInventoryStats(char*, Stats*);
OBJECT_INSTANCE* __cdecl gm_QueryEntities(int, int, int, ...);
int __cdecl gm_GetStorageSlotCapacity(char*, int);
float __cdecl gm_GetSeasonPrice(int, unsigned char);
int __cdecl ai_GetMaxActiveTradeActions(void);
int __cdecl he_CountActiveTradeActions(void);
int __cdecl cm_SendCopyEntityData(void*);
int __cdecl cm_RequestMoveCredits(int, int, char, int);
int __cdecl cm_SendLogAction(char*);
int __cdecl cm_SendTraceEnd(char*);
int __cdecl cm_SendSellObjekt(int, int, short, int, char, int);
int __cdecl gm_AddTime(void*, int, int, int);
int __cdecl gm_QueryEntitySum(int, int);

#if defined(REBREW_GOLDDE)
#define FERN_RESOURCE_BASE 0xfb2c00
#define FERN_PRODUCTION_BASE 0xfb4c00
#define FERN_DISPATCH_FLAG 0xfb2be4
#define FERN_ENTITY_IDS 0x79cd44
#define FERN_ENTITY_STOCK 0x79ceb8
#define FERN_STOCK_FORMAT 0x628f68
#define FERN_SELL_FORMAT 0x628f10
#define FERN_TRADE_FORMAT 0x6289a8
#define FERN_TRACE_TAG 0x628f00
#else
#define FERN_RESOURCE_BASE 0x100b0c0
#define FERN_PRODUCTION_BASE 0x100d0c0
#define FERN_DISPATCH_FLAG 0x100b0a4
#define FERN_ENTITY_IDS 0x7f4ca4
#define FERN_ENTITY_STOCK 0x7f4e18
#define FERN_STOCK_FORMAT 0x67e918
#define FERN_SELL_FORMAT 0x67e8c0
#define FERN_TRADE_FORMAT 0x67e358
#define FERN_TRACE_TAG 0x67e8b0
#endif

/* ADDRESS: GOLDTL 0x0048c5b0 */
/* ADDRESS: GOLDDE 0x0047b480 */
int __cdecl ai_MeisterTradeFernEinkauf(ENTITY_SLOT* meister, OBJECT_INSTANCE* warehouse)
{
	int i;
	int n;
	int currency;
	int k;
	OBJECT_INSTANCE* cargo;
	int tmp;
	int i2;
	char* ent;
	int sums[4];
	Msg m;
	Stats st;
	Stats st2;
	char line[0x400];

	n = 0;
	k = 0;
	if (g_100b0e0 <= 0.0f || g_100b0f4 == 0) {
		return 0;
	}
	gm_CollectBuildingStock(meister->home_building.p, &st2, 0);
	for (i2 = 0; i2 < ai_TradeCartCount; i2++) {
		if (k > 3) {
			__asm { int 3 }
		}
		ent = ai_TradeCartList[i2];
		memset(&m, 0, 0xf8);
		if (*(unsigned char*) (ent + 0x12) < 0x21) {
			m.type = 0x10;
			m.state = *(int*) (FERN_ENTITY_IDS
			    + *(unsigned short*) (meister->home_building.s32 + 0x27) * 0x21c);
			m.f0c = *(int*) (meister->home_building.s32 + 1);
			m.p28 = gm_GameTime;
			m.p2c = gm_GameTimeHour;
			m.p30 = gm_GameTimeSliceDword;
			m.p34 = gm_GameTimeTailWord;
			m.flag2 = 1;
			gm_AddTime(&m.p28, 0, 0, 10);
			m.f58 = *(int*) (ent + 2);
			m.slots[0] = 5;
			m.ids[4] = 0;
			m.ids[5] = 0;
			m.f5c = 100 - (int) *(unsigned char*) (ent + 0x12);
			cm_SendCopyEntityData(&m);
			continue;
		}
		memset(&m, 0, 0xf8);
		if (he_CountActiveTradeActions() > ai_GetMaxActiveTradeActions()) {
			m.skip = 1;
		}
		for (i = 0; i < 3; i++) {
			m.ids[i] = 0;
			m.slots[i] = -1;
			m.ids[i + 3] = 0;
			m.slots[i + 3] = -1;
		}
		gm_CalcEntityInventoryStats(ent, &st);
		cargo = gm_QueryEntities(*(int*) (ent + 0x14), 1, 0, 0x1dd);
		i = 0;
		if (st.x0 > 0) {
			for (; i < st.x0; i++) {
				if (st.x48[i] == 0) {
					continue;
				}
				sprintf(line, (char*) FERN_STOCK_FORMAT, meister->home_building.s32 + 5,
				    st.x68[i], st.x48[i] * 0x41 + 1 + lpObjektePROT);
				for (tmp = FERN_RESOURCE_BASE; tmp < FERN_PRODUCTION_BASE; tmp += 0x40) {
					if (*(int*) tmp == (int) st.x48[i]) {
						break;
					}
				}
				if (st.x68[i] == 0) {
					continue;
				}
				sprintf(line, (char*) FERN_SELL_FORMAT, meister->home_building.s32 + 5,
				    st.x68[i], st.x48[i] * 0x41 + 1 + lpObjektePROT);
				tmp = gm_GetSeasonPrice(st.x48[i], gm_ActiveTownIndex);
				sprintf(line, (char*) FERN_TRADE_FORMAT, -1, cargo->entity_id.s32,
				    (int) st.x48[i], st.x68[i], gm_ActiveTownIndex, (double) tmp);
				cm_SendSellObjekt(-1, cargo->entity_id.s32, st.x48[i],
				    st.x68[i], gm_ActiveTownIndex,
				    gm_GetSeasonPrice(st.x48[i], gm_ActiveTownIndex));
				meister->f_1b8 = (gm_GetSeasonPrice(st.x48[i],
				    gm_ActiveTownIndex) + meister->f_1b8);
				st.x48[i] = 0;
				st.x68[i] = 0;
			}
		}
		sums[0] = 0;
		sums[1] = 0;
		sums[2] = 0;
		sums[3] = 0;
		n = 0;
		i = 0;
		if (*(int*) FERN_RESOURCE_BASE != 0) {
			tmp = gm_GetStorageSlotCapacity((char *) cargo, *(int*) FERN_RESOURCE_BASE);
			m.ids[3] = *(unsigned short*) FERN_RESOURCE_BASE;
			m.slots[3] = *(int*) (*(int*) (FERN_RESOURCE_BASE + 8) + 1);
			if (tmp > g_100b0f4) {
				tmp = g_100b0f4;
			}
			m.f88[0] = tmp;
			n = 1;
			i = 1;
		}
		for (; i < ai_ResourceCount; i++) {
			if (!(*(float*) (FERN_RESOURCE_BASE + i * 0x40 + 0x20) <= 0.0f)) {
				break;
			}
			if (*(int*) (*(int*) (FERN_RESOURCE_BASE + i * 0x40 + 8) + 1) != m.slots[3]) {
				continue;
			}
			if (*(int*) (FERN_RESOURCE_BASE + i * 0x40 + 0x34) == 0) {
				continue;
			}
			tmp = gm_GetStorageSlotCapacity((char *) cargo, *(int*) (FERN_RESOURCE_BASE + i * 0x40));
			if (*(int*) (FERN_RESOURCE_BASE + i * 0x40 + 8) == 0) {
				continue;
			}
			m.ids[n + 3] = *(unsigned short*) (FERN_RESOURCE_BASE + i * 0x40);
			m.slots[n + 3] = *(int*) (*(int*) (FERN_RESOURCE_BASE + i * 0x40 + 8) + 1);
			if (tmp > *(int*) (FERN_RESOURCE_BASE + i * 0x40 + 0x34)) {
				tmp = *(int*) (FERN_RESOURCE_BASE + i * 0x40 + 0x34);
			}
			m.f88[n] = tmp;
			n++;
			if (*(char*) *(int*) (FERN_RESOURCE_BASE + i * 0x40 + 8) == 'G') {
				sums[*(int*) (*(int*) (FERN_RESOURCE_BASE + i * 0x40 + 8) + 0x65)]
				    = ((float) tmp * *(float*) (FERN_RESOURCE_BASE + i * 0x40 + 0x1c)
				    + sums[*(int*) (*(int*) (FERN_RESOURCE_BASE + i * 0x40 + 8) + 0x65)]);
			}
			if (n >= 3) {
				break;
			}
		}
		{
			for (currency = 1; currency < 4; currency++) {
				tmp = gm_QueryEntitySum(*(int*) (FERN_ENTITY_STOCK
				    + *(unsigned short*) (meister->home_building.s32 + 0x27) * 0x21c), currency);
				if (sums[currency] > tmp) {
					i = sums[currency] * 9 / 8;
					cm_SendLogAction((char*) FERN_TRACE_TAG);
					cm_RequestMoveCredits(*(int*) (FERN_ENTITY_IDS
					    + *(unsigned short*) (meister->home_building.s32 + 0x27) * 0x21c),
					    -1, currency, i);
					cm_RequestMoveCredits(-1, *(int*) (FERN_ENTITY_IDS
					    + *(unsigned short*) (meister->home_building.s32 + 0x27) * 0x21c),
					    gm_ActiveTownIndex, ((double) i * 1.03));
					cm_SendTraceEnd((char*) FERN_TRACE_TAG);
				} else if (sums[currency] * 2 < tmp) {
					i = tmp - sums[currency] * 9 / 8;
					cm_SendLogAction((char*) FERN_TRACE_TAG);
					cm_RequestMoveCredits(*(int*) (FERN_ENTITY_IDS
					    + *(unsigned short*) (meister->home_building.s32 + 0x27) * 0x21c),
					    -1, gm_ActiveTownIndex, i);
					cm_RequestMoveCredits(-1, *(int*) (FERN_ENTITY_IDS
					    + *(unsigned short*) (meister->home_building.s32 + 0x27) * 0x21c),
					    currency, ((double) i * 1.03));
					cm_SendTraceEnd((char*) FERN_TRACE_TAG);
				}
			}
		}
		i = 0;
		if (k < 3) {
			n = k;
			for (; i < ai_ProductionGoodsCount; i++) {
				if (!(*(float*) (FERN_PRODUCTION_BASE + i * 0x58 + 0x34) <= 0.0f)) {
					break;
				}
				if (*(int*) (*(int*) (FERN_PRODUCTION_BASE + i * 0x58 + 0x14) + 1) != m.slots[3]) {
					continue;
				}
				if (*(int*) (FERN_PRODUCTION_BASE + i * 0x58 + 0x4c) == 0) {
					continue;
				}
				tmp = gm_GetStorageSlotCapacity((char *) cargo, *(int*) (FERN_PRODUCTION_BASE + i * 0x58));
				k = 0;
				if (st.x0 <= 0) {
					continue;
				}
				for (; k < st.x0; k++) {
					if (st.x48[k] != 0) {
						continue;
					}
					sprintf(line, (char*) FERN_TRADE_FORMAT, cargo->entity_id.s32,
					    warehouse->entity_id.s32, *(int*) (FERN_PRODUCTION_BASE + i * 0x58),
					    *(int*) (FERN_PRODUCTION_BASE + i * 0x58 + 0x4c) > tmp
					    ? tmp : *(int*) (FERN_PRODUCTION_BASE + i * 0x58 + 0x4c),
					    gm_ActiveTownIndex, 0);
					cm_SendSellObjekt(cargo->entity_id.s32, warehouse->entity_id.s32,
					    *(short*) (FERN_PRODUCTION_BASE + i * 0x58),
					    *(int*) (FERN_PRODUCTION_BASE + i * 0x58 + 0x4c) > tmp
					    ? tmp : *(int*) (FERN_PRODUCTION_BASE + i * 0x58 + 0x4c),
					    gm_ActiveTownIndex, 0);
					m.ids[n] = *(unsigned short*) (FERN_PRODUCTION_BASE + i * 0x58);
					m.slots[n] = *(int*) (*(int*) (FERN_PRODUCTION_BASE + i * 0x58 + 0x14) + 1);
					n++;
					st.x48[k] = *(unsigned short*) (FERN_PRODUCTION_BASE + i * 0x58);
				}
			}
			if (n >= 3) {
				break;
			}
			k = n;
		}
		tmp = m.slots[0];
		if (tmp == -1) {
			tmp = m.slots[3];
		}
		m.type = 0x0b;
		m.state = *(int*) (FERN_ENTITY_IDS
		    + *(unsigned short*) (meister->home_building.s32 + 0x27) * 0x21c);
		m.f0c = *(int*) (meister->home_building.s32 + 1);
		m.p28 = gm_GameTime;
		m.p2c = gm_GameTimeHour;
		m.p30 = gm_GameTimeSliceDword;
		m.p34 = gm_GameTimeTailWord;
		m.flag2 = 1;
		m.f58 = *(int*) (ent + 2);
		m.f5c = tmp;
		m.f60 = meister->entity_id.s32;
		if (*(int*) FERN_DISPATCH_FLAG == 0) {
			cm_SendCopyEntityData(&m);
			ai_DispatchedTradeCount++;
		}
	}
	return 1;
}
