#include "Develop/DieGildeAddOn/game/ch_motion.h"



#include "Develop/DieGildeAddOn/game/game_data.h"

int sprintf(char*, char*, ...);
char* ch_FindCharacterByName(char*);
#include "Develop/DieGildeAddOn/game/ch_queue.h"
void ch_CreateAction(char*, int, int);

/* ADDRESS: GOLDDE 0x004b8010 */
int cm_SetCharacterPosition(char* x, char* out)
{
	char buf[0x80];
	char* o;

	sprintf(buf, str_sp_fmt_i, *(int*) (x + 0x10));
	o = ch_FindCharacterByName(buf);
	if (o == 0)
		return 1;
	ch_SetPosition(o, (float*) (x + 0x14), 1);
	if (out != 0) {
		out[0] = 2;
		out[1] = 0;
		*(int*) (out + 6) = 0;
	}
	return 0;
}
