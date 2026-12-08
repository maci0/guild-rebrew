#include "Develop/Units/d2.v1/d2_gui.h"
typedef struct D2_SURF_VIEW D2_SURF_VIEW;
void d2_BlitSurfaceToSurface(int a1, int a2, int w, int h, D2_SURF_VIEW* src, int a6, int a7, D2_SURF_VIEW* dst);
extern void d2_DrawResource(int, int, int, D2_SURF_VIEW *);
extern void RunBidirectionalPathSearch(void);
extern int d2_ScreenSurface;
#define FRONT (*(D2_SURF_VIEW **) &d2_ScreenSurface)
#define BACK (*(D2_SURF_VIEW **)0x6ed92c)
/* ADDRESS: GOLD 0x0046cfc0 */
void d2_DrawSpritesWithSurfaceRestore(int arg)
{
    d2_DrawResource(0, 0, arg, FRONT);
    d2_BlitSurfaceToSurface(0, 0, ((int *)FRONT)[1], ((int *)FRONT)[2], FRONT, 0, 0, BACK);
    d2_DrawAllSprites();
    RunBidirectionalPathSearch();
    d2_BlitSurfaceToSurface(0, 0, ((int *)FRONT)[1], ((int *)FRONT)[2], BACK, 0, 0, FRONT);
}
