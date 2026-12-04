#include "Develop/DieGildeAddOn/game/building_record.h"
#include "Develop/DieGildeAddOn/game/entity_slot.h"
extern char io_MessageFormatBuf[];
extern char he_DomizilNotifyKey[];



void __cdecl io_FormatTextBuffer(void*, int, void*, void*, void*, int);
void __cdecl he_MessageBoxQuickjump(int, int, void*, int, int, int, int, int, void*);

/* ADDRESS: GOLDDE 0x00597d30 */
void __cdecl he_NotifyAlchemistDiscovery(void* entity, void* actor, void* building, void* record)
{
	char kind;

	kind = *((char*) entity + 2);
	if (kind == 6 || kind == 7) {
		io_FormatTextBuffer(io_MessageFormatBuf, 0x407c, (char*) actor + 0x30, (char*) actor + 0x40, building,
		    2 * *(unsigned short*) record + 0x9a8);
		he_MessageBoxQuickjump(((ENTITY_SLOT*) entity)->entity_id.s32, -1, io_MessageFormatBuf, 1, 0x5ec,
		    ((BUILDING_RECORD*) building)->entity_id.s32, *(int*) ((char*) record + 2), 0, he_DomizilNotifyKey);
	}
}
