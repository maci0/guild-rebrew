/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/game/entity_slot.h"
/* clang-format on */
extern char str_empty[];

void io_FormatTextBuffer(void*, int, int, int, int, int);
void he_PostEntityMessage(int, int, void*, int, int, void*);

/* ADDRESS: GOLDDETL 0x00597750 */
/* ADDRESS: GOLDDE 0x005a9780 */
void he_NotifyContractBatch(void* recipient, int sourceName, int count, int total)
{
	char t;

	t = *((char*) recipient + 2);
	if (t == 6 || t == 7) {
		io_FormatTextBuffer(io_MessageFormatBuf, 0x4151, sourceName, count, count != 1 ? 0x4153 : 0x4152, total);
		he_PostEntityMessage(((ENTITY_SLOT*) recipient)->entity_id.s32, -1, io_MessageFormatBuf, 0, 0x5fc, str_empty);
	}
}
