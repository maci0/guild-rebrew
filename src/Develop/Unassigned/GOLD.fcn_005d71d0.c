extern short g_fb9070;
extern short g_fb9072;
extern int g_fb9060;
extern int g_fb9064;
extern int g_fb9068;
extern int g_fb906c;
extern int g_6f259c;
extern int g_6f22bc;
extern int g_6248ac;
extern int g_6248b0;
extern int g_6248b4;
extern int g_6248b8;

void * __cdecl d2_CreateOverlaySprite(int, int, int, int, char *, int, int);
void __cdecl d2_FreeOverlaySprite(void *);
void __cdecl d2_ResetDisplaySurface(void);
void __cdecl d2_SetHudVisibility(int);
void __cdecl d2_ShowTownOverviewOverlay(void);
void __cdecl d2_MarkDialogFormControls(int);
void __cdecl main_RunFrameLoop(int, int);
/* ADDRESS: GOLD 0x005d71d0 */
void __cdecl d2_RunTownViewReturn(void)
{
    unsigned char *node;

    node = (unsigned char *)d2_CreateOverlaySprite(0, 0, (int)g_fb9072, (int)g_fb9070,
                                                   "BLACK", 0x1e, 1);
    while ((*node & 4) == 0) {
        main_RunFrameLoop(0, 0x24087);
    }

    if (g_6f259c != 0) {
        d2_ResetDisplaySurface();
        d2_FreeOverlaySprite(node);
        g_6f22bc = 6;
        return;
    }

    g_fb9068 = g_6248b4;
    g_fb9060 = g_6248ac;
    g_fb9064 = g_6248b0;
    g_fb906c = g_6248b8;
    d2_ResetDisplaySurface();
    d2_SetHudVisibility(1);
    d2_ShowTownOverviewOverlay();
    d2_MarkDialogFormControls(0);
    d2_FreeOverlaySprite(node);
    d2_CreateOverlaySprite(0, 0, (int)g_fb9072, (int)g_fb9070, "BLACK", 0x32, 10);
}
