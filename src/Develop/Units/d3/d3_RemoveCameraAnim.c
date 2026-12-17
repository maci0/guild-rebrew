extern char d3_ActiveCameraAnimation[];
extern int d3_CameraAnimating;
/* clang-format off */
#include "Develop/Units/d3/d3_camera.h"
/* clang-format on */

void d3_FreeObjectAnimation(void*);

/* ADDRESS: GOLDDETL 0x0040ebb0 */
void d3_RemoveCameraAnim(void)
{
	d3_FreeObjectAnimation(d3_ActiveCamera);
	*(int*) &d3_ActiveCameraAnimation = 0;
	d3_CameraAnimating = 0;
}
