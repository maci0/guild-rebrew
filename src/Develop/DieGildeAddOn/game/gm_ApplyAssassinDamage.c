


#include "Develop/DieGildeAddOn/game/spiel.h"
float gm_RandomFloat01(void);
float gm_ApplyEntityHealthDelta(unsigned short, int);

/* ADDRESS: GOLDDE 0x0055d8e0 */
int gm_ApplyAssassinDamage(char* a, unsigned short* b, int c)
{
	float fa;
	float fb;

	if (b != 0) {
		fa = gm_GetEntitySkill(a, 2);
		fb = gm_GetEntitySkill((char*) b, 2);
		if (gm_RandomFloat01() + (fa - fb * 0.5f) >= 1.0f) {
			gm_ApplyEntityHealthDelta(*b, (-1 - c) * 5);
			return 1;
		}
	}
	return 0;
}
