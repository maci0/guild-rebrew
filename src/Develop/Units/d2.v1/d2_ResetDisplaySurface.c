extern int d2_ScreenSurface;
int d2_LockSurface(int surface);
void d2_ClearSurface(int surface);
void d3_UnlockSurfaceHandle(int surface);
void d2_DrawAllSprites(void);
void dd_PresentDrawingBuffer(void);

/* ADDRESS: GOLD 0x0046e980 */
void d2_ResetDisplaySurface(void)
{
	if (d2_LockSurface(d2_ScreenSurface) != 0) {
		d2_ClearSurface(d2_ScreenSurface);
		d3_UnlockSurfaceHandle(d2_ScreenSurface);
	}
	d2_DrawAllSprites();
	dd_PresentDrawingBuffer();
	if (d2_LockSurface(d2_ScreenSurface) != 0) {
		d2_ClearSurface(d2_ScreenSurface);
		d3_UnlockSurfaceHandle(d2_ScreenSurface);
	}
	d2_ClearSurface(*(int*) 0x6ed92c);
}
