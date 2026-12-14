#include "Develop/DieGildeAddOn/command/cm_cancel_character_actions_cmd.h"
#include "Develop/DieGildeAddOn/game/ch_motion.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
int sprintf(char*, char*, ...);
char* ch_FindCharacterByName(char*);
#include "Develop/DieGildeAddOn/game/ch_queue.h"
void ch_CreateAction(char*, int, int);

/* ADDRESS: GOLD 0x004c9c10 */
/* ADDRESS: GOLDTL 0x004ca7c0 */
/* ADDRESS: GOLDDE 0x004b7fa0 */
int cm_ExCancelCharacterActions(CM_CANCEL_CHARACTER_ACTIONS_CMD* x, char* out)
{
	char buf[0x80];
	char* o;

	sprintf(buf, str_sp_fmt_i, x->f_10);
	o = ch_FindCharacterByName(buf);
	if (o == 0) {
		return 2;
	}
	ch_CancelActionQueue(o);
	if (out != 0) {
		out[0] = 2;
		out[1] = 0;
		*(int*) (out + 6) = 0;
	}
	return 0;
}
