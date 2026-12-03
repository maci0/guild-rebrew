


#include "Develop/DieGildeAddOn/game/object_instance.h"
OBJECT_INSTANCE* __cdecl gm_QueryEntities(int, int, int, ...);

/* ADDRESS: GOLDDE 0x0055c3d0 */
int __cdecl ahm_HasActiveLabFeature(char* e, unsigned short t)
{
	OBJECT_INSTANCE* r;

	if (t == 0x24b || t == 0x256 || t == 0x266) {
		r = gm_QueryEntities(*(int*) (e + 0x5d), 2, 6, 0, t);
		if (r != 0 && r->f_1c.s32 > 0) {
			return 1;
		}
	}
	return 0;
}
