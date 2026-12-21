/* clang-format off */
#include "Develop/client_types.h"
#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */
extern pos14_7f4c00 gm_GameTime;
extern char str_empty[];

void io_FormatTextBuffer(void*, int, int, int, int, int, int);
void he_PostEntityMessage(int, int, void*, int, int, void*);

/* ADDRESS: GOLDDETL 0x00596b50 */
/* ADDRESS: GOLDDE 0x005a8b80 */
void he_NotifyAblassPurchase(void* entity, ENTITY_SLOT* recipient, int church, int payout, int cost)
{
	char t;
	int tag;

	t = recipient->entity_state.c;
	if (t == 6 || t == 7) {
		if (recipient->side.c == 0) {
			tag = 0x20b7;
		}
		else {
			tag = ((*(int*) &gm_GameTime) >= 0x75) ? 0x20b9 : 0x20b8;
		}
		io_FormatTextBuffer(io_MessageFormatBuf, 0x20b6, *(unsigned short*) entity, church, cost, payout, tag);
		he_PostEntityMessage(recipient->entity_id.s32, -1, io_MessageFormatBuf, 0, 0x5ff, str_empty);
	}
}
