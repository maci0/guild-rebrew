

#include <stdio.h>

int evt_LoadScript(char* path);

/* ADDRESS: GOLDDE 0x00421aa0 */
int evt_LoadGfxScript(const char* name)
{
	char path[0x100];

	sprintf(path, "%s%s", "x:\\engine\\gfx\\scripts\\", name);
	return evt_LoadScript(path);
}
