/* clang-format off */
#include "Develop/DieGildeAddOn/game/entity_record.h"
#include "Develop/DieGildeAddOn/game/game_player.h"
/* clang-format on */

void cm_RequestTransferCurrencyNoKill(int, int, int, int);

/* ADDRESS: GOLDDETL 0x005656d0 */
/* ADDRESS: GOLDDE 0x005770a0 */
void d2_GrantTutorialGold(int a)
{
	if (a == 0) {
		cm_RequestTransferCurrencyNoKill(
			*&((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[gm_LocalPlayerSlot].entity_id,
			-1,
			0,
			0x2bc0
		);
	}
}
