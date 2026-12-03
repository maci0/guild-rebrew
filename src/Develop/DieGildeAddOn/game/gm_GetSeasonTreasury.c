#include "Develop/DieGildeAddOn/game/game_data.h"



#include "Develop/DieGildeAddOn/game/object_instance.h"
OBJECT_INSTANCE* __cdecl gm_QueryEntities(int, int, int, ...);

/* ADDRESS: GOLDDE 0x004f80b0 */
int __cdecl gm_GetSeasonTreasury(char* entity, char season)
{
	int result;
	OBJECT_INSTANCE* r;

	result = 0;
	r = gm_QueryEntities(*(int*) (entity + 0x178), 1, result, (int) (unsigned short) ((int*)g_8680b4)[season * 189]);
	if (r) {
		result = r->f_e;
	}
	return result;
}
