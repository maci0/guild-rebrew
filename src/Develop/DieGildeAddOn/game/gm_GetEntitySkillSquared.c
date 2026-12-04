#include "Develop/DieGildeAddOn/game/game_data.h"

/* ADDRESS: GOLDTL 0x00507e50 */
float __cdecl gm_GetEntitySkillSquared(char* entity, int index)
{
	float t;

	t = gm_GetEntitySkill(entity, index);
	return t * t;
}
