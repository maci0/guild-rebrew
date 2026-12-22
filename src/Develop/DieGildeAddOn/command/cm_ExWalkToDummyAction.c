#include "Develop/DieGildeAddOn/game/game_data.h"

#include <stdio.h>

int ch_FindCharacterByName(void* name);
int ch_CreateAction(int a1, int a2, int a3, int a4, int a5);

/* ADDRESS: GOLDTL 0x004ca360 */
/* ADDRESS: GOLDDETL 0x004b7b40 */
/* ADDRESS: GOLDDE 0x004c97c0 */
/* ADDRESS: GOLD 0x004c97c0 */
int cm_ExWalkToDummyAction(void* cmd, char* out)
{
	char buf[0x80];
	int handle;

	sprintf(buf, str_sp_fmt_i, *(int*) ((char*) cmd + 0x10));
	handle = ch_FindCharacterByName(buf);
	if (handle == 0) {
		return 0;
	}
	ch_CreateAction(
		handle,
		0x2d,
		*(int*) ((char*) cmd + 0x14),
		*(int*) ((char*) cmd + 0x18),
		*(int*) ((char*) cmd + 0x1c)
	);
	if (out != 0) {
		out[0] = 2;
		out[1] = 0;
		*(int*) (out + 6) = 0;
	}
	return 0;
}
