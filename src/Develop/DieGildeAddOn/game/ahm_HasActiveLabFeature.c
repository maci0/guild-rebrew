


#include "Develop/DieGildeAddOn/game/object_instance.h"
#include "Develop/DieGildeAddOn/game/building_record.h"
OBJECT_INSTANCE* __cdecl gm_QueryEntities(int, int, int, ...);

/* ADDRESS: GOLDDE 0x0055c3d0 */
int __cdecl ahm_HasActiveLabFeature(char* e, unsigned short t)
{
	OBJECT_INSTANCE* r;

	if (t == 0x24b || t == 0x256 || t == 0x266) {
		r = gm_QueryEntities(((BUILDING_RECORD*) e)->f_5d.s32, 2, 6, 0, t);
		if (r != 0 && r->f_1c.s32 > 0) {
			return 1;
		}
	}
	return 0;
}
