#include "Develop/DieGildeAddOn/game/method_ids.h"
#include "Develop/DieGildeAddOn/game/client_method_result.h"
#include "Develop/DieGildeAddOn/game/client_method_selector.h"

#include "Develop/DieGildeAddOn/game/entity_record.h"


#include "Develop/DieGildeAddOn/game/client_method_registry.h"
#include "Develop/DieGildeAddOn/game/game_data.h"


extern AM_METHOD am_Methods[];


/* ADDRESS: GOLDDE 0x00483ec0 */
int ai_SelectBestMethod(int who, int idx, int arg, void *out1_p, void *out2_p)
{
	AM_METHOD_RESULT *out1;
	AM_METHOD_RESULT *out2;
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
	ENTITY_RECORD *me;
	AM_METHOD *pl;
	int r;

	out1 = out1_p;
	out2 = out2_p;

	best1 = -1e30f;
	best2 = -1e30f;
	res1 = 0;
	res2 = 0;
	primaryFirst.type = 0;
	secondaryFirst.type = 0;
	me = ((ENTITY_RECORD*)&((ENTITY_RECORD_VIEW*)gm_EntitySlotTable)[idx]);
	primarySecond.type = 0;
	secondarySecond.type = 0;
	if (ai_IsMethodActive(who) != 0) {
		return 0;
	}
	if (me->active_flag == 0) {
		me->active_flag = 1;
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
			((int (*)(float *, float *, int, ENTITY_RECORD *, int, AM_METHOD_RESULT *, AM_METHOD_RESULT *)) pl->score)(&s1, &s2, i, me, arg, &p1, &p2);
		}
		if (s1 >= best1 || s2 >= best2) {
			if (pl->start != 0) {
				r = ((int (*)(int, ENTITY_RECORD *, int, AM_METHOD_RESULT *, AM_METHOD_RESULT *)) pl->start)(who, me, arg, &p1, &p2);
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

#include <string.h>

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

unsigned short gm_RandomMod(int n);
unsigned short* gm_QueryEntities(int container_id, int arg_count, ...);

/* ADDRESS: GOLDTL 0x0049cd00 */
/* ADDRESS: GOLD 0x0049d2c0 */
/* ADDRESS: GOLDDE 0x0048b740 */
int ai_StartAnschwaerzen(int a1, char* ent, int a3, Blk24* o1, Blk24* o2)
{
	Blk24 b1;
	Blk24 b2;
	int r;

	(void) a1;
	if (a3 != 0 || ((*(int*) (ent + 0x1e8) & 0x200) && gm_RandomMod(8) != 0)) {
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
