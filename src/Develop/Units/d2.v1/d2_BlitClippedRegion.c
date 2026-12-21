#include "Develop/DieGildeAddOn/game/game_data.h"
extern int d2_RenderSurfaceWidth;
void d2_DarkenRect16(unsigned int*, unsigned int, int);

/* ADDRESS: GOLD 0x0047ce50 */
/* ADDRESS: GOLDDE 0x0047ce60 */
void d2_BlitClippedRegion(int x, int y, int width, int height, char* surface)
{
	int saved_surface_width;

	if (y < d2_ClipTop) {
		height += y - d2_ClipTop;
		y = 0;
	}
	if (y + height > d2_ClipBottom) {
		height = d2_ClipBottom - y - 1;
	}
	saved_surface_width = d2_RenderSurfaceWidth;
	d2_RenderSurfaceWidth = *(int*) (surface + 0x10);
	d2_DarkenRect16(
		(unsigned int*) (*(int*) (surface + 0x1c) + 2 * (*(int*) (surface + 0x10) * y + x)),
		(unsigned int) width,
		height
	);
	d2_RenderSurfaceWidth = saved_surface_width;
}
