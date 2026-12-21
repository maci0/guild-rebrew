#include "Develop/DieGildeAddOn/game/object_instance.h"
OBJECT_INSTANCE* gm_QueryEntities(int, int, int, int);
int gm_LookupSpecialObject(int);

/* ADDRESS: GOLDDETL 0x005a84f0 */
/* ADDRESS: GOLDDE 0x005ba6b0 */
int gm_HasActiveSpecialObject(char* entity, int objId)
{
	OBJECT_INSTANCE* match;

	match = gm_QueryEntities(*(int*) (entity + 0x178), 1, 0, objId);
	if (match != 0) {
		if (gm_LookupSpecialObject(match->type.u16) != 0) {
			if (match->f_21.s32 != 0) {
				return 1;
			}
		}
	}
	return 0;
}
