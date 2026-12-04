


extern float flt_0_0125;
#include "Develop/DieGildeAddOn/game/game_data.h"

int __cdecl gm_QueryEntities(int a, int b, int c, int d, int e);

/* ADDRESS: GOLDDE 0x004e0830 */
float __cdecl gv_CalcSeanceBonus(char* p)
{
	float v;

	v = 0.0f;
	if (gm_QueryEntities(*(int*) (p + 0x5d), 2, 6, 0, 0x20f)) {
		v = 30.0f;
	}
	if (gm_QueryEntities(*(int*) (p + 0x5d), 2, 6, 0, 0x21f)) {
		v = v + 10.0f;
	}
	if (gm_QueryEntities(*(int*) (p + 0x5d), 2, 6, 0, 0x222)) {
		v = v + 15.0f;
	}
	if (gm_QueryEntities(*(int*) (p + 0x5d), 2, 6, 0, 0x223)) {
		v = v + 25.0f;
	}
	return v * 0.0125f * flt_0_5 + 0.5f;
}
