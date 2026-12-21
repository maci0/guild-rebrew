/* clang-format off */
#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */
extern char str_empty[];
/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_player.h"
/* clang-format on */

void io_FormatTextBuffer(void*, int, ...);
void he_PostEntityMessage(int, int, void*, int, int, void*);

/* ADDRESS: GOLDDETL 0x00597300 */
/* ADDRESS: GOLDDE 0x005a9330 */
void amt_NotifyOfficeSwap(ENTITY_SLOT* first, ENTITY_SLOT* second, ENTITY_SLOT* third)
{
	if (second->entity_state.c == 6) {
		io_FormatTextBuffer(io_MessageFormatBuf, 0x1dcc, first->entity_index.u16, third->entity_index.u16);
		he_PostEntityMessage(second->entity_id.s32, -1, io_MessageFormatBuf, 0, 0x5fd, str_empty);
		return;
	}
	if (third->entity_state.c == 6) {
		io_FormatTextBuffer(io_MessageFormatBuf, 0x1dcc, first->entity_index.u16, second->entity_index.u16);
		he_PostEntityMessage(third->entity_id.s32, -1, io_MessageFormatBuf, 0, 0x5fd, str_empty);
		return;
	}
	if (first->entity_state.c != 6) {
		io_FormatTextBuffer(
			io_MessageFormatBuf,
			0x1dcd,
			first->entity_index.u16,
			second->entity_index.u16,
			third->entity_index.u16
		);
		he_PostEntityMessage(
			*(int*) (gm_EntityIdField + 540 * *(unsigned short*) ((char*) &gm_LocalPlayerSlot)),
			-1,
			io_MessageFormatBuf,
			0,
			0x5fe,
			str_empty
		);
	}
}
unsigned char _dpad_774a80[2200];
