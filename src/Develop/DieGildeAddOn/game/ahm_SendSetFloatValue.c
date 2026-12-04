#include <string.h>

#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
int __cdecl cm_RequestAhmCommand(int*);

/* ADDRESS: GOLDDE 0x004daf20 */
int __cdecl ahm_SendSetFloatValue(ENTITY_SLOT* object, int value)
{
	int buf[6];

	if (ahm_CheckFlag(object) == 0) {
		return -1;
	}
	memset(buf, 0, sizeof(buf));
	buf[0] = 0x61536d53;
	buf[1] = object->entity_id.s32;
	buf[4] = value;
	return cm_RequestAhmCommand(buf);
}
