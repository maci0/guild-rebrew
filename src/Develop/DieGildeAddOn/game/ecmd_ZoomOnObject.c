#include "Develop/DieGildeAddOn/game/game_data.h"
#if !defined(REBREW_GOLD)
int d3_FindSceneObject(int rootObj, int flags, int matchPtr, int matchName);
#endif
void d3_AnimateCameraToNode(int, int);

#if defined(REBREW_GOLD)
char* d3_FindSceneObject(char* rootObj, int flags, char* matchPtr, char* matchName);
#define ZOOM_TASK 0x21f8
#define ZOOM_SCRIPT 0x21d4
#define d3_FindSceneObject(a, b, c, d) ((int) d3_FindSceneObject((char*) (a), (b), (char*) (c), (char*) (d)))
#else
#define ZOOM_TASK 0x2200
#define ZOOM_SCRIPT 0x21dc
#endif

/* ADDRESS: GOLDTL 0x0040f910 */
/* ADDRESS: GOLDDETL 0x0040e710 */
/* ADDRESS: GOLDDE 0x0040ea00 */
int ecmd_ZoomOnObject(int* duration, int* object_name)
{
	int handle;

	if (*(int*) ((int) &d3_CameraAnimating + ZOOM_TASK) != 0 &&
		*(int*) (*(int*) ((int) &d3_CameraAnimating + ZOOM_TASK) + 0x44) == (int) ecmd_ZoomOnObject) {
		if (*(int*) &d3_CameraAnimating != 0 || *(int*) ((int) &d3_CameraAnimating + 0x4) != 0) {
			*(int*) (*(int*) ((int) &d3_CameraAnimating + ZOOM_SCRIPT) + 0xc60) = (int) ecmd_ZoomOnObject;
			return 0;
		}
		return 0;
	}
	if (*(int*) (*(int*) ((int) &d3_CameraAnimating + ZOOM_SCRIPT) + 0xc84) == 1) {
		*(int*) (*(int*) ((int) &d3_CameraAnimating + ZOOM_SCRIPT) + 0xc60) = (int) ecmd_ZoomOnObject;
	}
	handle = d3_FindSceneObject(0, 0x160, 0, *object_name);
	if (handle != 0) {
		d3_AnimateCameraToNode(handle, *duration / 17);
	}
	return 1;
}
