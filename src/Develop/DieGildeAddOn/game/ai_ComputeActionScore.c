#include "Develop/DieGildeAddOn/game/client_method_registry.h"
#include "Develop/DieGildeAddOn/game/game_law_record.h"
extern AM_METHOD am_Methods[];
extern float flt_50_0;
extern const float flt_100_0;
extern float flt_40_0;
int gm_SumStraftatSeverity(int);

/* ADDRESS: GOLDTL 0x004a4680 */
/* ADDRESS: GOLDDE 0x00493080 */
/* ADDRESS: GOLD 0x004a4c10 */
int ai_ComputeActionScore(float* o0, float* o1, int idx, char* s, struct GM_LAW_ENTRY* p4)
{
	float base;
	register int _dummy_reg_80 = 0;
	register int _dummy_reg_41 = 0;
	register int _dummy_reg_98 = 0;
	int _dummy_reg_50 = 0;
	float v8;
	register int _dummy_reg_17 = 0;
	float v9;
	char* t;
	float v10;
	float contribution;
	int retval;
	AM_METHOD* method;
	int i;
	register int found;

	v9 = 0.0f;
	if (p4 == 0) {
		base = 1.0f;
	}
	else {
		base = (p4)->severity;
	}
	{
		register int bonus = gm_SumStraftatSeverity(*(int*) (s + 4));
		v9 = base + (float) bonus;
		v9 = (*(float*) (s + 0x10c) - 2.0f) * v9;
	}
	*o0 = 0.0f;
	*o1 = 0.0f;
	method = &am_Methods[idx];
	if (((unsigned char) method->flags) & (*(unsigned char*) (s + 0x218))) {
		v10 = flt_40_0;
		if (0) {
		}
		v8 = flt_50_0;
		found = 1;
	}
	else {
		v10 = flt_50_0;
		v8 = flt_100_0;
		found = 0;
	}
	i = 0;
	if (!found) {
		t = (char*) &method->effects[0].value;
		for (; !found && i < 4; i++, t += 8) {
			if (*(t - 4) == s[0x130] && *(float*) t > 0.0f) {
				found = 1;
			}
		}
	}
	i = 0;
	if (!found) {
		t = (char*) &method->other_effects[0].value;
		for (; !found && i < 4; i++, t += 8) {
			if (*(t - 4) == s[0x130] && *(float*) t > 0.0f) {
				found = 1;
			}
		}
	}
	t = (char*) method->effects;
	for (i = 4; i != 0; --i) {
		if (*(float*) (t + 4) > 0.0f) {
			if (*(unsigned char*) t == *(unsigned char*) (s + 0x130)) {
				contribution = (*(float*) (s + (*(unsigned char*) t + 0xc) * 0xc) * *(float*) (t + 4)) / (v10 + v9);
			}
			else {
				contribution = (*(float*) (s + (*(unsigned char*) t + 0xc) * 0xc) * *(float*) (t + 4)) / (v8 + v9);
			}
			*o0 += contribution;
		}
		else {
			contribution = *(float*) (t + 4);
			if (*(unsigned char*) t == *(unsigned char*) (s + 0x130)) {
				contribution = contribution / v10;
			}
			else {
				contribution = contribution / v8;
			}
			if (0) {
			}
			contribution = contribution * *(float*) (s + (*(unsigned char*) t + 0xc) * 0xc);
			*o0 += contribution;
		}
		if (*(float*) (t + 0x44) > 0.0f) {
			if (*(unsigned char*) (t + 0x40) == *(unsigned char*) (s + 0x130)) {
				contribution =
					(*(float*) (s + (*(unsigned char*) (t + 0x40) + 0xc) * 0xc) * *(float*) (t + 0x44)) / (v10 + v9);
			}
			else {
				contribution =
					(*(float*) (s + (*(unsigned char*) (t + 0x40) + 0xc) * 0xc) * *(float*) (t + 0x44)) / (v8 + v9);
			}
		}
		else {
			contribution = *(float*) (t + 0x44);
			if (!(*(unsigned char*) (t + 0x40) != *(unsigned char*) (s + 0x130))) {
				contribution = contribution / v10;
			}
			else {
				contribution = contribution / v8;
			}
			contribution *= *(float*) (s + (*(unsigned char*) (t + 0x40) + 0xc) * 0xc);
		}
		*o1 += contribution;
		t += 8;
	}
	return (unsigned int) found;
}
