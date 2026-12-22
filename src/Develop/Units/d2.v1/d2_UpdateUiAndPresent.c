#include "Develop/Units/d3/d3_object.h"
void d2_FlushDirtyRects(void);
int d2_LockSurface(int);
void d2_RenderAllElements(void);
void dd_PresentDrawingBuffer(void);

extern int d2_ScreenSurface;
/* ADDRESS: GOLD 0x0046e140 */
/* ADDRESS: GOLDDE 0x0046e150 */
void d2_RenderAndPresentFrame(void)
{
	d2_FlushDirtyRects();
	if (d2_LockSurface(d2_ScreenSurface) != 0) {
		d2_RenderAllElements();
		d3_UnlockSurfaceHandle(*(void**) &d2_ScreenSurface);
		dd_PresentDrawingBuffer();
	}
}
