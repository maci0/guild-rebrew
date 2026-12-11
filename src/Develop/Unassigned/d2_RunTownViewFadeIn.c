extern short d2_ScreenHeight;
extern short d2_ViewportWidth;
extern int main_LoopFlags;
extern int d2_DirtyMaxX;
extern int d2_DirtyMaxY;
extern int d2_DirtyMinX;
extern int d2_DirtyMinY;

void *d2_CreateOverlaySprite();
void d2_MarkDialogFormControls();
void d2_ResetDisplaySurface();
void d2_SetHudVisibility();
void main_RunFrameLoop();
void d2_DrawSpritesWithSurfaceRestore(int arg);
void d2_FreeOverlaySprite(void *node);
/* ADDRESS: GOLD 0x005d70f0 */
void d2_RunTownViewFadeIn(void)
{
    void *node;
    int flags;

    flags = (main_LoopFlags & 0xffffdfff) | 0x100000;
    node = d2_CreateOverlaySprite(0, 0, (int)d2_ViewportWidth, (int)d2_ScreenHeight, "BLACK", 0x1e, 1);
    while ((*(unsigned char *)node & 4) == 0) {
        main_RunFrameLoop(0, flags);
    }
    d2_DirtyMinX = 0;
    d2_DirtyMaxX = (int)d2_ViewportWidth;
    d2_DirtyMaxY = 0;
    d2_DirtyMinY = (int)d2_ScreenHeight;
    main_LoopFlags = 0x24087;
    d2_MarkDialogFormControls(1);
    d2_ResetDisplaySurface();
    d2_DrawSpritesWithSurfaceRestore(0x794);
    d2_FreeOverlaySprite(node);
    d2_SetHudVisibility(0);
    d2_CreateOverlaySprite(0, 0, (int)d2_ViewportWidth, (int)d2_ScreenHeight, "BLACK", 0x32, 0xa);
}
