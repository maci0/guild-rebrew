#include "Develop/DieGildeAddOn/command/command.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
extern float flt_252_0;
extern float flt_inv_252;
extern float g_665368;

float gm_RandomFloat01(void);

/* ADDRESS: GOLDDETL 0x005be4e0 */
/* ADDRESS: GOLDDE 0x005d08c0 */
int gm_IncreaseEntitySkill(unsigned char* e, int idx)
{
	int cur;
	unsigned char add;
	float t1;
	float t2;

	if (idx >= 5 || e[idx + 0x80] >= flt_252_0) {
		return 0;
	}
	{
		t1 = (flt_252_0 - e[idx + 0x80]) * flt_inv_252;
		t2 = t1;
		t2 *= 0.6f;
		t2 += 0.2f;
		add = ((gm_RandomFloat01() * t2 + (1.0f - t2)) * g_665368 * t1 + 1.0f);
		cur = e[idx + 0x80];
		if (add + cur > flt_252_0) {
			add = (flt_252_0 - cur);
		}
		if (add != 0) {
			cm_RequestModifyEntityLevel(*(int*) (e + 4), idx, add);
		}
	}
	return 1;
}
