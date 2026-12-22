#include "Develop/DieGildeAddOn/command/command.h"
#include "Develop/DieGildeAddOn/game/building_prototype.h"
#include "Develop/DieGildeAddOn/game/building_record.h"
#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/DieGildeAddOn/game/he_action_record.h"
#include "Develop/DieGildeAddOn/game/object_instance.h"
#include "Develop/DieGildeAddOn/game/object_prototype.h" /* NOLINT(readability-duplicate-include): declares OBJECT_PROTOTYPE for the native build. */
#include "Develop/client_types.h"

#include <string.h>
extern char str_Meister_s_s_kauft_fuer_li_Credits_hat_li_li_Einh[65];
typedef struct {
	unsigned char kind;
	unsigned char rest[0x24c];
} BuildingProto572ff0;
typedef struct {
	char pad0[4];
	char kind;
	char pad5[3];
	int owner;
	int f0c;
	char pad10[0x18];
	pos14_7f4c00 when;
	char code;
	char pad37[0x21];
	int f58;
	int f5c;
	int f60;
	char pad64[0x3c];
	int fa0;
	char pada4[0x54];
} Msg572ff0;
extern char gm_EntitySlotTable[];

extern pos14_7f4c00 gm_GameTime;
extern unsigned char gm_ActiveTownIndex;
extern char* gm_CityEntity;
extern char* lpGebaeudePROT;
extern char* lpObjektePROT;

char* gm_QueryEntities(int, int, ...);
int gm_ResolveEntityById(void**, void**, void**, int);
char* he_fn_Handlung(void);
char* gm_NextEntityQueryMatch(void);
int cm_SendSellObjekt(int, int, int, int, unsigned char, int);
int cm_SendCopyEntityData(char*);
void gm_AddTime(char*, int, int, int);
void he_SetActionSubject(char*, int);
char* he_StartHandlungSearch(int, int, int, int, int);
int gm_CanTradeWithObject(char*, char*);
char* gm_FindCityItemHolder(int);
float gm_GetSeasonPrice(int, unsigned char);
int gm_GetStorageSlotCapacity(char*, int);
int gm_GetMsgField(char*, char*);
int gm_eval_SlotVoll(char*, int, int);
int gm_GetSeasonTreasury(char*, unsigned char);
void he_FreeAction(char*);
int sprintf(char*, const char*, ...);

/* ADDRESS: GOLDTL 0x00572ff0 */
/* ADDRESS: GOLDDETL 0x00558f70 */
/* ADDRESS: GOLDDE 0x0056a960 */
void he_RunHandelsrouteTrade(char* a)
{
	Msg572ff0 msg;
	char buf[0x80];
	int amt = 0;
	int left = 0;
	int flag = 0;
	char* pktA = 0;
	BUILDING_RECORD* pktB = 0;
	ENTITY_SLOT* itm = 0;
	char* ent;
	OBJECT_INSTANCE* q;
	char* e2;
	char* r;
	OBJECT_INSTANCE* r2;
	char* tmp;
	unsigned short* ps;
	int* pi;
	int i;
	int n = 0;
	int found;
	int cnt;
	int cnt1;
	int t;
	int m = 0;
	int d;
	int lim;
	int cand;

	if (((HE_ACTION_RECORD*) a)->action_state == -2) {
		((HE_ACTION_RECORD*) a)->action_state = 0;
		he_SetActionSubject(a, *(unsigned short*) gm_CityEntity);
	}
	if (((HE_ACTION_RECORD*) a)->f_e8 != -1) {
		if (!cm_GetCommandStatus(((HE_ACTION_RECORD*) a)->f_e8)) {
			goto tm1;
		}
		((HE_ACTION_RECORD*) a)->f_e8 = -1;
	}
	if (((HE_ACTION_RECORD*) a)->f_ec != -1) {
		if (!cm_GetCommandStatus(((HE_ACTION_RECORD*) a)->f_ec)) {
			goto tm1;
		}
		((HE_ACTION_RECORD*) a)->f_ec = -1;
	}
	gm_ResolveEntityById(0, (void**) &pktA, 0, ((HE_ACTION_RECORD*) a)->f_ac.s32);
	gm_ResolveEntityById((void**) &pktB, 0, 0, ((HE_ACTION_RECORD*) a)->f_b0);
	gm_ResolveEntityById(0, 0, (void**) &itm, ((HE_ACTION_RECORD*) a)->f_b4.s32);
	if (pktA == 0 || pktB == 0) {
		goto freeact;
	}
	ent = he_StartHandlungSearch(2, 0, 0xf, 2, ((HE_ACTION_RECORD*) a)->house);
	for (;;) {
		if (ent == 0) {
			break;
		}
		if (((HE_ACTION_RECORD*) ent)->f_ac.s32 == ((HE_ACTION_RECORD*) a)->f_ac.s32) {
			goto check2;
		}
		ent = he_fn_Handlung();
	}
	if (a[0xf1] == 0 && gm_CanTradeWithObject((char*) pktB, pktA) == 0) {
		gm_CanTradeWithObject((char*) pktB, pktA);
		he_FreeAction(a);
		return;
	}
	q = (OBJECT_INSTANCE*) gm_QueryEntities(((OBJECT_INSTANCE*) pktA)->children, 1, 0, 0x1dd);
	n = (unsigned char) q->f_1c.u8[0] < 3 ? (unsigned char) q->f_1c.u8[0] : 3;
	i = 0;
	found = 0;
	ps = (unsigned short*) (a + 0xd6);
scan1:
	if (i >= n) {
		goto scan1done;
	}
	if (ps[-3] != 0 || ps[0] != 0) {
		goto scan1found;
	}
scan1again:
	i++;
	ps++;
	if (!found) {
		goto scan1;
	}
	goto scan2init;
scan1found:
	found = 1;
	goto scan1again;
scan1done:
	if (found) {
		goto scan2init;
	}
	if (!found) {
		e2 = gm_QueryEntities(pktB->object_list_head.s32, 2, 6, 0, 0x2a);
		if (e2 != 0) {
			r = gm_QueryEntities(q->children, 1, 5);
			while (r != 0) {
				((HE_ACTION_RECORD*) a)->f_e8 = cm_SendSellObjekt(
					((OBJECT_INSTANCE*) e2)->entity_id.s32,
					q->entity_id.s32,
					((OBJECT_INSTANCE*) r)->type.u16,
					((OBJECT_INSTANCE*) r)->quantity,
					gm_ActiveTownIndex,
					0
				);
				r = gm_NextEntityQueryMatch();
			}
		}
		else {
			e2 = gm_QueryEntities(pktB->object_list_head.s32, 2, 6, 0, 0x116);
			if (e2 != 0) {
				r = gm_QueryEntities(q->children, 1, 5);
				while (r != 0) {
					((HE_ACTION_RECORD*) a)->f_e8 = cm_SendSellObjekt(
						((OBJECT_INSTANCE*) e2)->entity_id.s32,
						q->entity_id.s32,
						((OBJECT_INSTANCE*) r)->type.u16,
						((OBJECT_INSTANCE*) r)->quantity,
						gm_ActiveTownIndex,
						0
					);
					r = gm_NextEntityQueryMatch();
				}
			}
		}
		if (((HE_ACTION_RECORD*) a)->f_e8 != -1) {
			goto add5;
		}
	}
freeact:
	he_FreeAction(a);
	return;
scan2init:
	found = 0;
	i = 0;
	ps = (unsigned short*) (a + 0xd0);
scan2:
	if (i < n) {
		if (ps[0] != 0) {
			found = 1;
		}
		i++;
		ps++;
		if (!found) {
			goto scan2;
		}
	}
	if (found) {
		if (n <= 0) {
			goto done;
		}
		pi = (int*) (a + 0xb8);
		ps = (unsigned short*) (a + 0xd0);
		cnt1 = n;
		do {
			if (ps[0] == 0 || pi[0] != pktB->entity_id.s32) {
				goto i1advance;
			}
			r2 = (OBJECT_INSTANCE*) gm_QueryEntities(q->children, 1, 0, ps[0]);
			if (r2 == 0) {
				goto i1next;
			}
			if (((BUILDING_PROTOTYPE*) lpGebaeudePROT)[pktB->type.u8].category == '\n') {
				e2 = gm_FindCityItemHolder(ps[0]);
			}
			else {
				e2 = gm_QueryEntities(pktB->object_list_head.s32, 2, 6, 0, 0x2a);
				if (e2 == 0) {
					e2 = gm_QueryEntities(pktB->object_list_head.s32, 2, 6, 0, 0x116);
				}
			}
			if (e2 == 0) {
				goto i1next;
			}
			t = gm_GetMsgField((char*) q, (char*) r2);
			m = gm_eval_SlotVoll(e2, r2->type.u16, t);
			d = (gm_GetSeasonPrice(r2->type.u16, gm_ActiveTownIndex) * 0.9);
			if (t < m) {
				m = t;
			}
			cm_SendSellObjekt(
				((OBJECT_INSTANCE*) e2)->entity_id.s32,
				q->entity_id.s32,
				r2->type.u16,
				m,
				gm_ActiveTownIndex,
				d
			);
			if (itm != 0) {
				itm->ai_spending_budget = itm->ai_spending_budget + d * m;
			}
			t -= m;
			if (t != 0) {
				d = (gm_GetSeasonPrice(r2->type.u16, gm_ActiveTownIndex) * 0.8);
				((HE_ACTION_RECORD*) a)->f_e8 =
					cm_SendSellObjekt(-1, q->entity_id.s32, r2->type.u16, t, gm_ActiveTownIndex, d);
			}
		i1next:
			ps[0] = 0;
			pi[0] = -1;
		i1advance:
			ps++;
			pi++;
		} while (--cnt1 != 0);
		goto done;
	}
	if (itm != 0 && itm->home_building.s32 != 0) {
		left = gm_GetSeasonTreasury(
			gm_EntitySlotTable + *(unsigned short*) (itm->home_building.s32 + 0x27) * 0x21c,
			gm_ActiveTownIndex
		);
		if (left >= itm->ai_spending_budget) {
			left = itm->ai_spending_budget;
		}
	}
	if (n <= 0) {
		goto done;
	}
	pi = (int*) (a + 0xc4);
	ps = (unsigned short*) (a + 0xd6);
	cnt = n;
	if (cnt > 0) {
		do {
			if (ps[0] == 0 || pi[0] != pktB->entity_id.s32) {
				goto i2advance;
			}
			if (((BUILDING_PROTOTYPE*) lpGebaeudePROT)[pktB->type.u8].category == '\n') {
				e2 = gm_FindCityItemHolder(ps[0]);
			}
			else {
				e2 = gm_QueryEntities(pktB->object_list_head.s32, 2, 6, 0, 0x2a);
				if (e2 == 0) {
					e2 = gm_QueryEntities(pktB->object_list_head.s32, 2, 6, 0, 0x116);
				}
			}
			if (e2 == 0) {
				goto i2next;
			}
			r2 = (OBJECT_INSTANCE*) gm_QueryEntities(((OBJECT_INSTANCE*) e2)->children, 1, 0, ps[0]);
			if (r2 == 0) {
				goto i2advance;
			}
			if (((BUILDING_PROTOTYPE*) lpGebaeudePROT)[pktB->type.u8].category == '\n') {
				amt = (gm_GetSeasonPrice(r2->type.u16, gm_ActiveTownIndex) * 1.1);
			}
			else {
				amt = (gm_GetSeasonPrice(r2->type.u16, gm_ActiveTownIndex) * pktB->trade_price_multiplier.f32);
			}
			cand = gm_GetMsgField(e2, (char*) r2) -
				   ((unsigned int) (gm_GetStorageSlotCapacity(e2, r2->type.u16) * r2->f_1c.s32) >> 2);
			lim = pi[6];
			if ((unsigned int) lim >= (unsigned int) cand) {
				lim = gm_GetMsgField(e2, (char*) r2) -
					  ((unsigned int) (gm_GetStorageSlotCapacity(e2, r2->type.u16) * r2->f_1c.s32) >> 2);
			}
			t = left / amt;
			m = lim < t ? lim : t;
			m = m < 0 ? 0 : m;
			if (m != 0) {
				((HE_ACTION_RECORD*) a)->f_e8 = cm_SendSellObjekt(
					q->entity_id.s32,
					((OBJECT_INSTANCE*) e2)->entity_id.s32,
					r2->type.u16,
					m,
					gm_ActiveTownIndex,
					amt
				);
			}
			if (itm != 0 && itm->home_building.s32 != 0) {
				sprintf(
					buf,
					str_Meister_s_s_kauft_fuer_li_Credits_hat_li_li_Einh,
					((char*) itm) + 0x30,
					itm->home_building.s32 + 5,
					amt * m,
					left,
					m,
					(int) (((char*) &((OBJECT_PROTOTYPE*) lpObjektePROT)[r2->type.u16]) + 1)
				);
			}
			t = amt * m;
			left -= t;
			if (itm != 0) {
				itm->ai_spending_budget = itm->ai_spending_budget - t;
			}
		i2next:
			if (m != 0 || a[0xf0] == 0) {
				ps[0] = 0;
				pi[0] = -1;
			}
			else {
				flag |= 1;
			}
		i2advance:
			ps++;
			pi++;
		} while (--cnt != 0);
	}
done:
	if (a[0xf0] != 0 && flag != 0) {
		if ((unsigned short) gm_GameTime.b < 0x14) {
			gm_AddTime(a + 0x52, 0, 0x1e, 0);
			a[0xf0] = (a[0xf0] - 1);
			return;
		}
		goto hour5;
	}
	cnt = 0;
	((HE_ACTION_RECORD*) a)->f_b0 = -1;
	pi = (int*) (a + 0xb8);
	ps = (unsigned short*) (a + 0xd0);
finalloop1:
	if (cnt < n) {
		if (ps[0] != 0) {
			((HE_ACTION_RECORD*) a)->f_b0 = pi[0];
		}
		cnt++;
		ps++;
		pi++;
		if (((HE_ACTION_RECORD*) a)->f_b0 == -1) {
			goto finalloop1;
		}
	}
	if (((HE_ACTION_RECORD*) a)->f_b0 == -1) {
		pi = (int*) (a + 0xc4);
		i = 0;
		ps = (unsigned short*) (a + 0xd6);
	finalloop2:
		if (i < n) {
			if (ps[0] != 0) {
				((HE_ACTION_RECORD*) a)->f_b0 = pi[0];
			}
			ps++;
			pi++;
			i++;
			if (((HE_ACTION_RECORD*) a)->f_b0 == -1) {
				goto finalloop2;
			}
		}
		if (((HE_ACTION_RECORD*) a)->f_b0 == -1) {
			gm_ResolveEntityById(0, (void**) &tmp, 0, ((HE_ACTION_RECORD*) a)->f_10);
			((HE_ACTION_RECORD*) a)->f_b0 = *(int*) (tmp + 1);
		}
	}
	if (a[0xf1] != 0) {
		gm_AddTime(a + 0x52, 1, 0x1e, 0);
		return;
	}
	memset(&msg, 0, sizeof(msg));
	msg.kind = 0x0f;
	msg.when = gm_GameTime;
	msg.f0c = -1;
	msg.code = 2;
	msg.f58 = ((OBJECT_INSTANCE*) pktA)->entity_id.s32;
	msg.owner = *(int*) (gm_EntitySlotTable + ((HE_ACTION_RECORD*) a)->house * 0x21c + 4);
	msg.f5c = pktB->entity_id.s32;
	msg.f60 = ((HE_ACTION_RECORD*) a)->f_b0;
	msg.fa0 = ((HE_ACTION_RECORD*) a)->serial;
	if (msg.f5c == msg.f60) {
		gm_AddTime(a + 0x52, 0, 5, 0);
		return;
	}
	((HE_ACTION_RECORD*) a)->f_ec = cm_SendCopyEntityData((char*) &msg);
	gm_AddTime(a + 0x52, 0, 10, 0);
	return;
hour5:
	gm_AddTime(a + 0x52, 0, 5, 0);
	a[0xf0] = 0;
	return;
tm1:
	gm_AddTime(a + 0x52, 0, 1, 0);
	return;
check2:
	if (((HE_ACTION_RECORD*) ent)->f_b4.s32 != ((HE_ACTION_RECORD*) a)->f_b0) {
		goto freeact;
	}
add5:
	gm_AddTime(a + 0x52, 0, 5, 0);
	return;
}
