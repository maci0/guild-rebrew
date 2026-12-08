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
