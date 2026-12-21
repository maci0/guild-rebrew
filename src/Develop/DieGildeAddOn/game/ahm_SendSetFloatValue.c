/* clang-format off */
#include <string.h>

#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/game/alchemy_command_tags.h"
/* clang-format on */
int cm_RequestAhmCommand(int*);

/* ADDRESS: GOLDDETL 0x004daf20 */
/* ADDRESS: GOLDDE 0x004ecd50 */
int ahm_SendSetFloatValue(ENTITY_SLOT* object, int value)
{
	int buf[6];

	if (ahm_CheckFlag(object) == 0) {
		return -1;
	}
	memset(buf, 0, sizeof(buf));
	buf[0] = ahm_ACCUMULATE_CLAMPED_VALUE;
	buf[1] = object->entity_id.s32;
	buf[4] = value;
	return cm_RequestAhmCommand(buf);
}
