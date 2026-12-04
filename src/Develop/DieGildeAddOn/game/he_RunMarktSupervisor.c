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
#include "Develop/DieGildeAddOn/game/object_instance.h"
#include "Develop/DieGildeAddOn/game/he_action_record.h"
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
extern unsigned char gm_ActiveTownIndex;
extern char* gm_CityEntity;
extern char* lpObjektePROT;
extern unsigned char gm_ClientModeFlags;
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/game/object_prototype.h"
extern float flt_0_0;
extern float g_662948;


extern double dbl_3_0;
extern double g_6629c8;
extern double dbl_0_75;
extern double g_664468;
extern double g_665dd0;
extern int d2_ObjektNameTable[];

int __cdecl gm_GetElapsedMinutes(void*, void*);
void __cdecl he_FreeAction(char*);
int __cdecl gm_GetSeasonTreasury(int, unsigned char);
void __cdecl cm_RequestMoveCredits(int, int, unsigned char, int);
OBJECT_INSTANCE* __cdecl gm_FindCityItemHolder(int);
OBJECT_INSTANCE* __cdecl gm_QueryEntities(int, int, int, ...);
int __cdecl gm_GetMsgField(void*, void*);
int __cdecl gm_RandomMod(unsigned short);
float __cdecl gm_RandomFloat01(void);
void __cdecl cm_SendSellObjekt(int, int, int, int, unsigned char, int);
int __cdecl cm_SendMarktSlotDelta(MarktSlot*, unsigned char);
float __cdecl gm_CalcMarketSlotPrice(int, int);
char* __cdecl gm_FindKind47ByOwner(int);
void __cdecl gm_AddTime(void*, int, int, int);
void __cdecl he_SetActionSubject(char*, int);
int __cdecl gm_eval_SlotVoll(char*, int, int);

#if defined(REBREW_GOLDDE) /* German twin GOLDDE 0x54e0a0: addresses read from its body (D18) */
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
/* ADDRESS: GOLDDE 0x0054e0a0 */
void __cdecl he_RunMarktSupervisor(char* action)
{
	float uf;
	int i;
	float g;
	union { int n; char* p; } ub;
	union { int n; char* p; } up;
	double d;
	int v;
	char* lager;
	int t;
	MarktSlot rec;
	char scratch[0x100];
	MarktSlot* slot;
	OBJECT_INSTANCE* ent;
	char* q;
	unsigned char kind;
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
	if (((HE_ACTION_RECORD*) action)->f_70 < -2) {
		return;
	}
	if (((HE_ACTION_RECORD*) action)->f_70 < 0) {
		he_SetActionSubject(action, *(unsigned short*) gm_CityEntity);
		((HE_ACTION_RECORD*) action)->f_70 = 0;
		return;
	}
	if (((HE_ACTION_RECORD*) action)->f_70 != 0) {
		return;
	}
	if (gm_GetSeasonTreasury((int) gm_CityEntity, gm_ActiveTownIndex) < 0x4e2000) {
		cm_RequestMoveCredits(*(int*) (gm_CityEntity + 4), -1, gm_ActiveTownIndex, 0x4e2000);
	}
	/* pass 1: refill the player's own stock */
	for (i = 0; i < 0x55; i++) {
		slot = (MarktSlot*)&((MARKET_STOCK_SLOT*)(gm_MarketStockTable + gm_ActiveTownIndex * 0x2a90))[i];
		if (((MARKET_STOCK_SLOT*)slot)->objekt_id == 0) {
			continue;
		}
		memcpy(&rec, slot, 0x80);
		if (((MARKET_STOCK_SLOT*)slot)->active == 0) {
			continue;
		}
		kind = *&((OBJECT_PROTOTYPE*) lpObjektePROT)[((MARKET_STOCK_SLOT*)slot)->objekt_id].kind;
		if (kind != 0x25 && kind != 0x17) {
			continue;
		}
		ent = (OBJECT_INSTANCE*) gm_FindCityItemHolder(rec.id);
		if (ent == 0) {
			sprintf(scratch, "Could not find markt-lager:%s",
			    *(char**) ((char*) d2_ObjektNameTable + rec.id * 8));
			continue;
		}
		q = (char*) gm_QueryEntities(ent->children, 2, 6, 0,
		    rec.id);
		if (q != 0) {
			ub.n = gm_GetMsgField(ent, q);
		} else {
			ub.n = 0;
		}
		gm_RandomMod(10);
		d = (double) v * g_665dd0;
		uf = (rec.f34 * 0.0714285746f * d);
		up.n = gm_RandomMod(100) & 0xffff;
		uf = (up.n + 20.0f) * uf * 0.01f;
		if (uf != flt_0_0) {
			if (flt_1_0 > uf) {
				uf = 1.0f;
			}
		}
		if (ub.n < rec.f34 * g_662908) {
			rec.f10 = (rec.f10 + uf);
			if (rec.f20 * g_662908 < rec.f24) {
				cm_SendSellObjekt(ent->entity_id.s32, -1,
				    rec.id, uf, gm_ActiveTownIndex, 0);
				rec.f24 = rec.f34 * 0.0714285746f * d * g_662948 + rec.f24;
			}
		} else if (ub.n > rec.f34 * dbl_0_75) {
			uf = (rec.f34 * 0.0714285746f * d);
			rec.f24 = rec.f24 - uf * flt_0_6;
			if (rec.f20 * 0.25 > rec.f24) {
				rec.f24 = rec.f20 * 0.25;
			}
			if (flt_1_0 > rec.f24) {
				rec.f24 = 1.0f;
			}
		}
		if (rec.f20 * 1.5f < rec.f24) {
			if (rec.f20 * 1.5f / rec.f24 < gm_RandomFloat01()) {
				rec.f24 = rec.f20 * 0.400000006f;
			}
		} else if (rec.f20 * 0.400000006f > rec.f24) {
			if (rec.f24 / (rec.f20 * 0.400000006f) < gm_RandomFloat01()) {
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
		slot = (MarktSlot*)&((MARKET_STOCK_SLOT*)(gm_MarketStockTable + gm_ActiveTownIndex * 0x2a90))[i];
		if (((MARKET_STOCK_SLOT*)slot)->objekt_id == 0) {
			continue;
		}
		if (((MARKET_STOCK_SLOT*)slot)->active == 0) {
			continue;
		}
		kind = *&((OBJECT_PROTOTYPE*) lpObjektePROT)[((MARKET_STOCK_SLOT*)slot)->objekt_id].kind;
		if (kind == 0x25 || kind == 0x17) {
			continue;
		}
		memcpy(&rec, slot, 0x80);
		ent = (OBJECT_INSTANCE*) gm_FindCityItemHolder(rec.id);
		if (ent == 0) {
			continue;
		}
		q = (char*) gm_QueryEntities(ent->children, 1, 0,
		    rec.id);
		if (q != 0) {
			ub.n = gm_GetMsgField(ent, q);
		} else {
			ub.n = 0;
		}
		gm_RandomMod(10);
		g = (rec.f20 * 0.0714285746f * ((double) v * g_665dd0));
		if (g != flt_0_0) {
			rec.f2c = rec.f2c + g;
		}
		if (!(rec.f2c < flt_1_0)) {
			t = rec.f2c;
			rec.f2c = rec.f2c - (float) t;
		} else {
			t = 0;
		}
		if (ub.n != t) {
			t = ub.n;
		}
		if (ub.n < t) {
			t = ub.n;
		}
		if (t != 0) {
			rec.f14 = rec.f14 + t;
			rec.f24 = rec.f24 - g * flt_0_6;
			if (rec.f24 < g_6629c8) {
				rec.f24 = 1.0f;
			}
			ub.n = (t * g_664468);
			if (ub.n < 1) {
				ub.n = 1;
			}
			if (gm_ClientModeFlags < 0x80) {
				cm_SendSellObjekt(-1, ent->entity_id.s32,
				    rec.id, ub.n, gm_ActiveTownIndex, 0);
			}
		} else {
			rec.f24 = rec.f24 + g * g_662948;
			if (gm_RandomFloat01() < 0.25) {
				t = (gm_RandomMod(3) & 0xffff) + 1;
				cm_SendSellObjekt(ent->entity_id.s32, -1,
				    rec.id, t, gm_ActiveTownIndex, 0);
				rec.f24 = g * flt_0_6 + rec.f24;
			}
		}
		if (rec.f20 * dbl_3_0 < rec.f24) {
			rec.f24 = rec.f20 * dbl_3_0;
		}
		if (rec.f20 * 1.5f < rec.f24) {
			if (rec.f20 * 1.5f / rec.f24 < gm_RandomFloat01()) {
				if (!((float) t < rec.f20 * g_662908)) {
					rec.f24 = rec.f20 * g_662948;
				} else {
					rec.f24 = rec.f20 * 0.400000006f;
				}
			}
		} else if (rec.f20 * 0.400000006f > rec.f24) {
			if (rec.f24 / (rec.f20 * 0.400000006f) < gm_RandomFloat01()) {
				if (t == 0) {
					rec.f24 = rec.f20 * 1.5f;
				} else {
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
		hall = q;
		ent = (OBJECT_INSTANCE*) gm_QueryEntities(*(int*) (hall + 0x5d), 2, 0, 0x1db, 6);
		if (ent == 0) {
			goto next_lager;
		}
		pat = lager;
		for (t = 0; t < 0x55; t++, pat += 0x80) {
			memcpy(&rec, pat, 0x80);
			if (rec.id == 0) {
				continue;
			}
			q = (char*) gm_QueryEntities(ent->children, 1, 0,
			    rec.id);
			if (q == 0) {
				continue;
			}
			ub.n = gm_GetMsgField(ent, q);
			g = (rec.f20 * 0.0714285746f * ((double) v * g_665dd0));
			rec.f2c = rec.f2c + g;
			if (rec.f2c < flt_1_0) {
				up.n = 0;
			} else {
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
					cm_SendSellObjekt(-1, ent->entity_id.s32,
					    rec.id, ub.n, gm_ActiveTownIndex, 0);
				}
			}
			if (ub.n < g) {
				rec.f24 = rec.f24 + (g - ub.n) * 0.4;
				if (rec.f20 * dbl_3_0 < rec.f24) {
					rec.f24 = rec.f20 * dbl_3_0;
				}
			} else {
				rec.f24 = rec.f24 - g * g_662908;
				if (rec.f20 * 0.25 > rec.f24) {
					rec.f24 = rec.f20 * 0.25;
				}
				if (flt_1_0 > rec.f24) {
					rec.f24 = 1.0f;
				}
			}
			if (rec.f20 * 2.5f < rec.f24) {
				if (rec.f20 * 2.5f / rec.f24 < gm_RandomFloat01()) {
					rec.f24 = rec.f20 * g_662948;
				}
			} else if (rec.f20 * g_662948 > rec.f24) {
				if (rec.f24 / (rec.f20 * g_662948) < gm_RandomFloat01()) {
					rec.f24 = rec.f20 * 2.5f;
				}
			}
			if ((unsigned short) gm_RandomMod(100) > 0x4b) {
				rec.f38 = gm_CalcMarketSlotPrice(i, t);
			}
			cm_SendMarktSlotDelta(&rec, i);
		}
		ent = (OBJECT_INSTANCE*) gm_QueryEntities(*(int*) (hall + 0x5d), 2, 0, 0x1dc, 6);
		if (ent == 0) {
			goto next_lager;
		}
		pat = lager;
		for (t = 0; t < 0x55; t++, pat += 0x80) {
			memcpy(scratch, pat, 0x80);
			if (((MarktSlot*) scratch)->id == 0) {
				continue;
			}
			q = (char*) gm_QueryEntities(ent->children, 1, 0,
			    ((MarktSlot*) scratch)->id);
			if (q == 0) {
				continue;
			}
			g = (((MarktSlot*) scratch)->f20 * 0.0714285746f
			    * ((double) v * g_665dd0));
			uf = (float) (gm_RandomMod(3) & 0xffff) + g;
			if (uf < flt_1_0) {
				uf = 1.0f;
			}
			ub.n = gm_eval_SlotVoll((char *) ent,
			    ((MarktSlot*) scratch)->id, uf);
			uf = ub.n;
			ub.n = gm_GetMsgField(ent, q);
			if (ub.n > ((MarktSlot*) scratch)->f20 * g_662908) {
				cm_SendSellObjekt(ent->entity_id.s32, -1,
				    ((MarktSlot*) scratch)->id,
				    uf, gm_ActiveTownIndex, 0);
				((MarktSlot*) scratch)->f24 = g * g_662908
				    + ((MarktSlot*) scratch)->f24;
				if (((MarktSlot*) scratch)->f20 * dbl_3_0
				    < ((MarktSlot*) scratch)->f24) {
					((MarktSlot*) scratch)->f24 =
					    ((MarktSlot*) scratch)->f20 * dbl_3_0;
				}
			} else {
				((MarktSlot*) scratch)->f24 =
				    ((MarktSlot*) scratch)->f24 - g * 0.1;
				if (((MarktSlot*) scratch)->f20 * 0.25
				    > ((MarktSlot*) scratch)->f24) {
					((MarktSlot*) scratch)->f24 =
					    ((MarktSlot*) scratch)->f20 * 0.25;
				}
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
	} while (bar < (char*) ADDR_868C30);
	if ((unsigned short) gm_GameTime.b >= 0x16) {
		he_FreeAction(action);
		return;
	}
	*(GAME_TIMESTAMP*) (action + 0x52) = *(GAME_TIMESTAMP*) &gm_GameTime;
	gm_AddTime(action + 0x52, 1, 0, 0);
	((HE_ACTION_RECORD*) action)->f_70 = 0;
}
