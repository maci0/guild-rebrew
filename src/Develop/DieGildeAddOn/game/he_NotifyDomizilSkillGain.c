/* clang-format off */
#include "Develop/DieGildeAddOn/game/building_record.h"
#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */

void io_FormatTextBuffer(void*, int, void*, void*, int);
void he_MessageBoxQuickjump(int, int, void*, int, int, int, int, int, void*);

/* ADDRESS: GOLDDETL 0x00597da0 */
/* ADDRESS: GOLDDE 0x005a9dd0 */
void he_NotifyDomizilSkillGain(ENTITY_SLOT* entity, void* actor, BUILDING_RECORD* building, int index)
{
	char t;

	t = entity->entity_state.c;
	if (t == 6 || t == 7) {
		io_FormatTextBuffer(io_MessageFormatBuf, 0x407f, (char*) actor + 0x30, (char*) actor + 0x40, 2 * index + 0x9a8);
		he_MessageBoxQuickjump(
			entity->entity_id.s32,
			-1,
			io_MessageFormatBuf,
			1,
			0x5ec,
			building->entity_id.s32,
			-1,
			0,
			he_DomizilNotifyKey
		);
	}
}
