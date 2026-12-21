#include "Develop/DieGildeAddOn/game/ch_motion.h"
#include "Develop/DieGildeAddOn/game/game_data.h"

#include <stdio.h>
char* ch_FindCharacterByName(char*);
#include "Develop/DieGildeAddOn/game/ch_queue.h"

/* ADDRESS: GOLD 0x004c9c80 */
/* ADDRESS: GOLDTL 0x004ca830 */
/* ADDRESS: GOLDDETL 0x004b8010 */
/* ADDRESS: GOLDDE 0x004c9c80 */
int cm_SetCharacterPosition(char* packet, char* result)
{
	char character_name[0x80];
	char* character;

	sprintf(character_name, str_sp_fmt_i, *(int*) (packet + 0x10));
	character = ch_FindCharacterByName(character_name);
	if (character == 0) {
		return 1;
	}
	ch_SetPosition(character, (float*) (packet + 0x14), 1);
	if (result != 0) {
		result[0] = 2;
		result[1] = 0;
		*(int*) (result + 6) = 0;
	}
	return 0;
}
