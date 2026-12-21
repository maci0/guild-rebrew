#include "Develop/DieGildeAddOn/game/ch_motion.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d3/d3_camera.h"
void d3_FreeObjectAnimation(void*);
void d3_AnimateObjectTransform(char*, float*, float*, int, int);

/* ADDRESS: GOLDDETL 0x00404b00 */
/* ADDRESS: GOLDDE 0x00404dd0 */
void ch_AnimateCameraView(char* object, int view, int mode)
{
	float rotation[3];
	float position[4];

	if (object != 0) {
		ch_GetCameraView(object, view, position, rotation);
		d3_FreeObjectAnimation(d3_ActiveCamera);
		d3_CameraAnimating = 0;
		d3_ActiveCameraAnimation = 0;
		d3_AnimateObjectTransform(d3_ActiveCamera, position, rotation, mode, 0x28);
	}
}
