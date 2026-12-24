#ifdef REBREW_GOLD
#include "Develop/Units/d2.v1/d2_gui.h"
extern char* d2_GoldUiDrawingSurface;
typedef struct D2_SURF_VIEW D2_SURF_VIEW;
void d2_BlitSurfaceToSurface(int src_x, int src_y, int width, int height, int src, int dst_x, int dst_y, int dst);
extern void dd_PresentDrawingBuffer(void);
#define FRONT (*(D2_SURF_VIEW**) &d2_ScreenSurface)
#define BACK (*(D2_SURF_VIEW**) &d2_GoldUiDrawingSurface)
/* ADDRESS: GOLD 0x0046cfc0 */
/* ADDRESS: GOLDDE 0x0046cfd0 */
void d2_SetBackdropResource(int arg)
{
	d2_DrawResource(0, 0, arg, d2_ScreenSurface);
	d2_BlitSurfaceToSurface(0, 0, ((int*) FRONT)[1], ((int*) FRONT)[2], (int) FRONT, 0, 0, (int) BACK);
	d2_DrawAllSprites();
	dd_PresentDrawingBuffer();
	d2_BlitSurfaceToSurface(0, 0, ((int*) FRONT)[1], ((int*) FRONT)[2], (int) BACK, 0, 0, (int) FRONT);
}
#else
#include "Develop/Units/d2.v1/d2_gui.h"
extern void* d2_BackdropSurface;
extern int d2_BackdropResourceId;

void d2_ClearBackdropResource(void);
int d2_ResolveResourceEntry(int idx, void** out, int* out_idx);

/* ADDRESS: GOLDTL 0x00469e30 */
/* ADDRESS: GOLDDETL 0x0045d750 */
void d2_SetBackdropResource(int idx)
{
	if (d2_BackdropSurface) {
		d2_ClearBackdropResource();
	}
	d2_ResolveResourceEntry(idx, &d2_BackdropSurface, &d2_BackdropResourceId);
	d2_AddRefcount(d2_BackdropResourceId);
}
#endif
