/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/game/entity_slot.h"
/* clang-format on */
extern char str_empty[];

void io_FormatTextBuffer(void*, int, ...);
void he_PostEntityMessage(int, int, void*, int, int, void*);

/* ADDRESS: GOLDDETL 0x00596d50 */
/* ADDRESS: GOLDDE 0x005a8d80 */
void he_NotifyAction0x35Blocked(void* firstEntity, ENTITY_SLOT* secondEntity)
{
	char t;

	t = *((char*) firstEntity + 2);
	if (t == 6 || t != 7) {
		io_FormatTextBuffer(io_MessageFormatBuf, 0x20bf);
		he_PostEntityMessage(*(int*) ((char*) firstEntity + 4), -1, io_MessageFormatBuf, 0, 0x5fb, str_empty);
	}
	t = secondEntity->entity_state.c;
	if (t == 6 || t != 7) {
		io_FormatTextBuffer(io_MessageFormatBuf, 0x20c0, *(unsigned short*) firstEntity);
		he_PostEntityMessage(secondEntity->entity_id.s32, -1, io_MessageFormatBuf, 0, 0x5fb, str_empty);
	}
}
