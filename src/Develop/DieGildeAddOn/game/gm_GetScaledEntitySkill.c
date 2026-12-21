extern float flt_252_0;

#include "Develop/DieGildeAddOn/game/spiel.h"

/* ADDRESS: GOLDDETL 0x004f2fd0 */
/* ADDRESS: GOLDDE 0x00504e00 */
int gm_GetScaledEntitySkill(char* entity, int index)
{
	return (gm_GetEntitySkill(entity, index) * flt_252_0);
}
