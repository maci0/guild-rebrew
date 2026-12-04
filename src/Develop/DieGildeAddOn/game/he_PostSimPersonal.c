#include "Develop/DieGildeAddOn/game/game_player.h"
#include "Develop/DieGildeAddOn/game/game_data.h"

void __cdecl cm_SendCopyEntityData(char*);

/* ADDRESS: GOLDDE 0x0052f630 */
/* ADDRESS: GOLD 0x00541270 */
void __cdecl he_PostSimPersonal(void)
{
	char msg[0xf8];

	msg[4] = 0x3a;
	*(int*) (msg + 0xc) = -1;
	msg[0x36] = 1;
	*(int*) (msg + 8) = *(int*) (gm_EntityIdField + gm_LocalPlayerSlot * 0x21c);
	cm_SendCopyEntityData(msg);
}
