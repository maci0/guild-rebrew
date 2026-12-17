/* clang-format off */
#include "Develop/Units/d2.v1/d2_gui.h"
#include "Develop/Units/d3/d3_object.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d3/d3_camera.h"
/* clang-format on */
extern char* SonnenstrahlenObjekt;
#ifdef REBREW_GOLD
#define OBJ_SND_OFF 0x208
#else
#define OBJ_SND_OFF 0x20c
#endif

void d3_FreeObjectAnimation(void*);

/* ADDRESS: GOLD 0x00411c10 */
/* ADDRESS: GOLDDETL 0x00411930 */
void d3_UpdateCameraAnimAndSunRays(void)
{
	if ((*(char**) &d3_ActiveCameraAnimation) != 0) {
		d3_CameraAnimating = 1;
		if ((*(char**) &d3_ActiveCameraAnimation)[0x2d] & 0x20) {
			d3_FreeObjectAnimation(d3_ActiveCamera);
			d3_CameraAnimating = 0;
			(*(char**) &d3_ActiveCameraAnimation) = 0;
		}
	}
	if (SonnenstrahlenObjekt != 0 && d3_ActiveScene == *(int*) (SonnenstrahlenObjekt + OBJ_SND_OFF)) {
		d3_UpdateSunRays(SonnenstrahlenObjekt);
	}
}
