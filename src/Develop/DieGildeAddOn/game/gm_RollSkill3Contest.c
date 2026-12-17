/* clang-format off */
#include "Develop/DieGildeAddOn/game/spiel.h"
/* clang-format on */
/* declared float here: the float return is what gives fcomp m32 against p */
float gm_RandomFloat01(void);

/* ADDRESS: GOLDTL 0x004931a0 */
int gm_RollSkill3Contest(char* a, char* b)
{
	double da;
	float p;

	da = gm_GetEntitySkill(a, 3);
	p = (da - gm_GetEntitySkill(b, 3) * 0.5 + 0.1f);
	if (gm_RandomFloat01() > p) {
		return 0;
	}
	return 1;
}
