/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/game/entity_slot.h"
/* clang-format on */
char str_NACHRICHTEN_HS_46[] = "_NACHRICHTEN_HS_46";

void io_FormatTextBuffer(void*, int, int);
void he_PostEntityMessage(int, int, void*, int, int, void*);

/* ADDRESS: GOLDDETL 0x00597140 */
/* ADDRESS: GOLDDE 0x005a9170 */
void he_NotifyCrimeRecorded(ENTITY_SLOT* offender, ENTITY_SLOT* recipient)
{
	char t;

	t = recipient->entity_state.c;
	if (t == 6 || t == 7) {
		io_FormatTextBuffer(io_MessageFormatBuf, 0x20c6, offender->entity_index.u16);
		he_PostEntityMessage(recipient->entity_id.s32, -1, io_MessageFormatBuf, 0, 0x5fa, str_NACHRICHTEN_HS_46);
	}
}
