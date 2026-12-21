/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/game/entity_slot.h"
/* clang-format on */
extern char str_empty[];

void io_FormatTextBuffer(void*, int, int);
void he_PostEntityMessage(int, int, void*, int, int, void*);

/* ADDRESS: GOLDDETL 0x00596c80 */
/* ADDRESS: GOLDDE 0x005a8cb0 */
void he_NotifyOfficeAction(ENTITY_SLOT* setter, ENTITY_SLOT* recipient)
{
	char t;

	t = recipient->entity_state.c;
	if (t == 6 || t == 7) {
		io_FormatTextBuffer(io_MessageFormatBuf, 0x20bb, setter->entity_index.u16);
		he_PostEntityMessage(recipient->entity_id.s32, -1, io_MessageFormatBuf, 0, 0x5fd, str_empty);
	}
}
