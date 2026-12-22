/*
 * Reports the goods stock of one town building to the server: collects the
 * producers, sums the segment stock and sends the message packet.
 */
#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/DieGildeAddOn/game/object_instance.h"

#include <stdio.h>
#include <string.h>
extern float g_100b0e0;
extern int g_100b0f4, ai_TradeCartCount, ai_ResourceRequestCount, ai_ProductionGoodsCount;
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
	int f00;                    /* +0x00 */
	unsigned char message_type; /* +0x04 */
	unsigned char f05;
	unsigned char flag; /* +0x06 */
	unsigned char f07;
	int town_entity_id; /* +0x08 */
	int f0c;            /* +0x0c */
	int f10;
	int f14;
	int f18;
	char pad1c[0x28 - 0x1c];
	int game_time;
	int game_time_hour;
	int game_time_slice_dword;
	unsigned short game_time_tail_word;
	unsigned char flag2; /* +0x36 */
	char pad37[0x58 - 0x37];
	int trade_cart_entity_id;
	int f5c;
	int meister_entity_id;       /* +0x60 */
	int goods_slot_ids[6];       /* +0x64 */
	unsigned short goods_ids[6]; /* +0x7c */
	int goods_quantities[4];     /* +0x88 */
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
int cm_SendSellObjekt(int, int, int, int, unsigned char, int);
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
/* ADDRESS: GOLD 0x0048d000 */
/* ADDRESS: GOLDDETL 0x0047b480 */
/* ADDRESS: GOLDDE 0x0048d010 */
int ai_MeisterTradeFernEinkauf(void* meisterArg, void* warehouseArg)
{
	ENTITY_SLOT* meister = (ENTITY_SLOT*) meisterArg;
	OBJECT_INSTANCE* warehouse = (OBJECT_INSTANCE*) warehouseArg;
	int i;
	int n;
	int k;
	OBJECT_INSTANCE* cart_contents;
	int tmp;
	int trade_cart_index;
	int j;
	char* trade_cart;
	int currency;
	int currency_stock_totals[4];
	Msg m;
	Stats st;
	Stats st2;
	char log_message[0x400];
	char* pPtr;
	unsigned short goods_id;

	n = k = 0;
	if (g_100b0e0 <= 0.0f || g_100b0f4 == 0) {
		return 0;
	}
	gm_CollectBuildingStock(meister->home_building.p, &st2, 0);
	for (trade_cart_index = 0; trade_cart_index < ai_TradeCartCount; trade_cart_index++) {
		if (n > 3) {
#ifdef NOASM
			{
				__declspec(dllimport) void __stdcall DebugBreak(void);

				DebugBreak();
			}
#else
			/* Debugger breakpoint on a failed pointer check; no registers used. Asm
			 * because MSVC 6 has no breakpoint intrinsic. */
			/* clang-format off */
			__asm {
				int 3 ; breakpoint trap
			}
			/* clang-format on */
#endif
		}
		trade_cart = ai_TradeCartList[trade_cart_index];
		if (*(unsigned char*) (trade_cart + 0x12) < 0x21) {
			memset(&m, 0, 0xf8);
			m.message_type = 0x10;
			m.town_entity_id =
				*(int*) (FERN_ENTITY_IDS + *(unsigned short*) (meister->home_building.s32 + 0x27) * 0x21c);
			m.f0c = *(int*) (meister->home_building.s32 + 1);
			m.game_time = gm_GameTime;
			m.game_time_hour = gm_GameTimeHour;
			m.flag2 = 1;
			m.game_time_slice_dword = gm_GameTimeSliceDword;
			m.game_time_tail_word = gm_GameTimeTailWord;
			gm_AddTime(&m.game_time, 0, 0, 10);
			m.trade_cart_entity_id = *(int*) (trade_cart + 2);
			m.goods_slot_ids[0] = 5;
			*(int*) (&m.goods_ids[4]) = 0;
			m.f5c = 100 - (int) *(unsigned char*) (trade_cart + 0x12);
			cm_SendCopyEntityData(&m);
			continue;
		}
		memset(&m, 0, 0xf8);
		if (he_CountActiveTradeActions() > ai_GetMaxActiveTradeActions()) {
			m.skip = 1;
		}
		for (i = 0; i < 3; i++) {
			m.goods_ids[i] = 0;
			m.goods_slot_ids[i] = -1;
			m.goods_ids[i + 3] = 0;
			m.goods_slot_ids[i + 3] = -1;
		}
		gm_CalcEntityInventoryStats(trade_cart, &st);
		cart_contents = gm_QueryEntities(*(int*) (trade_cart + 0x14), 1, 0, 0x1dd);
		for (i = 0; i < st.goods_count; i++) {
			pPtr = (char*) &st.goods_ids[i];
			if (*(unsigned short*) pPtr != 0) {
				sprintf(
					log_message,
					(char*) FERN_STOCK_FORMAT,
					meister->home_building.s32 + 5,
					st.goods_quantities[i],
					*(unsigned short*) pPtr * 0x41 + 1 + lpObjektePROT
				);
				tmp = 0;
				for (currency = FERN_RESOURCE_BASE; tmp == 0; currency += 0x40) {
					if (currency >= FERN_PRODUCTION_BASE) {
						break;
					}
					if (*(int*) currency == (int) *(unsigned short*) pPtr) {
						tmp = currency;
					}
				}
				if (st.goods_quantities[i] != 0) {
					sprintf(
						log_message,
						(char*) FERN_SELL_FORMAT,
						meister->home_building.s32 + 5,
						st.goods_quantities[i],
						*(unsigned short*) pPtr * 0x41 + 1 + lpObjektePROT
					);
					sprintf(
						log_message,
						(char*) FERN_TRADE_FORMAT,
						-1,
						cart_contents->entity_id.s32,
						*(unsigned short*) pPtr,
						st.goods_quantities[i],
						gm_ActiveTownIndex,
						(double) (int) gm_GetSeasonPrice(*(unsigned short*) pPtr, gm_ActiveTownIndex)
					);
					cm_SendSellObjekt(
						-1,
						cart_contents->entity_id.s32,
						*(unsigned short*) pPtr,
						st.goods_quantities[i],
						gm_ActiveTownIndex,
						gm_GetSeasonPrice(*(unsigned short*) pPtr, gm_ActiveTownIndex)
					);
					meister->ai_spending_budget =
						(gm_GetSeasonPrice(*(unsigned short*) pPtr, gm_ActiveTownIndex) + meister->ai_spending_budget);
					*(unsigned short*) pPtr = 0;
					st.goods_quantities[i] = 0;
				}
			}
		}
		memset(currency_stock_totals, 0, sizeof(currency_stock_totals));
		n = 0;
		i = 0;
		if (*(int*) FERN_RESOURCE_BASE != 0) {
			tmp = gm_GetStorageSlotCapacity((char*) cart_contents, *(int*) FERN_RESOURCE_BASE);
			m.goods_ids[3] = *(unsigned short*) FERN_RESOURCE_BASE;
			m.goods_slot_ids[3] = *(int*) (*(int*) (FERN_RESOURCE_BASE + 8) + 1);
			if (tmp >= g_100b0f4) {
				tmp = g_100b0f4;
			}
			m.goods_quantities[0] = tmp;
			n = 1;
			i = 1;
		}
		pPtr = (char*) (FERN_RESOURCE_BASE + i * 0x40 + 0x34);
		while (1) {
			if (i >= ai_ResourceRequestCount) {
				break;
			}
			if (!(*(float*) (pPtr - 0x14) <= 0.0f)) {
				break;
			}
			if (m.goods_slot_ids[3] == *(int*) (*(int*) (pPtr - 0x2c) + 1) && *(int*) pPtr != 0) {
				tmp = gm_GetStorageSlotCapacity((char*) cart_contents, *(int*) (pPtr - 0x34));
				currency = *(int*) (pPtr - 0x2c);
				if (currency != 0) {
					m.goods_ids[n + 3] = *(unsigned short*) (pPtr - 0x34);
					m.goods_slot_ids[n + 3] = *(int*) (currency + 1);
					m.goods_quantities[n] = tmp < *(int*) pPtr ? tmp : *(int*) pPtr;
					if (*(char*) currency == 'G') {
						currency_stock_totals[*(int*) (currency + 0x65)] +=
							(float) m.goods_quantities[n] * *(float*) (pPtr - 0x18);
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
				if (tmp < currency_stock_totals[currency]) {
					i = currency_stock_totals[currency] * 9 / 8;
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
				else if (tmp > currency_stock_totals[currency] * 2) {
					i = tmp - currency_stock_totals[currency] * 9 / 8;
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
				if (m.goods_slot_ids[3] == *(int*) (*(int*) (pPtr - 0x38) + 1) && *(int*) pPtr != 0) {
					int capacity = gm_GetStorageSlotCapacity((char*) cart_contents, *(int*) (pPtr - 0x4c));

					for (j = 0; j < st.goods_count; j++) {
						if (st.goods_ids[j] != 0) {
							continue;
						}
						sprintf(
							log_message,
							(char*) FERN_TRADE_FORMAT,
							cart_contents->entity_id.s32,
							warehouse->entity_id.s32,
							*(int*) (pPtr - 0x4c),
							capacity < *(int*) pPtr ? capacity : *(int*) pPtr,
							gm_ActiveTownIndex,
							0
						);
						cm_SendSellObjekt(
							cart_contents->entity_id.s32,
							warehouse->entity_id.s32,
							*(int*) (pPtr - 0x4c),
							capacity < *(int*) pPtr ? capacity : *(int*) pPtr,
							gm_ActiveTownIndex,
							0
						);
						goods_id = *(unsigned short*) (pPtr - 0x4c);
						m.goods_ids[k] = goods_id;
						m.goods_slot_ids[k] = *(int*) (*(int*) (pPtr - 0x38) + 1);
						k++;
						st.goods_ids[j] = goods_id;
					}
				}
				i++;
				pPtr += 0x58;
				if (k >= 3) {
					break;
				}
			}
		}
		tmp = m.goods_slot_ids[0];
		if (tmp == -1) {
			tmp = m.goods_slot_ids[3];
		}
		m.message_type = 0x0b;
		m.town_entity_id = *(int*) (FERN_ENTITY_IDS + *(unsigned short*) (meister->home_building.s32 + 0x27) * 0x21c);
		m.f0c = *(int*) (meister->home_building.s32 + 1);
		m.game_time = gm_GameTime;
		m.game_time_hour = gm_GameTimeHour;
		m.game_time_slice_dword = gm_GameTimeSliceDword;
		m.game_time_tail_word = gm_GameTimeTailWord;
		m.flag2 = 1;
		m.trade_cart_entity_id = *(int*) (trade_cart + 2);
		m.f5c = tmp;
		m.meister_entity_id = meister->entity_id.s32;
		if (*(int*) FERN_DISPATCH_FLAG == 0) {
			cm_SendCopyEntityData(&m);
			ai_DispatchedTradeCount++;
		}
	}
	return 1;
}
