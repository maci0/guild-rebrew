#include "Develop/Units/d2.v1/d2_gui.h"
typedef struct D2_SURF_VIEW D2_SURF_VIEW;
void d2_BlitSurfaceToSurface(int src_x, int src_y, int width, int height, int src, int dst_x, int dst_y, int dst);
extern void RunBidirectionalPathSearch(void);
#define FRONT (*(D2_SURF_VIEW**) &d2_ScreenSurface)
#define BACK (*(D2_SURF_VIEW**) 0x6ed92c)
/* ADDRESS: GOLD 0x0046cfc0 */
/* ADDRESS: GOLDDE 0x0046cfd0 */
void d2_DrawSpritesWithSurfaceRestore(int arg)
{
	d2_DrawResource(0, 0, arg, d2_ScreenSurface);
	d2_BlitSurfaceToSurface(0, 0, ((int*) FRONT)[1], ((int*) FRONT)[2], FRONT, 0, 0, BACK);
	d2_DrawAllSprites();
	RunBidirectionalPathSearch();
	d2_BlitSurfaceToSurface(0, 0, ((int*) FRONT)[1], ((int*) FRONT)[2], BACK, 0, 0, FRONT);
}
