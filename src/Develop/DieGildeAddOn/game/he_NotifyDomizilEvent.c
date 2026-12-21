/* clang-format off */
#include "Develop/DieGildeAddOn/game/building_record.h"
#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */

void io_FormatTextBuffer(void*, int, void*, void*);
void he_MessageBoxQuickjump(int, int, void*, int, int, int, int, int, void*);

/* ADDRESS: GOLDDETL 0x00597cd0 */
/* ADDRESS: GOLDDE 0x005a9d00 */
void he_NotifyDomizilEvent(ENTITY_SLOT* recipient, int subject, BUILDING_RECORD* building)
{
	char t;

	t = recipient->entity_state.c;
	if (t == 6 || t == 7) {
		io_FormatTextBuffer(io_MessageFormatBuf, 0x407b, (char*) subject + 0x30, (char*) subject + 0x40);
		he_MessageBoxQuickjump(
			recipient->entity_id.s32,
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
