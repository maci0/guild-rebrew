/* clang-format off */
#include "Develop/DieGildeAddOn/game/spiel.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */
int* gm_GetEquippedCombatGear(char*);

/* ADDRESS: GOLDTL 0x004ce8b0 */
/* ADDRESS: GOLDDETL 0x004bc050 */
/* ADDRESS: GOLDDE 0x004cdcf0 */
float gm_CalcCombatStrength(char* e)
{
	float mult;
	float base;
	int* p;

	mult = 0.5f;
	base = gm_GetEntitySkill(e, 3);
	p = gm_GetEquippedCombatGear(e);
	if (p != 0) {
		switch (*p) {
		case 0x158:
			mult = 1.0f;
			break;
		case 0x154:
			mult = 0.5f;
			break;
		case 0x156:
		case 0x16e:
		case 0x172:
			mult = 0.8f;
			break;
		case 0x174:
		case 0x176:
			mult = 0.9f;
			break;
		case 0x15e:
		case 0x160:
			mult = 0.7f;
			break;
		default:
			mult = 0.3f;
			break;
		}
	}
	return gm_GetEntityHealthRatio(e) * base * mult;
}
