extern float flt_252_0;

#include "Develop/DieGildeAddOn/game/spiel.h"

/* ADDRESS: GOLDDE 0x004f2fd0 */
int gm_GetScaledEntitySkill(char* a, int b)
{
	return (gm_GetEntitySkill(a, b) * flt_252_0);
}
