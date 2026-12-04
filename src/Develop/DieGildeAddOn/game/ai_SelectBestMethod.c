

// SIZE 0x18
#include "Develop/DieGildeAddOn/game/method_ids.h"
typedef struct {
	unsigned char valid;
	char pad1[3];
	int v[5];
} Pos;

#include "Develop/DieGildeAddOn/game/entity_record.h"








#include "Develop/DieGildeAddOn/game/client_method_registry.h"











extern char am_Methods[];

int __cdecl ai_IsMethodActive(int);
void __cdecl ai_PushActiveMethod(int);
void __cdecl ai_PopActiveMethod(void);

/* ADDRESS: GOLDDE 0x00483ec0 */
int __cdecl ai_SelectBestMethod(int who, int idx, int arg, void *out1_p, void *out2_p)
{
	Pos *out1;
	Pos *out2;
	float best1;
	float best2;
	float s1;
	float s2;
	int i;
	int res2;
	int res1;
	Pos p1;
	Pos p2;
	Pos primaryFirst;
	Pos primarySecond;
	Pos secondaryFirst;
	Pos secondarySecond;
	ENTITY_RECORD *me;
	AM_METHOD *pl;
	int r;

	out1 = out1_p;
	out2 = out2_p;

	best1 = -1e30f;
	best2 = -1e30f;
	res1 = 0;
	res2 = 0;
	primaryFirst.valid = 0;
	secondaryFirst.valid = 0;
	me = ((ENTITY_RECORD*)&((ENTITY_RECORD_VIEW*)gm_EntitySlotTable)[idx]);
	primarySecond.valid = 0;
	secondarySecond.valid = 0;
	if (ai_IsMethodActive(who) != 0) {
		return 0;
	}
	if (me->unk_218 == 0) {
		me->unk_218 = 1;
	}
	for (i = 0; i < 73; i++) {
		pl = &((AM_METHOD*)am_Methods)[i];
		if (pl->type == am_METHOD_NONE || pl->type == me->unk_132 || ai_IsMethodActive(pl->type) != 0) {
			continue;
		}
		ai_PushActiveMethod(pl->type);
		p1 = *out1;
		p2 = *out2;
		if (pl->score != 0) {
			((void (__cdecl *)(float *, float *, int, ENTITY_RECORD *, int, Pos *, Pos *)) pl->score)(&s1, &s2, i, me, arg, &p1, &p2);
		}
		if (s1 >= best1 || s2 >= best2) {
			if (pl->start != 0) {
				r = ((int (__cdecl *)(int, ENTITY_RECORD *, int, Pos *, Pos *)) pl->start)(who, me, arg, &p1, &p2);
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
