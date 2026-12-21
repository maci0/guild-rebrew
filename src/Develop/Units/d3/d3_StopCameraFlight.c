/* clang-format off */
#include "Develop/Units/d3/d3_camera.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */

/* d3_StopCameraFlight: d3_FreeObjectAnimation(d3_ActiveCamera); zero [0x6310e8] and [0x6310e4]. */

void d3_FreeObjectAnimation(void*);

/* ADDRESS: GOLDDE 0x0040eea0 */
void d3_StopCameraFlight(void)
{
	d3_FreeObjectAnimation(d3_ActiveCamera);
	d3_ActiveCameraAnimation = 0;
	d3_CameraAnimating = 0;
}
