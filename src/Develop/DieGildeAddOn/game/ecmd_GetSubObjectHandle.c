#include <stdio.h>

extern char* evt_CurrentScript;
#if !defined(REBREW_GOLD)
int d3_FindSceneObject(int rootObj, int flags, int matchPtr, char* name);
#endif
#include "Develop/Units/d3/d3_gold_scene_lookup.h"
void evt_LogScriptError(char* g, int h, const char* msg);

/* ADDRESS: GOLDDETL 0x0040d590 */
/* ADDRESS: GOLDDE 0x0040d860 */
int ecmd_GetSubObjectHandle(int* parent, char** name)
{
	char buf[0x200];
	int handle;

	handle = (int) d3_FindSceneObject(*parent, 0x140, 0, *name);
	if (handle == 0) {
		sprintf(buf, "GetSubObjectHandle: Could not find object '%s'", *name);
		evt_LogScriptError(evt_CurrentScript, *(int*) (evt_CurrentScript + 0x118), buf);
	}
	return handle;
}
