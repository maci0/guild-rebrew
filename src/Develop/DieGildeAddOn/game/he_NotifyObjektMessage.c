#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/game/entity_slot.h"
extern char str_empty[];



void __cdecl io_FormatTextBuffer(void*, int);
void __cdecl he_PostEntityMessage(int, int, void*, int, int, void*);

/* ADDRESS: GOLD 0x005a8e50 */
/* ADDRESS: GOLDDE 0x00596cd0 */
void __cdecl he_NotifyObjektMessage(ENTITY_SLOT* noticeEntity)
{
	char entityKind;

	entityKind = noticeEntity->entity_state.c;
	if (entityKind == 6 || entityKind == 7) {
		io_FormatTextBuffer(io_MessageFormatBuf, 0x20bd);
		he_PostEntityMessage(noticeEntity->entity_id.s32, -1, io_MessageFormatBuf, 0, 0x5ec, str_empty);
	}
}
