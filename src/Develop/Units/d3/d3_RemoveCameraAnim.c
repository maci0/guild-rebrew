extern char d3_ActiveCameraAnimation[];
extern char d3_CameraAnimating[];
#include "Develop/Units/d3/d3_camera.h"


void __cdecl d3_FreeObjectAnimation(void*);

/* ADDRESS: GOLDDE 0x0040ebb0 */
void __cdecl d3_RemoveCameraAnim(void)
{
	d3_FreeObjectAnimation(d3_ActiveCamera);
	*(int*) &d3_ActiveCameraAnimation = 0;
	*(int*) &d3_CameraAnimating = 0;
}
