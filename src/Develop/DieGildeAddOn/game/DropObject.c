#include "Develop/DieGildeAddOn/game/ch_action.h"
#include "Develop/DieGildeAddOn/game/ch_script.h"

extern char* evt_WaitingScriptTask;
extern char* evt_CurrentScript;
#if defined(REBREW_GOLD)
char* d3_FindSceneObjectGold(char* rootObj, int flags, char* ptr, char* name);
#define d3_FindSceneObject d3_FindSceneObjectGold
#else
int d3_FindSceneObject(int rootObj, int flags, char* matchPtr, int matchName);
#endif
void evt_LogScriptError(char* g, int h, const char* msg);

/* ADDRESS: GOLDDETL 0x0040c390 */
/* ADDRESS: GOLD 0x0040c660 */
/* ADDRESS: GOLDDE 0x0040c660 */
int DropObject(char** character, char** name, int* param, char** scene_object_name)
{
	if (*character == 0) {
		evt_LogScriptError(evt_CurrentScript, *(int*) (evt_CurrentScript + 0x118), "DropObject(): Invalid character");
		return 1;
	}
	if (*scene_object_name != 0 && !d3_FindSceneObject(0, 0x40, *scene_object_name, 0)) {
		return 1;
	}
	if (evt_WaitingScriptTask != 0 && *(void**) (evt_WaitingScriptTask + 0x44) == (void*) DropObject) {
		if (*(int*) (*character + 0x128) != 0) {
			*(void**) (evt_CurrentScript + 0xc60) = (void*) DropObject;
		}
		return 0;
	}
	ch_QueueDropObject(*character, *name, *scene_object_name, *param);
	if (*(int*) (evt_CurrentScript + 0xc84) == 1) {
		*(void**) (evt_CurrentScript + 0xc60) = (void*) DropObject;
	}
	return 0;
}
#if defined(REBREW_GOLD)
#undef d3_FindSceneObject
#endif
