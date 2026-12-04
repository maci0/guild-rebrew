#include "Develop/Units/d3/d3_camera.h"
#include "Develop/Units/d3/d3_object.h"
extern float d3_SavedCameraPos[3];
extern float d3_SavedCameraPosY;
extern float d3_CameraTargetRotation[3];
extern float d3_CameraTargetRotY;
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d3/d3_animation.h"


/* ADDRESS: GOLDDE 0x005161b0 */
void __cdecl d3_AnimateCameraToStoredTransform(void)
{
	d3_AnimateObjectToTransform(d3_ActiveCamera, d3_SavedCameraPos[0], d3_SavedCameraPosY,
		d3_SavedCameraPosZ, d3_CameraTargetRotation[0], d3_CameraTargetRotY,
		d3_CameraTargetRotZ, d3_CameraAnimDuration, 8);
}
