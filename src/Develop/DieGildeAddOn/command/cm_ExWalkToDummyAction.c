int sprintf(char* buf, const char* fmt, ...);
#include "Develop/DieGildeAddOn/game/game_data.h"
int ch_FindCharacterByName(void* name);
int ch_CreateAction(int a1, int a2, int a3, int a4, int a5);

/* ADDRESS: GOLDTL 0x004ca360 */
/* ADDRESS: GOLDDE 0x004b7b40 */
int cm_ExWalkToDummyAction(void* params, char* out)
{
	char buf[0x80];
	int handle;

	sprintf(buf, str_sp_fmt_i, *(int*) ((char*) params + 0x10));
	handle = ch_FindCharacterByName(buf);
	if (handle == 0) {
		return 0;
	}
	ch_CreateAction(
		handle,
		0x2d,
		*(int*) ((char*) params + 0x14),
		*(int*) ((char*) params + 0x18),
		*(int*) ((char*) params + 0x1c)
	);
	if (out != 0) {
		out[0] = 2;
		out[1] = 0;
		*(int*) (out + 6) = 0;
	}
	return 0;
}
