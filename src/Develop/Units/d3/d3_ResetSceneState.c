

#include <string.h>

#pragma intrinsic(memcpy, memset)
extern char d3_SceneEntries[];
extern int lb_LocalClientId;

void __cdecl d3_ResetSceneState(void)
{
	memset((void*) 0x9baa20, 0, 36);
	memset((void*) d3_SceneEntries, 0, 0x2b8);
	*(int*) 0x9baa00 = 0;
	lb_LocalClientId = 0;
	*(int*) 0x9badd4 = 0;
}
