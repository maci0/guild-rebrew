extern short g_fb9070;
extern short g_fb9072;
extern int g_760638;
extern int g_fb9060;
extern int g_fb9064;
extern int g_fb9068;
extern int g_fb906c;

void *d2_CreateOverlaySprite();
void d2_MarkDialogFormControls();
void d2_ResetDisplaySurface();
void d2_SetHudVisibility();
void main_RunFrameLoop();
void d2_DrawSpritesWithSurfaceRestore(int arg);
void d2_FreeOverlaySprite(void *node);
/* ADDRESS: GOLD 0x005d70f0 */
void __cdecl d2_RunTownViewFadeIn(void)
{
    void *node;
    int flags;

    flags = (g_760638 & 0xffffdfff) | 0x100000;
    node = d2_CreateOverlaySprite(0, 0, (int)g_fb9072, (int)g_fb9070, "BLACK", 0x1e, 1);
    while ((*(unsigned char *)node & 4) == 0) {
        main_RunFrameLoop(0, flags);
    }
    g_fb9068 = 0;
    g_fb9060 = (int)g_fb9072;
    g_fb9064 = 0;
    g_fb906c = (int)g_fb9070;
    g_760638 = 0x24087;
    d2_MarkDialogFormControls(1);
    d2_ResetDisplaySurface();
    d2_DrawSpritesWithSurfaceRestore(0x794);
    d2_FreeOverlaySprite(node);
    d2_SetHudVisibility(0);
    d2_CreateOverlaySprite(0, 0, (int)g_fb9072, (int)g_fb9070, "BLACK", 0x32, 0xa);
}
