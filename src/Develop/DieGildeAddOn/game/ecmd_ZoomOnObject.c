#include "Develop/DieGildeAddOn/game/game_data.h"
int __cdecl d3_FindSceneObject(int, int, int, int);
void __cdecl d3_AnimateCameraToNode(int, int);

#if defined(REBREW_GOLD)
char* __cdecl d3_FindSceneObjectGold(char*, int, char*, char*);
#define ZOOM_TASK 0x21f8
#define ZOOM_SCRIPT 0x21d4
#define d3_FindSceneObject(a, b, c, d) ((int) d3_FindSceneObjectGold((char*) (a), (b), (char*) (c), (char*) (d)))
#else
#define ZOOM_TASK 0x2200
#define ZOOM_SCRIPT 0x21dc
#endif

/* ADDRESS: GOLDTL 0x0040f910 */
/* ADDRESS: GOLDDE 0x0040e710 */
int __cdecl ecmd_ZoomOnObject(int* a0, int* a1)
{
	int handle;

	if (*(int*) ((int) &d3_CameraAnimating + ZOOM_TASK) != 0 && *(int*) (*(int*) ((int) &d3_CameraAnimating + ZOOM_TASK) + 0x44) == (int) ecmd_ZoomOnObject) {
		if (*(int*) &d3_CameraAnimating != 0 || *(int*) ((int) &d3_CameraAnimating + 0x4) != 0) {
			*(int*) (*(int*) ((int) &d3_CameraAnimating + ZOOM_SCRIPT) + 0xc60) = (int) ecmd_ZoomOnObject;
			return 0;
		}
		return 0;
	}
	if (*(int*) (*(int*) ((int) &d3_CameraAnimating + ZOOM_SCRIPT) + 0xc84) == 1) {
		*(int*) (*(int*) ((int) &d3_CameraAnimating + ZOOM_SCRIPT) + 0xc60) = (int) ecmd_ZoomOnObject;
	}
	handle = d3_FindSceneObject(0, 0x160, 0, *a1);
	if (handle != 0) {
		d3_AnimateCameraToNode(handle, *a0 / 17);
	}
	return 1;
}
