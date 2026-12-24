#include "Develop/DieGildeAddOn/game/game_data.h"
extern char* evt_CurrentScript;
#if !defined(REBREW_GOLD)
int d3_FindSceneObject(int rootObj, int flags, int matchPtr, int matchName);
#endif
void d3_AnimateCameraToNode(int, int);

#if defined(REBREW_GOLD)
char* d3_FindSceneObject(char* rootObj, int flags, char* matchPtr, char* matchName);
#define d3_FindSceneObject(a, b, c, d) ((int) d3_FindSceneObject((char*) (a), (b), (char*) (c), (char*) (d)))
#endif

/* ADDRESS: GOLDTL 0x0040f910 */
/* ADDRESS: GOLDDETL 0x0040e710 */
/* ADDRESS: GOLDDE 0x0040ea00 */
int ecmd_ZoomOnObject(int* duration, int* object_name)
{
	int handle;

	if (evt_WaitingScriptTask != 0 && *(int*) (evt_WaitingScriptTask + 0x44) == (int) ecmd_ZoomOnObject) {
		if (d3_CameraAnimating != 0 || d3_ActiveCameraAnimation != 0) {
			*(int*) (evt_CurrentScript + 0xc60) = (int) ecmd_ZoomOnObject;
			return 0;
		}
		return 0;
	}
	if (*(int*) (evt_CurrentScript + 0xc84) == 1) {
		*(int*) (evt_CurrentScript + 0xc60) = (int) ecmd_ZoomOnObject;
	}
	handle = d3_FindSceneObject(0, 0x160, 0, *object_name);
	if (handle != 0) {
		d3_AnimateCameraToNode(handle, *duration / 17);
	}
	return 1;
}
