#include "Develop/Units/d2.v1/d2_gui.h"
typedef struct fcn_0046eda0_Surf fcn_0046eda0_Surf;
void __cdecl d2_BlitSurfaceToSurface(int a1, int a2, int w, int h, fcn_0046eda0_Surf* src, int a6, int a7, fcn_0046eda0_Surf* dst);
extern void __cdecl fcn_0046d030(int, int, int, fcn_0046eda0_Surf *);
extern void __cdecl RunBidirectionalPathSearch(void);
extern int d2_ScreenSurface;
#define FRONT (*(fcn_0046eda0_Surf **) &d2_ScreenSurface)
#define BACK (*(fcn_0046eda0_Surf **)0x6ed92c)
/* ADDRESS: GOLD 0x0046cfc0 */
void __cdecl d2_DrawSpritesWithSurfaceRestore(int arg)
{
    fcn_0046d030(0, 0, arg, FRONT);
    d2_BlitSurfaceToSurface(0, 0, ((int *)FRONT)[1], ((int *)FRONT)[2], FRONT, 0, 0, BACK);
    d2_DrawAllSprites();
    RunBidirectionalPathSearch();
    d2_BlitSurfaceToSurface(0, 0, ((int *)FRONT)[1], ((int *)FRONT)[2], BACK, 0, 0, FRONT);
}
