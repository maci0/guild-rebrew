/* clang-format off */
#include "Develop/Units/d3/d3_camera.h"
#include "Develop/Units/d3/d3_object.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d3/d3_animation.h"
/* clang-format on */

/* ADDRESS: GOLD 0x00528180 */
/* ADDRESS: GOLDDETL 0x005161b0 */
/* ADDRESS: GOLDDE 0x00528140 */
void d3_AnimateCameraToStoredTransform(void)
{
	d3_AnimateObjectToTransform(
		d3_ActiveCamera,
		d3_SavedCameraPos[0],
		d3_SavedCameraPosY,
		d3_SavedCameraPosZ,
		d3_CameraTargetRotation[0],
		d3_CameraTargetRotY,
		d3_CameraTargetRotZ,
		d3_CameraAnimDuration,
		8
	);
}
