/* clang-format off */
#include "Develop/Units/d3/d3_camera.h"
/* clang-format on */

void d3_AnimateObjectTransform(char*, char*, char*, int, int);

/* ADDRESS: GOLDDETL 0x004115c0 */
/* ADDRESS: GOLDDE 0x004118a0 */
void d3_AnimateCameraToNode(char* node, int duration)
{
	d3_AnimateObjectTransform(d3_ActiveCamera, node + 0x5c, node + 0x90, duration, 8);
}
