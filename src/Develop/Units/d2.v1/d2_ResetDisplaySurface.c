int __cdecl d2_LockSurface(char *surface);
int __cdecl d2_ClearSurface(char *surface);
int __cdecl d3_UnlockSurfaceHandle(void *obj);
void __cdecl d2_DrawAllSprites(void);
void __cdecl dd_PresentDrawingBuffer(void);

extern int d2_ScreenSurface;
extern char *g_6ed92c;
/* ADDRESS: GOLD 0x0046e980 */
void __cdecl d2_ResetDisplaySurface(void)
{
    int iVar1;

    iVar1 = d2_LockSurface((char*) d2_ScreenSurface);
    if (iVar1 != 0) {
        d2_ClearSurface((char*) d2_ScreenSurface);
        d3_UnlockSurfaceHandle((char*) d2_ScreenSurface);
    }
    d2_DrawAllSprites();
    dd_PresentDrawingBuffer();
    iVar1 = d2_LockSurface((char*) d2_ScreenSurface);
    if (iVar1 != 0) {
        d2_ClearSurface((char*) d2_ScreenSurface);
        d3_UnlockSurfaceHandle((char*) d2_ScreenSurface);
    }
    d2_ClearSurface(g_6ed92c);
}
