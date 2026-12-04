#include "Develop/DieGildeAddOn/game/building_record.h"
#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
char he_DomizilNotifyKey[] = "_NACHRICHTEN_DOMIZIL_04";


void __cdecl io_FormatTextBuffer(void*, int, void*, void*, void*);
void __cdecl he_MessageBoxQuickjump(int, int, void*, int, int, int, int, int, void*);

/* ADDRESS: GOLDDE 0x00597c70 */
void __cdecl he_NotifyDomizilAccident(ENTITY_SLOT* entity, int actor, BUILDING_RECORD* building)
{
	char kind;

	kind = entity->entity_state.c;
	if (kind == 6 || kind == 7) {
		io_FormatTextBuffer(io_MessageFormatBuf, 0x407a, (char*) actor + 0x30, (char*) actor + 0x40, building);
		he_MessageBoxQuickjump(entity->entity_id.s32, -1, io_MessageFormatBuf, 1, 0x5ec,
		    building->entity_id.s32, -1, 0, he_DomizilNotifyKey);
	}
}
