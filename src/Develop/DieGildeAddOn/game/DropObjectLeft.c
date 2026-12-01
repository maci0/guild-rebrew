#include "Develop/DieGildeAddOn/game/ch_script.h"


extern char* evt_WaitingScriptTask;
extern char* evt_CurrentScript;
#if defined(REBREW_GOLD)
char* __cdecl d3_FindSceneObjectGold(char* o, int flags, char* ptr, char* name);
#define d3_FindSceneObject d3_FindSceneObjectGold
#else
int __cdecl d3_FindSceneObject(int a, int b, char* c, int d);
#endif
int __cdecl ch_QueueDropObjectLeft(char* e, char* name, char* name2, int param);
void __cdecl evt_LogScriptError(char* g, int h, const char* msg);

/* ADDRESS: GOLDDE 0x0040c450 */
/* ADDRESS: GOLD 0x0040c720 */
int __cdecl DropObjectLeft(char** a, char** name, int* param, char** name2)
{
	if (*a == 0) {
		evt_LogScriptError(evt_CurrentScript, *(int*) (evt_CurrentScript + 0x118), "DropObjectLeft(): Invalid character");
		return 1;
	}
	if (*name2 != 0 && !d3_FindSceneObject(0, 0x40, *name2, 0)) {
		return 1;
	}
	if (evt_WaitingScriptTask != 0 && *(void**) (evt_WaitingScriptTask + 0x44) == (void*) DropObjectLeft) {
		if (*(int*) (*a + 0x128) != 0) {
			*(void**) (evt_CurrentScript + 0xc60) = (void*) DropObjectLeft;
		}
		return 0;
	}
	ch_QueueDropObjectLeft(*a, *name, *name2, *param);
	if (*(int*) (evt_CurrentScript + 0xc84) == 1) {
		*(void**) (evt_CurrentScript + 0xc60) = (void*) DropObjectLeft;
	}
	return 0;
}
#if defined(REBREW_GOLD)
#undef d3_FindSceneObject
#endif
