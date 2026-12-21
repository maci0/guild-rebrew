int d2_LockSurface(char* surface);
int d2_ClearSurface(char* surface);
int d3_UnlockSurfaceHandle(void* obj);
void d2_DrawAllSprites(void);
void dd_PresentDrawingBuffer(void);

extern int d2_ScreenSurface;
extern char* d2_GoldUiDrawingSurface;
/* ADDRESS: GOLD 0x0046e980 */
/* ADDRESS: GOLDDE 0x0046e990 */
void d2_ResetDisplaySurface(void)
{
	int surface_locked;

	surface_locked = d2_LockSurface((char*) d2_ScreenSurface);
	if (surface_locked != 0) {
		d2_ClearSurface((char*) d2_ScreenSurface);
		d3_UnlockSurfaceHandle((char*) d2_ScreenSurface);
	}
	d2_DrawAllSprites();
	dd_PresentDrawingBuffer();
	surface_locked = d2_LockSurface((char*) d2_ScreenSurface);
	if (surface_locked != 0) {
		d2_ClearSurface((char*) d2_ScreenSurface);
		d3_UnlockSurfaceHandle((char*) d2_ScreenSurface);
	}
	d2_ClearSurface(d2_GoldUiDrawingSurface);
}
