/*
 * Reports the goods stock of one town building to the server: collects the
 * producers, sums the segment stock and sends the message packet.
 */
#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/DieGildeAddOn/game/object_instance.h"

#include <stdio.h>
#include <string.h>
extern float g_100b0e0;
extern int g_100b0f4, ai_TradeCartCount, ai_ResourceCount, ai_ProductionGoodsCount;
extern void* ai_TradeCartList[16];
typedef struct {
	int goods_count;
	int n;
	int x8[16];
	unsigned short goods_ids[16];
	int goods_quantities[16];
	int xa8;
	int xac;
	int xb0;
	char* xb4;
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
extern int lpObjektePROT;
extern unsigned char gm_ActiveTownIndex;
extern int gm_GameTime;
extern int gm_GameTimeHour;
extern int gm_GameTimeSliceDword;
extern short gm_GameTimeTailWord;
extern int ai_DispatchedTradeCount;

int gm_CollectBuildingStock(char*, void*, int);
int gm_CalcEntityInventoryStats(char*, Stats*);
OBJECT_INSTANCE* gm_QueryEntities(int, int, int, ...);
int gm_GetStorageSlotCapacity(char*, int);
float gm_GetSeasonPrice(int, unsigned char);
int ai_GetMaxActiveTradeActions(void);
int he_CountActiveTradeActions(void);
int cm_SendCopyEntityData(void*);
int cm_RequestMoveCredits(int, int, char, int);
int cm_SendLogAction(char*);
int cm_SendTraceEnd(char*);
int cm_SendSellObjekt(int, int, short, int, char, int);
int gm_AddTime(void*, int, int, int);
int gm_QueryEntitySum(int, int);

extern char ai_ResourceRequests[];
extern char ai_ProductionGoodsPlans[];
extern int ai_MeisterTradeAbortFlag;
extern char gm_EntityIdField[];
extern char str_ai_MeisterTradeFernEinkauf_Von_Auto_in_s_li_Einh[73];
extern char str_ai_MeisterTradeFernEinkauf_Fake_Verkauf_aus_Auto[81];
extern char str_cm_RequestSellObjekt_i_i_i_i_i_i[45];
extern char str_Fernhaendler[12];
#define FERN_RESOURCE_BASE ((int) ai_ResourceRequests)
#define FERN_PRODUCTION_BASE ((int) ai_ProductionGoodsPlans)
#define FERN_DISPATCH_FLAG ((int) &ai_MeisterTradeAbortFlag)
#define FERN_ENTITY_IDS ((int) gm_EntityIdField)
#define FERN_ENTITY_STOCK ((int) (gm_EntityIdField + 0x174))
#define FERN_STOCK_FORMAT ((int) str_ai_MeisterTradeFernEinkauf_Von_Auto_in_s_li_Einh)
#define FERN_SELL_FORMAT ((int) str_ai_MeisterTradeFernEinkauf_Fake_Verkauf_aus_Auto)
#define FERN_TRADE_FORMAT ((int) str_cm_RequestSellObjekt_i_i_i_i_i_i)
#define FERN_TRACE_TAG ((int) str_Fernhaendler)

/* ADDRESS: GOLDTL 0x0048c5b0 */
/* ADDRESS: GOLDDE 0x0047b480 */
int ai_MeisterTradeFernEinkauf(ENTITY_SLOT* meister, OBJECT_INSTANCE* warehouse)
{
	int i;
	int n;
	int k;
	OBJECT_INSTANCE* cargo;
	int tmp;
	int i2;
	int j;
	char* ent;
	int currency;
	int sums[4];
	Msg m;
	Stats st;
	Stats st2;
	char line[0x400];
	char* pPtr;

	k = 0;
	n = 0;
	if (g_100b0e0 <= 0.0f || g_100b0f4 == 0) {
		return 0;
	}
	gm_CollectBuildingStock(meister->home_building.p, &st2, 0);
	for (i2 = 0; i2 < ai_TradeCartCount && n <= 3; i2++) {

		ent = ai_TradeCartList[i2];
		if (*(unsigned char*) (ent + 0x12) < 0x21) {
			memset(&m, 0, 0xf8);
			m.type = 0x10;
			m.state = *(int*) (FERN_ENTITY_IDS + *(unsigned short*) (meister->home_building.s32 + 0x27) * 0x21c);
			m.f0c = *(int*) (meister->home_building.s32 + 1);
			m.p28 = gm_GameTime;
			m.p2c = gm_GameTimeHour;
			m.flag2 = 1;
			m.p30 = gm_GameTimeSliceDword;
			m.p34 = gm_GameTimeTailWord;
			gm_AddTime(&m.p28, 0, 0, 10);
			m.f58 = *(int*) (ent + 2);
			m.slots[0] = 5;
			*(int*) (&m.ids[4]) = 0;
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
		for (i = 0, pPtr = (char*) st.goods_ids; i < st.goods_count; i++, pPtr += 2) {
			if (*(unsigned short*) pPtr != 0) {
				sprintf(
					line,
					(char*) FERN_STOCK_FORMAT,
					meister->home_building.s32 + 5,
					st.goods_quantities[i],
					*(unsigned short*) pPtr * 0x41 + 1 + lpObjektePROT
				);
				tmp = 0;
				for (currency = FERN_RESOURCE_BASE; tmp == 0 && currency < FERN_PRODUCTION_BASE; currency += 0x40) {
					if (*(int*) currency == (int) *(unsigned short*) pPtr) {
						tmp = currency;
					}
				}
				if (st.goods_quantities[i] != 0) {
					sprintf(
						line,
						(char*) FERN_SELL_FORMAT,
						meister->home_building.s32 + 5,
						st.goods_quantities[i],
						*(unsigned short*) pPtr * 0x41 + 1 + lpObjektePROT
					);
					tmp = gm_GetSeasonPrice(*(unsigned short*) pPtr, gm_ActiveTownIndex);
					sprintf(
						line,
						(char*) FERN_TRADE_FORMAT,
						-1,
						cargo->entity_id.s32,
						*(unsigned short*) pPtr,
						st.goods_quantities[i],
						gm_ActiveTownIndex,
						(double) tmp
					);
					cm_SendSellObjekt(
						-1,
						cargo->entity_id.s32,
						*(unsigned short*) pPtr,
						st.goods_quantities[i],
						gm_ActiveTownIndex,
						gm_GetSeasonPrice(*(unsigned short*) pPtr, gm_ActiveTownIndex)
					);
					meister->f_1b8 = (gm_GetSeasonPrice(*(unsigned short*) pPtr, gm_ActiveTownIndex) + meister->f_1b8);
					*(unsigned short*) pPtr = 0;
					st.goods_quantities[i] = 0;
				}
			}
		}
		sums[0] = 0;
		sums[1] = 0;
		n = 0;
		sums[2] = 0;
		sums[3] = 0;
		i = 0;
		if (*(int*) FERN_RESOURCE_BASE != 0) {
			tmp = gm_GetStorageSlotCapacity((char*) cargo, *(int*) FERN_RESOURCE_BASE);
			m.ids[3] = *(unsigned short*) FERN_RESOURCE_BASE;
			m.slots[3] = *(int*) (*(int*) (FERN_RESOURCE_BASE + 8) + 1);
			if (tmp >= g_100b0f4) {
				tmp = g_100b0f4;
			}
			m.f88[0] = tmp;
			n = 1;
			i = 1;
		}
		pPtr = (char*) (FERN_RESOURCE_BASE + i * 0x40 + 0x34);
		while (1) {
			if (i >= ai_ResourceCount) {
				break;
			}
			if (!(*(float*) (pPtr - 0x14) <= 0.0f)) {
				break;
			}
			if (m.slots[3] == *(int*) (*(int*) (pPtr - 0x2c) + 1) && *(int*) pPtr != 0) {
				tmp = gm_GetStorageSlotCapacity((char*) cargo, *(int*) (pPtr - 0x34));
				currency = *(int*) (pPtr - 0x2c);
				if (currency != 0) {
					m.ids[n + 3] = *(unsigned short*) (pPtr - 0x34);
					m.slots[n + 3] = *(int*) (currency + 1);
					if (tmp >= *(int*) pPtr) {
						tmp = *(int*) pPtr;
					}
					m.f88[n] = tmp;
					if (*(char*) currency == 'G') {
						sums[*(int*) (currency + 0x65)] =
							((float) tmp * *(float*) (pPtr - 0x18) + sums[*(int*) (currency + 0x65)]);
					}
					n++;
				}
			}
			i++;
			pPtr += 0x40;
			if (n >= 3) {
				break;
			}
		}
		{
			for (currency = 1; currency < 4; currency++) {
				tmp = gm_QueryEntitySum(
					*(int*) (FERN_ENTITY_STOCK + *(unsigned short*) (meister->home_building.s32 + 0x27) * 0x21c),
					currency
				);
				if (tmp < sums[currency]) {
					i = sums[currency] * 9 / 8;
					cm_SendLogAction((char*) FERN_TRACE_TAG);
					cm_RequestMoveCredits(
						*(int*) (FERN_ENTITY_IDS + *(unsigned short*) (meister->home_building.s32 + 0x27) * 0x21c),
						-1,
						currency,
						i
					);
					cm_RequestMoveCredits(
						-1,
						*(int*) (FERN_ENTITY_IDS + *(unsigned short*) (meister->home_building.s32 + 0x27) * 0x21c),
						gm_ActiveTownIndex,
						((double) i * 1.03)
					);
					cm_SendTraceEnd((char*) FERN_TRACE_TAG);
				}
				else if (tmp > sums[currency] * 2) {
					i = tmp - sums[currency] * 9 / 8;
					cm_SendLogAction((char*) FERN_TRACE_TAG);
					cm_RequestMoveCredits(
						*(int*) (FERN_ENTITY_IDS + *(unsigned short*) (meister->home_building.s32 + 0x27) * 0x21c),
						-1,
						gm_ActiveTownIndex,
						i
					);
					cm_RequestMoveCredits(
						-1,
						*(int*) (FERN_ENTITY_IDS + *(unsigned short*) (meister->home_building.s32 + 0x27) * 0x21c),
						currency,
						((double) i * 1.03)
					);
					cm_SendTraceEnd((char*) FERN_TRACE_TAG);
				}
			}
		}
		i = 0;
		if (k < 3) {
			pPtr = (char*) (FERN_PRODUCTION_BASE + 0x4c);
			while (1) {
				if (i >= ai_ProductionGoodsCount) {
					break;
				}
				if (!(*(float*) (pPtr - 0x18) <= 0.0f)) {
					break;
				}
				if (m.slots[3] == *(int*) (*(int*) (pPtr - 0x38) + 1) && *(int*) pPtr != 0) {
					tmp = gm_GetStorageSlotCapacity((char*) cargo, *(int*) (pPtr - 0x4c));
					for (j = 0; j < st.goods_count; j++) {
						if (st.goods_ids[j] != 0) {
							continue;
						}
						sprintf(
							line,
							(char*) FERN_TRADE_FORMAT,
							cargo->entity_id.s32,
							warehouse->entity_id.s32,
							*(int*) (pPtr - 0x4c),
							tmp < *(int*) pPtr ? tmp : *(int*) pPtr,
							gm_ActiveTownIndex,
							0
						);
						cm_SendSellObjekt(
							cargo->entity_id.s32,
							warehouse->entity_id.s32,
							*(int*) (pPtr - 0x4c),
							tmp < *(int*) pPtr ? tmp : *(int*) pPtr,
							gm_ActiveTownIndex,
							0
						);
						currency = *(int*) (pPtr - 0x4c);
						m.ids[k] = (unsigned short) currency;
						m.slots[k] = *(int*) (*(int*) (pPtr - 0x38) + 1);
						k++;
						st.goods_ids[j] = (unsigned short) currency;
					}
				}
				i++;
				pPtr += 0x58;
				if (k >= 3) {
					break;
				}
			}
		}
		tmp = m.slots[0];
		if (tmp == -1) {
			tmp = m.slots[3];
		}
		m.type = 0x0b;
		m.state = *(int*) (FERN_ENTITY_IDS + *(unsigned short*) (meister->home_building.s32 + 0x27) * 0x21c);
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
