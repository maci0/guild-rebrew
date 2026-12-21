/* clang-format off */
#include "Develop/Units/d3/d3_camera.h"



#include "Develop/DieGildeAddOn/game/ch_motion.h"
/* clang-format on */
void d3_SetObjectRotation(char*, void*);
void d3_SetNodePosition(char*, void*);

/* ADDRESS: GOLDDETL 0x00404ab0 */
/* ADDRESS: GOLDDE 0x00404d80 */
void ch_SetCameraView(char* a1, int a2)
{
	float a[3];
	float b[4];

	ch_GetCameraView(a1, a2, b, a);
	d3_SetObjectRotation(d3_ActiveCamera, a);
	d3_SetNodePosition(d3_ActiveCamera, b);
}
