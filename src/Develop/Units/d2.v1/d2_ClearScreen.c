#ifdef REBREW_GOLD
int d2_LockSurface(char* surface);
int d2_ClearSurface(char* surface);
int d2_UnlockSurface(void* obj);
void d2_DrawAllSprites(void);
void dd_PresentDrawingBuffer(void);

extern int d2_ScreenSurface;
extern char* d2_GoldUiDrawingSurface;
/* ADDRESS: GOLD 0x0046e980 */
/* ADDRESS: GOLDDE 0x0046e990 */
void d2_ClearScreen(void)
{
	int surface_locked;

	surface_locked = d2_LockSurface((char*) d2_ScreenSurface);
	if (surface_locked != 0) {
		d2_ClearSurface((char*) d2_ScreenSurface);
		d2_UnlockSurface((char*) d2_ScreenSurface);
	}
	d2_DrawAllSprites();
	dd_PresentDrawingBuffer();
	surface_locked = d2_LockSurface((char*) d2_ScreenSurface);
	if (surface_locked != 0) {
		d2_ClearSurface((char*) d2_ScreenSurface);
		d2_UnlockSurface((char*) d2_ScreenSurface);
	}
	d2_ClearSurface(d2_GoldUiDrawingSurface);
}
#else
extern char d3_Direct3DDevice8[];
extern void* d2_BackdropSurface;

typedef void(__stdcall* D2_CLEAR_SCREEN_FN)(void*, int, int, int, int, float, int);

void d2_ClearBackdropResource(void);

/* ADDRESS: GOLDDETL 0x0045eb70 */
void d2_ClearScreen(void)
{
	void* obj;

	obj = *(void**) &d3_Direct3DDevice8;
	((D2_CLEAR_SCREEN_FN) ((int*) *(int*) obj)[0x90 / 4])(obj, 0, 0, 1, 0, 1.0f, 0);
	if (d2_BackdropSurface != 0) {
		d2_ClearBackdropResource();
	}
}
#endif
