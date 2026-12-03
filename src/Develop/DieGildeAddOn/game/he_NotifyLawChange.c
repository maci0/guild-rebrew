#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/game/entity_slot.h"
extern char str_empty[];
#include "Develop/DieGildeAddOn/game/game_player.h"
extern char gm_EntityIdField[];



void __cdecl io_FormatTextBuffer(void*, int, int, int);
void __cdecl he_PostEntityMessage(int, int, void*, int, int, void*);

/* ADDRESS: GOLDDE 0x005970e0 */
void __cdecl he_NotifyLawChange(ENTITY_SLOT* noticeEntity, int lawName)
{
	if (noticeEntity->entity_index.u16 != *(unsigned short*) ((char*)&gm_LocalPlayerSlot)) {
		io_FormatTextBuffer(io_MessageFormatBuf, 0x20c5, noticeEntity->entity_index.u16, lawName);
		he_PostEntityMessage(*(int*) (gm_EntityIdField + 540 * *(unsigned short*) ((char*)&gm_LocalPlayerSlot)),
		    -1, io_MessageFormatBuf, 0, 0x605, str_empty);
	}
}
