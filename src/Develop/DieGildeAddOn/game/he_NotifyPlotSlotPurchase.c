/* clang-format off */
#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */
extern char str_empty[];

void io_FormatTextBuffer(void*, int, int, int, int);
void he_PostEntityMessage(int, int, void*, int, int, void*);

/* ADDRESS: GOLDDETL 0x00596c20 */
/* ADDRESS: GOLDDE 0x005a8c50 */
void he_NotifyPlotSlotPurchase(ENTITY_SLOT* buyer, ENTITY_SLOT* recipient, int building, int slotInfo)
{
	char t;

	t = recipient->entity_state.c;
	if (t == 6 || t == 7) {
		io_FormatTextBuffer(io_MessageFormatBuf, 0x20bc, buyer->entity_index.u16, building, slotInfo);
		he_PostEntityMessage(recipient->entity_id.s32, -1, io_MessageFormatBuf, 0, 0x5ff, str_empty);
	}
}
