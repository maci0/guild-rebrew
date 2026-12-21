/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"

#include "Develop/DieGildeAddOn/game/he_action_record.h"
/* clang-format on */
/* ADDRESS: GOLD 0x005414b0 */
/* ADDRESS: GOLDTL 0x00549330 */
/* ADDRESS: GOLDDETL 0x0052f870 */
/* ADDRESS: GOLDDE 0x00541250 */
void he_SetActionSubject(char* p, int slotId)
{
	((HE_ACTION_RECORD*) p)->house = slotId;
	if (slotId != 0xffff) {
		((HE_ACTION_RECORD*) p)->owner = *(int*) (gm_EntityIdField + slotId * 540);
		return;
	}
	((HE_ACTION_RECORD*) p)->owner = -1;
}
