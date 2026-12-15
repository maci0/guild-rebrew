#include "Develop/DieGildeAddOn/game/client_method_registry.h"

typedef struct Rate {
	float f;
	int x4;
	int x8;
} Rate;

typedef struct Actor {
	char pad0[0x90];
	Rate rate[13];
	char pad12c[4];
	unsigned char kind;
	char pad131[0x218 - 0x131];
	unsigned char flags;
} Actor;

extern AM_METHOD am_Methods[];

/* ADDRESS: GOLDTL 0x004a4550 */
/* ADDRESS: GOLD 0x004a4ae0 */
/* ADDRESS: GOLDDE 0x00492f50 */
int ai_CalculateMatchingMethodEffects(
	float* s1,
	float* s2,
	int idx,
	void* actor,
	int unused,
	void* firstResult,
	void* secondResult
)
{
	Actor* e = actor;
	AM_METHOD* t;
	float k;
	int found;
	int i;

	*s1 = 0;
	*s2 = 0;
	t = &am_Methods[idx];
	if (t->flags & e->flags) {
		k = 40.0f;
		found = 1;
	}
	else {
		k = 50.0f;
		found = 0;
	}
	for (i = 0; !found && i < 4; i++) {
		if (t->effects[i].type == e->kind && t->effects[i].value > 0.0f) {
			found = 1;
		}
	}
	for (i = 0; !found && i < 4; i++) {
		if (t->other_effects[i].type == e->kind && t->other_effects[i].value > 0.0f) {
			found = 1;
		}
	}
	for (i = 0; i < 4; i++) {
		*s1 += t->effects[i].type == e->kind ? t->effects[i].value / k * e->rate[t->effects[i].type].f : 0.0f;
		*s2 += t->other_effects[i].type == e->kind ? t->other_effects[i].value / k * e->rate[t->other_effects[i].type].f
												   : 0.0f;
	}
	return found;
}
