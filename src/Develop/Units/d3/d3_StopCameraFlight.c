#include "Develop/Units/d3/d3_camera.h"
#include "Develop/DieGildeAddOn/game/game_data.h"

/* d3_StopCameraFlight: fcn_00433780(g_6b8014); zero [0x6310e8] and [0x6310e4]. */

void __cdecl d3_FreeObjectAnimation(void*);

void __cdecl d3_StopCameraFlight(void)
{
	d3_FreeObjectAnimation(d3_ActiveCamera);
	d3_ActiveCameraAnimation = 0;
	d3_CameraAnimating = 0;
}
