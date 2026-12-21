#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/game/game_player.h"

void cm_RequestSysMessage(char kind, char* data);

/* ADDRESS: GOLD 0x004c3f90 */
/* ADDRESS: GOLDTL 0x004c4900 */
/* ADDRESS: GOLDDETL 0x004b2310 */
/* ADDRESS: GOLDDE 0x004c3f90 */
void cm_SendQuitGameCommand(void)
{
	char buf[0x7c];
	*(int*) buf =
		*(int*) (gm_EntityIdField + (unsigned int) *(unsigned short*) ((char*) &gm_LocalPlayerSlot) * 135 * 4);
	cm_RequestSysMessage(0x13, buf);
}
