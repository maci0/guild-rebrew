/*
 * Re-balances the goods stock of one town building.
 */
#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/DieGildeAddOn/game/object_instance.h"
#include "Develop/DieGildeAddOn/game/object_prototype.h"

#include <stdio.h>
#include <string.h>

extern float g_100d0f4;
extern float g_6628a8;
extern int g_100d10c;
extern int g_100e74c;
extern char* g_100dbc0[];
extern char g_100b0c0[];
extern int g_100b0a8;
extern int g_100b0ac;
extern int g_100b0a4;
extern int g_100d0c0;
extern int g_100d0d4;
extern char g_7f4ca4[];
extern char g_7f4e18[];
extern int g_7f4c00;
extern int g_7f4c04;
extern int g_7f4c08;
extern short g_7f4c0c;
extern unsigned char g_773d75;
extern int g_99ec10;
extern int g_772620;
extern double g_664110;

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
/* ADDRESS: GOLDTL 0x0048cdb0 */
/* ADDRESS: GOLDDETL 0x0047bc80 */
/* ADDRESS: GOLDDE 0x0048d810 */
int ai_RebalanceCityStock(void* oArg, void* reqArg)
{
	ENTITY_SLOT* o = (ENTITY_SLOT*) oArg;
	OBJECT_INSTANCE* req = (OBJECT_INSTANCE*) reqArg;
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
	if (!(g_100d0f4 <= g_6628a8) && g_100d10c != 0) {
		gm_CollectBuildingStock(o->home_building.p, name, 0);
		for (i = 0; i < g_100e74c; i++) {
			item = g_100dbc0[i];
			if (*(unsigned char*) (item + 0x12) < 0x21) {
				memset(&m, 0, sizeof(m));
				m.type = 0x10;
				m.state = *(int*) (g_7f4ca4 + *(unsigned short*) (o->home_building.s32 + 0x27) * 0x21c);
				m.f0c = *(int*) (o->home_building.s32 + 1);
				m.p28 = g_7f4c00;
				m.p2c = g_7f4c04;
				m.flag2 = 1;
				m.p30 = g_7f4c08;
				m.p34 = g_7f4c0c;
				gm_AddTime(&m.p28, 0, 0, 10);
				m.f58 = *(int*) (item + 2);
				m.slots[0] = 5;
				*(int*) &m.ids[4] = 0;

				m.f5c = 100 - (int) *(unsigned char*) (item + 0x12);
				cm_SendCopyEntityData((void*) &m);
			} else {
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
							"ai_MeisterTradeFernEinkauf(): Von Auto in \"%s\" %li Einheiten %s entladen",
							o->home_building.s32 + 5,
							st.quantities[j],
							(char*) &((OBJECT_PROTOTYPE*) g_99ec10)[*sp] + 1
						);
						for (e = 0, lim = (int) g_100b0c0;
							 e == 0 && lim < (int) &g_100d0c0;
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
							"ai_MeisterTradeFernEinkauf(): Fake-Verkauf aus Auto in \"%s\" von %li Einheiten %s",
							o->home_building.s32 + 5,
							st.quantities[j],
							(char*) &((OBJECT_PROTOTYPE*) g_99ec10)[*sp] + 1
						);
						sprintf(
							line,
							"cm_RequestSellObjekt(%i, %i, %i, %i, %i, %i)",
							-1,
							q->entity_id.s32,
							(int) *sp,
							st.quantities[j],
							g_773d75,
							(double) (int) gm_GetSeasonPrice((unsigned short) *sp, g_773d75)
						);
						((int (*)(int, int, int, int, char, int)) cm_SendSellObjekt)(
							-1,
							q->entity_id.s32,
							(int) *sp,
							st.quantities[j],
							g_773d75,
							gm_GetSeasonPrice((unsigned short) *sp, g_773d75)
						);
						o->ai_spending_budget =
							(gm_GetSeasonPrice((unsigned short) *sp, g_773d75) + o->ai_spending_budget);
						*sp = 0;
						st.quantities[j] = 0;
					L_skip_sell:;
						j++;
						sp++;
					} while (j < st.slot_limit);
				}
				amt = gm_GetStorageSlotCapacity((char*) q, g_100d0c0);
				lim = g_100d10c;
				if (amt < lim) {
					lim = amt;
				}
				sprintf(
					line,
					"cm_RequestSellObjekt(%i, %i, %i, %i, %i, %i)",
					q->entity_id.s32,
					req->entity_id.s32,
					g_100d0c0,
					lim,
					g_773d75,
					0
				);
				if (amt < g_100d10c) {
				} else {
					amt = g_100d10c;
				}
				sum = g_100d0c0;
				((int (*)(int, int, int, int, char, int))
					 cm_SendSellObjekt)(q->entity_id.s32, req->entity_id.s32, sum, amt, g_773d75, 0);
				amt = g_100d0c0;
				m.ids[n] = amt;
				m.slots[n] = *(int*) (g_100d0d4 + 1);
				n++;
				st.goods_ids[0] = amt;
				for (j = 1; n < 3; j++) {
					if (j >= g_100b0ac) {
						break;
					}
					e = (char*) &g_100d0c0 + j * 0x58;
					if (!(*(float*) (e + 0x34) <= g_6628a8)) {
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
								"cm_RequestSellObjekt(%i, %i, %i, %i, %i, %i)",
								q->entity_id.s32,
								req->entity_id.s32,
								*(int*) e,
								want,
								g_773d75,
								0
							);
							want = *(int*) (e + 0x4c);
							if (lim < want) {
								want = lim;
							}
							sum = *(int*) e;
							((int (*)(int, int, int, int, char, int))
								 cm_SendSellObjekt)(q->entity_id.s32, req->entity_id.s32, sum, want, g_773d75, 0);
							m.ids[n] = *(unsigned short*) e;
							m.slots[n] = *(int*) (*(int*) (e + 0x14) + 1);
							n++;
							st.goods_ids[idx] = *(unsigned short*) e;
						}
					}
				}
				memset(totals, 0, sizeof(totals));
				for (j = 0; k < 3; j++) {
					if (j >= g_100b0a8) {
						break;
					}
					e = g_100b0c0 + j * 0x40;
					if (!(*(float*) (e + 0x20) <= g_6628a8)) {
						break;
					}
					g = (char*) *(int*) (e + 8);
					if (m.slots[0] != *(int*) (g + 1)) {
						continue;
					}
					if (*(int*) (e + 0x34) == 0) {
						continue;
					}
					lim = gm_GetStorageSlotCapacity((char*) q, *(int*) e);
					g =(char*) *(int*) (e + 8);
					if (g == 0) {
						continue;
					}
					m.ids[k + 3] = *(unsigned short*) e;
					m.slots[k + 3] = *(int*) (g + 1);
					amt = (lim >= *(int*) (e + 0x34)) ? *(int*) (e + 0x34) : lim;
					m.f88[k] = amt;
					if (*g == 'G') {
						totals[*(int*) (g + 0x65)] += amt * *(float*) (e + 0x1c);
					}
					k++;
				}
				for (j = 1; j < 4; j++) {
					sum = gm_QueryEntitySum(
						*(int*) (g_7f4e18 + *(unsigned short*) (o->home_building.s32 + 0x27) * 0x21c),
						j
					);
					want = totals[j];
					if (sum < want) {
						want = (want * 9) / 8;
						cm_SendLogAction((int) "Fernh\xe4ndler");
						cm_RequestMoveCredits(
							*(int*) (g_7f4ca4 + *(unsigned short*) (o->home_building.s32 + 0x27) * 0x21c),
							-1,
							j,
							want
						);
						cm_RequestMoveCredits(
							-1,
							*(int*) (g_7f4ca4 + *(unsigned short*) (o->home_building.s32 + 0x27) * 0x21c),
							g_773d75,
							((double) want * g_664110)
						);
						cm_SendTraceEnd((int) "Fernh\xe4ndler");
					} else if (sum > want * 2) {
						want = sum - (want * 9) / 8;
						cm_SendLogAction((int) "Fernh\xe4ndler");
						cm_RequestMoveCredits(
							*(int*) (g_7f4ca4 + *(unsigned short*) (o->home_building.s32 + 0x27) * 0x21c),
							-1,
							g_773d75,
							want
						);
						cm_RequestMoveCredits(
							-1,
							*(int*) (g_7f4ca4 + *(unsigned short*) (o->home_building.s32 + 0x27) * 0x21c),
							j,
							((double) want * g_664110)
						);
						cm_SendTraceEnd((int) "Fernh\xe4ndler");
					}
				}
				lim = m.slots[0];
				if (lim == -1) {
					lim = m.slots[3];
				}
				m.type = 0x0b;
				m.state = *(int*) (g_7f4ca4 + *(unsigned short*) (o->home_building.s32 + 0x27) * 0x21c);
				m.f0c = *(int*) (o->home_building.s32 + 1);
				m.p28 = g_7f4c00;
				m.p2c = g_7f4c04;
				m.p30 = g_7f4c08;
				m.p34 = g_7f4c0c;
				m.flag2 = 1;
				m.f58 = *(int*) (item + 2);
				m.f5c = lim;
				m.f60 = o->entity_id.s32;
				if (g_100b0a4 == 0) {
					cm_SendCopyEntityData((void*) &m);
					g_772620++;
				}
			}
		}
		return 1;
	}
	return 0;
}
