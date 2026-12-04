#include "Develop/DieGildeAddOn/command/command.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
extern float g_66413c;
extern float flt_inv_252;
extern float g_6629d0;
extern float flt_1_0;
extern float g_665368;

float __cdecl gm_RandomFloat01(void);

/* ADDRESS: GOLDDE 0x005be4e0 */
int __cdecl gm_IncreaseEntitySkill(unsigned char* e, int idx)
{
	int cur;
	unsigned char add;
	float t1;
	float t2;

	if (idx >= 5 || e[idx + 0x80] >= g_66413c) {
		return 0;
	}
	{
		t1 = (g_66413c - e[idx + 0x80]) * flt_inv_252;
		t2 = t1;
		t2 *= 0.6f;
		t2 += g_6629d0;
		add = ((gm_RandomFloat01() * t2 + (1.0f - t2)) * g_665368 * t1 + 1.0f);
		cur = e[idx + 0x80];
		if (add + cur > g_66413c) {
			add = (g_66413c - cur);
		}
		if (add != 0) {
			cm_RequestModifyEntityLevel(*(int*) (e + 4), idx, add);
		}
	}
	return 1;
}
