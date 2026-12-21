#include <stdio.h>

int evt_LoadScript(char* path);

/* ADDRESS: GOLDDETL 0x00421aa0 */
/* ADDRESS: GOLDDE 0x004287b0 */
int evt_LoadGfxScript(const char* name)
{
	char path[0x100];

	sprintf(path, "%s%s", "x:\\engine\\gfx\\scripts\\", name);
	return evt_LoadScript(path);
}
