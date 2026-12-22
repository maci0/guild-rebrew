#include "Develop/DieGildeAddOn/game/client_method_registry.h"
#include "Develop/DieGildeAddOn/game/client_method_result.h"
#include "Develop/DieGildeAddOn/game/client_method_selector.h"
#include "Develop/DieGildeAddOn/game/entity_record.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/game/method_ids.h"

extern AM_METHOD am_Methods[];

/* ADDRESS: GOLDDETL 0x00483ec0 */
/* ADDRESS: GOLDDE 0x00495a50 */
int ai_SelectBestMethod(int who, int idx, int arg, void* out1_p, void* out2_p)
{
	AM_METHOD_RESULT* out1;
	AM_METHOD_RESULT* out2;
	float best1;
	float best2;
	float s1;
	float s2;
	int i;
	int res2;
	int res1;
	AM_METHOD_RESULT p1;
	AM_METHOD_RESULT p2;
	AM_METHOD_RESULT primaryFirst;
	AM_METHOD_RESULT primarySecond;
	AM_METHOD_RESULT secondaryFirst;
	AM_METHOD_RESULT secondarySecond;
	ENTITY_RECORD* me;
	AM_METHOD* pl;
	int r;

	out1 = out1_p;
	out2 = out2_p;

	best1 = -1e30f;
	best2 = -1e30f;
	res1 = 0;
	res2 = 0;
	primaryFirst.type = 0;
	secondaryFirst.type = 0;
	me = ((ENTITY_RECORD*) &((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[idx]);
	primarySecond.type = 0;
	secondarySecond.type = 0;
	if (ai_IsMethodActive(who) != 0) {
		return 0;
	}
	if (me->method_eligibility_mask == 0) {
		me->method_eligibility_mask = 1;
	}
	for (i = 0; i < 73; i++) {
		pl = &am_Methods[i];
		if (pl->type == am_METHOD_NONE || pl->type == me->saved_method || ai_IsMethodActive(pl->type) != 0) {
			continue;
		}
		ai_PushActiveMethod(pl->type);
		p1 = *out1;
		p2 = *out2;
		if (pl->score != 0) {
			((int (*)(float*, float*, int, ENTITY_RECORD*, int, AM_METHOD_RESULT*, AM_METHOD_RESULT*))
				 pl->score)(&s1, &s2, i, me, arg, &p1, &p2);
		}
		if (s1 >= best1 || s2 >= best2) {
			if (pl->start != 0) {
				r = ((int (*)(int, ENTITY_RECORD*, int, AM_METHOD_RESULT*, AM_METHOD_RESULT*))
						 pl->start)(who, me, arg, &p1, &p2);
				if (r != 0) {
					if (s1 >= best1) {
						best1 = s1;
						res1 = r;
						primaryFirst = p1;
						primarySecond = p2;
					}
					if (s2 >= best2) {
						best2 = s2;
						res2 = r;
						secondaryFirst = p1;
						secondarySecond = p2;
					}
				}
			}
		}
		ai_PopActiveMethod();
	}
	if (best1 != 0.0f && best1 >= best2) {
		*out1 = primaryFirst;
		*out2 = primarySecond;
		return res1;
	}
	*out1 = secondaryFirst;
	*out2 = secondarySecond;
	return res2;
}

#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/DieGildeAddOn/game/game_law.h"
#include "Develop/DieGildeAddOn/game/game_law_record.h"

#include <string.h>

unsigned short gm_RandomMod(int n);
unsigned short* gm_QueryEntities(int container_id, int arg_count, ...);

#ifndef REBREW_GOLD
extern float flt_0_0085;
extern float flt_0_22;
extern char* ai_FeudTargetEntity;

int gm_GetSeasonTreasury(char*, char);
int gm_CalcPersonWealth(unsigned short);
int gm_CheckPrivilege(int, char*, int*);
float gm_RandomFloat01(void);
int ai_SelectRankedCandidates(char*, int, int*, int, float, unsigned short*);
int he_HasNoActiveEvent04b(char*, char*);
int he_HasNoActiveAction0x2e(char*, char*);

typedef struct {
	char type;
	char pad[3];
	int a;
	int b;
	int pad2;
	int pad3;
	float value;
} AI_BEATUP_MSG;

#if defined(REBREW_GOLDDETL) /* German twin GOLDDETL 0x488080: addresses read from its body (D18) */
#define ADDR_F00500 0x126e900
#else
#define ADDR_F00500 0xf00500
#endif
/* ADDRESS: GOLDTL 0x00499640 */
/* ADDRESS: GOLDDETL 0x00488080 */
int ai_StartBeatUp(int unused0, char* e, int busy, AI_BEATUP_MSG* out1, AI_BEATUP_MSG* out2)
{
	int vb;
	int va;
	int idx;
	AI_BEATUP_MSG msg0;
	AI_BEATUP_MSG msg1;
	int mask;
	GM_LAW_ENTRY rec;
	int buf[0x88];
	char* entry;
	int r;
	float v;
	char kind;

	va = gm_GetSeasonTreasury(e, gm_ActiveTownIndex);
	if (busy != 0) {
		goto fail;
	}
	memset(buf, 0, sizeof(buf));
	buf[0] = 1;
	vb = ((float) gm_CalcPersonWealth(*(unsigned short*) e) * flt_0_0085);
	if ((gm_CheckPrivilege(0x1b, e, buf) & 2) != 0) {
		vb /= 2;
	}
	if (!((float) vb <= (float) va * flt_0_22)) {
		goto fail;
	}
	kind = e[2];
	if (*(int*) (e + 0x170) == 0) {
		if (kind == 3) {
			goto check_flag;
		}
		msg0.type = 5;
		msg0.a = 4;
		msg0.b = 1;
		msg1.type = 0;
		msg1.a = 0;
		msg1.b = 0;
	}
	else {
		if (kind == 3) {
			goto check_flag;
		}
		goto query;
	check_flag:
		if ((*(unsigned char*) (e + 0x1e8) & 2) == 0) {
			return 0;
		}
		goto main_lbl;
	query:
		if (gm_QueryEntities(*(int*) (*(char**) (e + 0x170) + 0x5d), 2, 6, 0, 0x14) == 0) {
			msg0.type = 2;
			msg0.a = 0x14;
			msg0.b = 1;
			msg0.value = flt_0_22;
			msg1.type = 4;
			msg1.b = 1;
			msg1.a = *(int*) (*(char**) (e + 0x170) + 1);
		}
		else {
			goto main_lbl;
		}
	}
send:
	r = ai_SelectBestMethod(0x18, *(unsigned short*) e, 1, &msg0, &msg1);
	if (r == 0) {
		goto ret_r;
	}
	*out1 = msg0;
	*out2 = msg1;
	return r;
fail:
	return 0;
main_lbl:
	gm_GetLawEntry(0x15, &rec);
	if (rec.value != 0) {
		if (gm_RandomMod(3) == 0 && ai_FeudTargetEntity == 0) {
			goto fail;
		}
	}
	if (*(char*) out1 != 0) {
		goto fail;
	}
	mask = ADDR_F00500;
	v = (float) (gm_RandomMod(0x20) & 0xffff) + 32.0f;
	if (ai_SelectRankedCandidates(e, 1, &mask, 0, v, (unsigned short*) &idx) == 0) {
		goto fail;
	}
	entry = (char*) gm_EntitySlotTable + (idx & 0xffff) * sizeof(ENTITY_SLOT);
	if (*(int*) (entry + 0x194) < 2) {
		goto fail;
	}
	v = gm_CalcSkillDuelScore(e, entry, 3);
	if (gm_RandomFloat01() + v >= 1.0f) {
		goto he_checks;
	}
	if (1) {
		msg0.type = 0x0e;
		msg0.a = 3;
		msg0.b = 1;
		msg0.value = 0.0f;
		msg1.type = 0;
		msg1.a = 0;
		msg1.b = 0;
		r = ai_SelectBestMethod(0x18, *(unsigned short*) e, 0, &msg0, &msg1);
		if (r == 0) {
			goto ret_r;
		}
		goto copy_out;
	}
he_checks:
	if (he_HasNoActiveEvent04b(entry, e) == 0) {
		goto fail;
	}
	if (he_HasNoActiveAction0x2e(entry, e) != 0) {
		goto he_success;
	}
	goto fail;
he_success:
	out1->type = 7;
	out1->a = *(int*) (entry + 4);
	out1->value = (rec.value * 2 + 1);
	out1->pad3 = vb;
	out1->b = 1;
	return 0x18;
copy_out:
	*out1 = msg0;
	*out2 = msg1;
	return r;
ret_r:
	return r;
}
#endif

typedef struct Blk24 {
	unsigned char kind;
	char pad1[3];
	int a;
	int b;
	int c;
	int d;
	float f;
} Blk24;
/* SIZE 0x18 */

/* ADDRESS: GOLDTL 0x0049cd00 */
/* ADDRESS: GOLD 0x0049d2c0 */
/* ADDRESS: GOLDDETL 0x0048b740 */
/* ADDRESS: GOLDDE 0x0049d2d0 */
int ai_StartAnschwaerzen(int unused_method, char* ent, int selection_mode, Blk24* o1, Blk24* o2)
{
	Blk24 b1;
	Blk24 b2;
	int r;

	(void) unused_method;
	if (selection_mode != 0 || ((*(int*) (ent + 0x1e8) & 0x200) && gm_RandomMod(8) != 0)) {
		return 0;
	}
	if (*(char**) (ent + 0x170) == 0 && *(unsigned char*) (ent + 2) != 3) {
		b1.kind = 5;
		b1.a = 4;
		b1.b = 1;
		b2.kind = 0;
		b2.a = 0;
		b2.b = 0;
		r = ai_SelectBestMethod(0x28, *(unsigned short*) ent, 1, &b1, &b2);
		if (r != 0) {
			*o1 = b1;
			*o2 = b2;
		}
		return r;
	}
	if (*(unsigned char*) (ent + 2) == 3) {
		if ((*(int*) (ent + 0x1e8) & 4) == 0) {
			return 0;
		}
		goto fill;
	}
	if (gm_QueryEntities(*(int*) (*(char**) (ent + 0x170) + 0x5d), 2, 6, 0, 0x15) == 0) {
		b1.kind = 2;
		b1.a = 0x15;
		b1.b = 1;
		b1.f = 0.44f;
		b2.kind = 4;
		b2.a = *(int*) (*(char**) (ent + 0x170) + 1);
		b2.b = 1;
		r = ai_SelectBestMethod(0x28, *(unsigned short*) ent, 1, &b1, &b2);
		if (r != 0) {
			*o1 = b1;
			*o2 = b2;
		}
		return r;
	}
fill:
	memset(&b1, 0, sizeof(b1));
	memset(&b2, 0, sizeof(b2));
	if (ai_SelectAnschwaerzenTargets((short*) ent, (int) &b1, (char*) &b2) == 0) {
		return 0;
	}
	memcpy(o1, &b1, sizeof(b1));
	memcpy(o2, &b2, sizeof(b2));
	return 0x2a;
}
