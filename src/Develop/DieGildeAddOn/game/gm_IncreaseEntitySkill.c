#include "Develop/DieGildeAddOn/command/command.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
static const float g_665368 = 42.0f;

float gm_RandomFloat01(void);

/* ADDRESS: GOLDDETL 0x005be4e0 */
/* ADDRESS: GOLDDE 0x005d08c0 */
int gm_IncreaseEntitySkill(unsigned char* e, int idx)
{
	int cur;
	unsigned char add;
	float t1;
	float t2;

	if (idx >= 5 || e[idx + 0x80] >= 252.0f) {
		return 0;
	}
	{
		t1 = (252.0f - e[idx + 0x80]) * 0.003968254f;
		t2 = t1;
		t2 *= 0.6f;
		t2 += 0.2f;
		add = ((gm_RandomFloat01() * t2 + (1.0f - t2)) * g_665368 * t1 + 1.0f);
		cur = e[idx + 0x80];
		if (add + cur > 252.0f) {
			add = (252.0f - cur);
		}
		if (add != 0) {
			cm_RequestModifyEntityLevel(*(int*) (e + 4), idx, add);
		}
	}
	return 1;
}
