/* Market supervisor tick: refills the per-player market stock (g_85ab90),
 * re-prices the open slots and runs the trade lager cycles over the three
 * market halls starting at 0x868354.
 *
 * The native frame (0x1a8, no EBP frame) packs nine four/eight byte scratch
 * slots, one 0x80 slot record and one 0xf0 spare buffer; the untyped scratch
 * slots are reused with different meanings in the three passes, so they are
 * named after the pass that owns them. */
#include "Develop/DieGildeAddOn/game/season_slots.h"

#include <string.h>

/* g_7f4c00: 14-byte market stamp, word view of the second field is compared. */
#include "Develop/DieGildeAddOn/game/game_timestamp.h"

/* one market slot record, 0x80 bytes */
#include "Develop/DieGildeAddOn/game/he_action_record.h"
#include "Develop/DieGildeAddOn/game/object_instance.h"
typedef struct {
	unsigned short id;
	short pad2;
	int f4;
	int f8;
	int fc;
	int f10;
	int f14;
	int f18;
	int f1c;
	float f20;
	float f24;
	float f28;
	float f2c;
	int f30;
	int f34;
	float f38;
	char pad3c[0x44];
} MarktSlot;

extern char* gm_MarketEntity;
extern char* gm_CityEntity;
extern char* lpObjektePROT;
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/game/object_prototype.h"
extern float flt_0_0;
extern float flt_0_8;

extern double dbl_1_0_alt;
extern double dbl_0_75;
extern double dbl_0_33;
extern double dbl_inv_60;
extern int d2_ObjektNameTable[];

int gm_GetElapsedMinutes(void*, void*);
void he_FreeAction(char*);
int gm_GetSeasonTreasury(int, unsigned char);
void cm_RequestMoveCredits(int, int, unsigned char, int);
char* gm_FindCityItemHolder(int);
unsigned short* gm_QueryEntities(int, int, int, ...);
int gm_GetMsgField(void*, void*);
int gm_RandomMod(unsigned short);
float gm_RandomFloat01(void);
void cm_SendSellObjekt(int, int, int, int, unsigned char, int);
int cm_SendMarktSlotDelta(MarktSlot*, unsigned char);
char* gm_FindKind47ByOwner(int);
void gm_AddTime(void*, int, int, int);
int gm_eval_SlotVoll(char*, int, int);

#if defined(REBREW_GOLDDETL) /* German twin GOLDDETL 0x54e0a0: addresses read from its body (D18) */
#define ADDR_868354 0x8103f4
#define ADDR_868C30 0x810cd0
#elif defined(REBREW_GOLD) /* Gold twin GOLD 0x55fd80: mov at 0x560576, cmp at 0x560a6a */
#define ADDR_868354 0x7e4234
#define ADDR_868C30 0x7e4b10
#define flt_1_0 1.0f
#else
#define ADDR_868354 0x868354
#define ADDR_868C30 0x868c30
#endif
/* ADDRESS: GOLDTL 0x00568060 */
/* ADDRESS: GOLDDETL 0x0054e0a0 */
void he_RunMarktSupervisor(char* action)
{
	float umlauf_faktor;
	int i;
	float gewichtung;
	union {
		int n;
		char* p;
	} ub;
	union {
		int n;
		char* p;
	} up;
	double d;
	int v;
	char* lager;
	int t;
	int units;
	MarktSlot rec;
	char scratch[0x100];
	MarktSlot* slot;
	char* ent;
	char* q;
	unsigned char kind;
	unsigned char* kindp;
	char* bar;
	char* pat;
	char* hall;

	if (gm_MarketEntity == 0) {
		he_FreeAction(action);
		return;
	}
	v = gm_GetElapsedMinutes((action + 0x60), &gm_GameTime);
	if ((unsigned short) gm_GameTime.b > 0x14) {
		he_FreeAction(action);
		return;
	}
	if (v == 0) {
		return;
	}
	*(GAME_TIMESTAMP*) (action + 0x60) = *(GAME_TIMESTAMP*) &gm_GameTime;
	if (((HE_ACTION_RECORD*) action)->action_state < -2) {
		return;
	}
	if (((HE_ACTION_RECORD*) action)->action_state == 0) {
		if (gm_GetSeasonTreasury((int) gm_CityEntity, gm_ActiveTownIndex) < 0x4e2000) {
			cm_RequestMoveCredits(*(int*) (gm_CityEntity + 4), -1, gm_ActiveTownIndex, 0x4e2000);
		}
		/* pass 1: refill the player's own stock */
		for (i = 0; i < 0x55; i++) {
			slot = (MarktSlot*) &((MARKET_STOCK_SLOT*) (gm_MarketStockTable + gm_ActiveTownIndex * 0x2a90))[i];
			if (((MARKET_STOCK_SLOT*) slot)->objekt_id == 0) {
				continue;
			}
			kindp = &((OBJECT_PROTOTYPE*) lpObjektePROT)[((MARKET_STOCK_SLOT*) slot)->objekt_id].kind;
			kind = *kindp;
			memcpy(&rec, slot, 0x80);
			if (((MARKET_STOCK_SLOT*) slot)->active == 0) {
				continue;
			}
			if (kind != 0x25 && kind != 0x17) {
				continue;
			}
			ent = gm_FindCityItemHolder(rec.id);
			if (ent == 0) {
				sprintf(scratch, "Could not find markt-lager:%s", *(char**) ((char*) d2_ObjektNameTable + rec.id * 8));
				continue;
			}
			q = (char*) gm_QueryEntities(((OBJECT_INSTANCE*) ent)->children, 2, 6, 0, rec.id);
			if (q != 0) {
				ub.n = gm_GetMsgField(ent, q);
			}
			else {
				ub.n = 0;
			}
			gm_RandomMod(10);
			d = (double) v * dbl_inv_60;
			umlauf_faktor = (rec.f34 * 0.0714285746f * d);
			up.n = gm_RandomMod(100) & 0xffff;
			umlauf_faktor = (up.n + 80.0f) * umlauf_faktor * 0.01f;
			if (umlauf_faktor != flt_0_0) {
				if (flt_1_0 > umlauf_faktor) {
					umlauf_faktor = 1.0f;
				}
			}
			if (ub.n < rec.f34 * dbl_0_5) {
				rec.f10 = (rec.f10 + umlauf_faktor);
				if (rec.f24 > rec.f20 * dbl_0_5) {
					cm_SendSellObjekt(
						((OBJECT_INSTANCE*) ent)->entity_id.s32,
						-1,
						rec.id,
						umlauf_faktor,
						gm_ActiveTownIndex,
						0
					);
				}
				rec.f24 = rec.f34 * 0.0714285746f * d * flt_0_8 + rec.f24;
			}
			else if (ub.n > rec.f34 * dbl_0_75) {
				rec.f24 = rec.f24 - (umlauf_faktor = (rec.f34 * 0.0714285746f * d)) * flt_0_6;
				rec.f24 = rec.f24 < rec.f20 * 0.25 ? rec.f20 * 0.25 : rec.f24;
				if (flt_1_0 > rec.f24) {
					rec.f24 = 1.0f;
				}
				if (flt_1_0 > umlauf_faktor) {
					umlauf_faktor = 1.0f;
				}
				cm_SendSellObjekt(
					-1,
					((OBJECT_INSTANCE*) ent)->entity_id.s32,
					rec.id,
					umlauf_faktor,
					gm_ActiveTownIndex,
					0
				);
				rec.f14 = (rec.f14 + umlauf_faktor);
			}
			if (rec.f20 * 1.5f < rec.f24) {
				if (gm_RandomFloat01() > (rec.f20 * 1.5f) / rec.f24) {
					rec.f24 = rec.f20 * 0.400000006f;
				}
			}
			else if (rec.f20 * 0.400000006f > rec.f24) {
				if (gm_RandomFloat01() > rec.f24 / (rec.f20 * 0.400000006f)) {
					rec.f24 = rec.f20 * 1.5f;
				}
			}
			if ((unsigned short) gm_RandomMod(100) > 0xa || (unsigned short) gm_GameTime.b == 0xc) {
				rec.f38 = gm_CalcMarketSlotPrice(gm_ActiveTownIndex, i);
			}
			cm_SendMarktSlotDelta(&rec, gm_ActiveTownIndex);
		}
		/* pass 2: price the slots the player does not hold */
		for (i = 0; i < 0x55; i++) {
			slot = (MarktSlot*) &((MARKET_STOCK_SLOT*) (gm_MarketStockTable + gm_ActiveTownIndex * 0x2a90))[i];
			if (((MARKET_STOCK_SLOT*) slot)->objekt_id == 0) {
				continue;
			}
			kindp = &((OBJECT_PROTOTYPE*) lpObjektePROT)[((MARKET_STOCK_SLOT*) slot)->objekt_id].kind;
			kind = *kindp;
			if (((MARKET_STOCK_SLOT*) slot)->active == 0) {
				continue;
			}
			if (kind == 0x25 || kind == 0x17) {
				continue;
			}
			memcpy(&rec, slot, 0x80);
			ent = gm_FindCityItemHolder(rec.id);
			if (ent == 0) {
				continue;
			}
			q = (char*) gm_QueryEntities(((OBJECT_INSTANCE*) ent)->children, 1, 0, rec.id);
			if (q != 0) {
				ub.n = gm_GetMsgField(ent, q);
			}
			else {
				ub.n = 0;
			}
			gm_RandomMod(10);
			gewichtung = (rec.f20 * 0.0714285746f * ((double) v * dbl_inv_60));
			if (gewichtung != flt_0_0) {
				rec.f2c = rec.f2c + gewichtung;
			}
			if (rec.f2c >= flt_1_0) {
				t = rec.f2c;
				rec.f2c = rec.f2c - (float) t;
			}
			else {
				t = 0;
			}
			if ((float) ub.n != (float) t) {
				t = ub.n;
			}
			if ((float) ub.n < (float) t) {
				t = (int) (float) ub.n;
			}
			if (t != 0) {
				rec.f14 = rec.f14 + t;
				rec.f24 = rec.f24 - gewichtung * flt_0_6;
				rec.f24 = rec.f24 < 1.0 ? 1.0 : rec.f24;
				ub.n = (t * dbl_0_33);
				if (ub.n < 1) {
					ub.n = 1;
				}
				if ((signed char) gm_ClientModeFlags >= 0) {
					cm_SendSellObjekt(-1, ((OBJECT_INSTANCE*) ent)->entity_id.s32, rec.id, ub.n, gm_ActiveTownIndex, 0);
				}
			}
			else {
				rec.f24 = rec.f24 + gewichtung * flt_0_8;
				if (gm_RandomFloat01() < 0.25) {
					units = (gm_RandomMod(3) & 0xffff) + 1;
					cm_SendSellObjekt(
						((OBJECT_INSTANCE*) ent)->entity_id.s32,
						-1,
						rec.id,
						units,
						gm_ActiveTownIndex,
						0
					);
					rec.f24 = units * gewichtung * flt_0_6 + rec.f24;
				}
				rec.f24 = rec.f20 * dbl_3_0 < rec.f24 ? rec.f20 * dbl_3_0 : rec.f24;
			}
			if (rec.f20 * 1.5f < rec.f24) {
				if (gm_RandomFloat01() > (rec.f20 * 1.5f) / rec.f24) {
					rec.f24 = (float) t > rec.f20 * dbl_0_5 ? rec.f20 * 0.400000006f : rec.f20 * flt_0_8;
				}
			}
			else if (rec.f20 * 0.400000006f > rec.f24) {
				if (gm_RandomFloat01() > rec.f24 / (rec.f20 * 0.400000006f)) {
					if (t == 0) {
						rec.f24 = rec.f20 * 1.5f;
					}
					else {
						rec.f24 = rec.f20 * 1.2f;
					}
				}
			}
			if ((unsigned short) gm_RandomMod(100) > 0xa || (unsigned short) gm_GameTime.b == 0xc) {
				rec.f38 = gm_CalcMarketSlotPrice(gm_ActiveTownIndex, i);
			}
			cm_SendMarktSlotDelta(&rec, gm_ActiveTownIndex);
		}
		/* pass 3: the three trade lagers next to each market hall */
		i = 1;
		lager = gm_MarketStockTable + 0x2a90;
		bar = (char*) ADDR_868354;
		do {
			if (*bar == 0) {
				break;
			}
			q = gm_FindKind47ByOwner(i);
			if (q == 0) {
				goto next_lager;
			}
			hall = q + 0x5d;
			ent = (char*) gm_QueryEntities(*(int*) hall, 2, 0, 0x1db, 6);
			if (ent == 0) {
				goto next_lager;
			}
			pat = lager;
			for (t = 0; t < 0x55; t++, pat += 0x80) {
				memcpy(&rec, pat, 0x80);
				if (rec.id == 0) {
					continue;
				}
				q = (char*) gm_QueryEntities(((OBJECT_INSTANCE*) ent)->children, 1, 0, rec.id);
				if (q == 0) {
					continue;
				}
				ub.n = gm_GetMsgField(ent, q);
				gewichtung = (rec.f20 * 0.0714285746f * ((double) v * dbl_inv_60));
				rec.f2c = rec.f2c + gewichtung;
				if (rec.f2c < flt_1_0) {
					up.n = 0;
				}
				else {
					up.n = rec.f2c;
					rec.f2c = rec.f2c - (float) up.n;
				}
				if (ub.n != 0) {
					if (up.n < ub.n) {
						ub.n = up.n;
					}
					if (ub.n > 0) {
						if (ub.n < 1) {
							ub.n = 1;
						}
						cm_SendSellObjekt(
							-1,
							((OBJECT_INSTANCE*) ent)->entity_id.s32,
							rec.id,
							ub.n,
							gm_ActiveTownIndex,
							0
						);
					}
				}
				if (ub.n < gewichtung) {
					rec.f24 = rec.f24 + (gewichtung - ub.n) * 0.4;
					rec.f24 = rec.f24 > rec.f20 * dbl_3_0 ? rec.f20 * dbl_3_0 : rec.f24;
				}
				else {
					rec.f24 = rec.f24 - gewichtung * dbl_0_5;
					rec.f24 = rec.f20 * 0.25 > rec.f24 ? rec.f20 * 0.25 : rec.f24;
					if (flt_1_0 > rec.f24) {
						rec.f24 = 1.0f;
					}
				}
				if (rec.f20 * 2.5f < rec.f24) {
					if (gm_RandomFloat01() > rec.f20 * 2.5f / rec.f24) {
						rec.f24 = rec.f20 * flt_0_8;
					}
				}
				else if (rec.f20 * flt_0_8 > rec.f24) {
					if (gm_RandomFloat01() > rec.f24 / (rec.f20 * flt_0_8)) {
						rec.f24 = rec.f20 * 2.5f;
					}
				}
				if ((unsigned short) gm_RandomMod(100) > 0x4b) {
					rec.f38 = gm_CalcMarketSlotPrice(i, t);
				}
				cm_SendMarktSlotDelta(&rec, i);
			}
			ent = (char*) gm_QueryEntities(*(int*) hall, 2, 0, 0x1dc, 6);
			if (ent == 0) {
				goto next_lager;
			}
			pat = lager;
			for (t = 0; t < 0x55; t++, pat += 0x80) {
				memcpy(scratch, pat, 0x80);
				if (((MarktSlot*) scratch)->id == 0) {
					continue;
				}
				q = (char*) gm_QueryEntities(((OBJECT_INSTANCE*) ent)->children, 1, 0, ((MarktSlot*) scratch)->id);
				if (q == 0) {
					continue;
				}
				gewichtung = (((MarktSlot*) scratch)->f20 * 0.0714285746f * ((double) v * dbl_inv_60));
				umlauf_faktor = (float) (gm_RandomMod(3) & 0xffff) + gewichtung;
				if (flt_1_0 > umlauf_faktor) {
					umlauf_faktor = 1.0f;
				}
				ub.n = gm_eval_SlotVoll(ent, ((MarktSlot*) scratch)->id, umlauf_faktor);
				umlauf_faktor = ub.n;
				ub.n = gm_GetMsgField(ent, q);
				if (ub.n < ((MarktSlot*) scratch)->f20 * dbl_0_5) {
					cm_SendSellObjekt(
						((OBJECT_INSTANCE*) ent)->entity_id.s32,
						-1,
						((MarktSlot*) scratch)->id,
						umlauf_faktor,
						gm_ActiveTownIndex,
						0
					);
					((MarktSlot*) scratch)->f24 = gewichtung * dbl_0_5 + ((MarktSlot*) scratch)->f24;
					((MarktSlot*) scratch)->f24 = ((MarktSlot*) scratch)->f20 * dbl_3_0 < ((MarktSlot*) scratch)->f24
													  ? ((MarktSlot*) scratch)->f20 * dbl_3_0
													  : ((MarktSlot*) scratch)->f24;
				}
				else {
					((MarktSlot*) scratch)->f24 = ((MarktSlot*) scratch)->f24 - gewichtung * 0.1;
					((MarktSlot*) scratch)->f24 = ((MarktSlot*) scratch)->f24 < ((MarktSlot*) scratch)->f20 * 0.25
													  ? ((MarktSlot*) scratch)->f20 * 0.25
													  : ((MarktSlot*) scratch)->f24;
					if (flt_1_0 > ((MarktSlot*) scratch)->f24) {
						((MarktSlot*) scratch)->f24 = 1.0f;
					}
				}
				if ((unsigned short) gm_RandomMod(100) > 0x4b) {
					((MarktSlot*) scratch)->f38 = gm_CalcMarketSlotPrice(i, t);
				}
				cm_SendMarktSlotDelta((MarktSlot*) scratch, i);
			}
		next_lager:
			i++;
			bar += 0x2f4;
			lager += 0x2a90;
		} while ((int) bar < (int) (char*) ADDR_868C30);
		if ((unsigned short) gm_GameTime.b >= 0x16) {
			he_FreeAction(action);
		}
		else {
			*(GAME_TIMESTAMP*) (action + 0x52) = *(GAME_TIMESTAMP*) &gm_GameTime;
			gm_AddTime(action + 0x52, 1, 0, 0);
			((HE_ACTION_RECORD*) action)->action_state = 0;
		}
	}
	else if (((HE_ACTION_RECORD*) action)->action_state < 0) {
		he_SetActionSubject(action, *(unsigned short*) gm_CityEntity);
		((HE_ACTION_RECORD*) action)->action_state = 0;
	}
}
