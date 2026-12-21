/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_player.h"
#include "Develop/DieGildeAddOn/game/game_data.h"

#include "Develop/DieGildeAddOn/game/he_message_header.h"
/* clang-format on */
void cm_SendCopyEntityData(char*);

/* ADDRESS: GOLDDETL 0x0052f630 */
/* ADDRESS: GOLD 0x00541270 */
/* ADDRESS: GOLDDE 0x00541010 */
void he_PostSimPersonal(void)
{
	char msg[0xf8];

	msg[4] = 0x3a;
	((HE_MESSAGE_HEADER*) msg)->f_c.s32 = -1;
	msg[0x36] = 1;
	((HE_MESSAGE_HEADER*) msg)->f_8.s32 = *(int*) (gm_EntityIdField + gm_LocalPlayerSlot * 0x21c);
	cm_SendCopyEntityData(msg);
}
