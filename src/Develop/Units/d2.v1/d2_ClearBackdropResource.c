/* clang-format off */
#include "Develop/Units/d2.v1/d2_gui.h"
/* clang-format on */
extern int d2_BackdropResourceId;
extern void* d2_BackdropSurface;

/* ADDRESS: GOLDTL 0x00469e70 */
/* ADDRESS: GOLDDETL 0x0045d790 */
void d2_ClearBackdropResource(void)
{
	if (d2_BackdropResourceId != -1) {
		d2_SubRefcount(d2_BackdropResourceId);
	}
	d2_BackdropResourceId = -1;
	d2_BackdropSurface = 0;
}
