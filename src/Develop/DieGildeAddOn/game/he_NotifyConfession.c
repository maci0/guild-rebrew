/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/game/entity_slot.h"
/* clang-format on */
extern char str_empty[];

void io_FormatTextBuffer(void*, int, int, int);
void he_PostEntityMessage(int, int, void*, int, int, void*);

/* ADDRESS: GOLDDETL 0x00596bd0 */
/* ADDRESS: GOLDDE 0x005a8c00 */
void he_NotifyConfession(void* entity, void* recipient, int church)
{
	char t;

	t = *((char*) recipient + 2);
	if (t == 6 || t == 7) {
		io_FormatTextBuffer(io_MessageFormatBuf, 0x20ba, *(unsigned short*) entity, church);
		he_PostEntityMessage(((ENTITY_SLOT*) recipient)->entity_id.s32, -1, io_MessageFormatBuf, 0, 0x5ec, str_empty);
	}
}
