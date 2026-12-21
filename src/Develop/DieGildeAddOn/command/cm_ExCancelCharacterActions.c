#include "Develop/DieGildeAddOn/command/cm_cancel_character_actions_cmd.h"
#include "Develop/DieGildeAddOn/game/ch_motion.h"
#include "Develop/DieGildeAddOn/game/game_data.h"

#include <stdio.h>
char* ch_FindCharacterByName(char*);
#include "Develop/DieGildeAddOn/game/ch_queue.h"

/* ADDRESS: GOLD 0x004c9c10 */
/* ADDRESS: GOLDTL 0x004ca7c0 */
/* ADDRESS: GOLDDETL 0x004b7fa0 */
/* ADDRESS: GOLDDE 0x004c9c10 */
int cm_ExCancelCharacterActions(CM_CANCEL_CHARACTER_ACTIONS_CMD* command, char* result)
{
	char buf[0x80];
	char* character;

	sprintf(buf, str_sp_fmt_i, command->character_id);
	character = ch_FindCharacterByName(buf);
	if (character == 0) {
		return 2;
	}
	ch_CancelActionQueue(character);
	if (result != 0) {
		result[0] = 2;
		result[1] = 0;
		*(int*) (result + 6) = 0;
	}
	return 0;
}
