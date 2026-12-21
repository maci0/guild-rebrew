/* clang-format off */
#include "Develop/DieGildeAddOn/game/building_record.h"
#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */
char he_DomizilNotifyKey[] = "_NACHRICHTEN_DOMIZIL_04";

void io_FormatTextBuffer(void*, int, void*, void*, void*);
void he_MessageBoxQuickjump(int, int, void*, int, int, int, int, int, void*);

/* ADDRESS: GOLDDETL 0x00597c70 */
/* ADDRESS: GOLDDE 0x005a9ca0 */
void he_NotifyDomizilAccident(ENTITY_SLOT* entity, int actor, BUILDING_RECORD* building)
{
	char kind;

	kind = entity->entity_state.c;
	if (kind == 6 || kind == 7) {
		io_FormatTextBuffer(io_MessageFormatBuf, 0x407a, (char*) actor + 0x30, (char*) actor + 0x40, building);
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
