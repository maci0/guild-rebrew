/* clang-format off */
#include "Develop/DieGildeAddOn/game/entity_record.h"


#include "Develop/DieGildeAddOn/game/game_player.h"
/* clang-format on */

void cm_RequestChangeBits(int, int, int, int, int);
void cm_RequestTransferCurrencyNoKill(int, int, int, int);

/* ADDRESS: GOLDDETL 0x00565bf0 */
/* ADDRESS: GOLDDE 0x005775c0 */
void d2_GrantTutorialCh5Reward(int a)
{
	char* p;

	p = ((char*) &((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[gm_LocalPlayerSlot]);
	if (a == 0) {
		cm_RequestChangeBits(*&((ENTITY_RECORD_VIEW*) p)->entity_id, 0x1c8, 4, 0x4000, 0);
		cm_RequestTransferCurrencyNoKill(*&((ENTITY_RECORD_VIEW*) p)->entity_id, -1, 0, 0x3e80);
	}
}
