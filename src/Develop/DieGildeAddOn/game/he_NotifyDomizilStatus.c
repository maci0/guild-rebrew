/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/game/building_record.h"
#include "Develop/DieGildeAddOn/game/entity_slot.h"
/* clang-format on */
char str_NACHRICHTEN_DOMIZIL_12[] = "_NACHRICHTEN_DOMIZIL_12";

void io_FormatTextBuffer(void*, int, void*, int);
void he_MessageBoxQuickjump(int, int, void*, int, int, int, int, int, void*);

/* ADDRESS: GOLDDETL 0x00597e10 */
/* ADDRESS: GOLDDE 0x005a9e40 */
void he_NotifyDomizilStatus(void* recipient, void* subject, int variant)
{
	io_FormatTextBuffer(io_MessageFormatBuf, 0x4070, subject, variant + 0x4071);
	he_MessageBoxQuickjump(
		((ENTITY_SLOT*) recipient)->entity_id.s32,
		-1,
		io_MessageFormatBuf,
		1,
		0x5ec,
		((BUILDING_RECORD*) subject)->entity_id.s32,
		-1,
		0,
		str_NACHRICHTEN_DOMIZIL_12
	);
}
