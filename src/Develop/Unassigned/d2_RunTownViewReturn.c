extern short d2_ScreenHeight;
extern short d2_ViewportWidth;
extern int d2_DirtyMaxX;
extern int d2_DirtyMaxY;
extern int d2_DirtyMinX;
extern int d2_DirtyMinY;
extern int main_ExitGameLoopFlag;
extern int d2_SceneOverlayModalCount;
extern int d3_ViewportLeft_2;
extern int d3_ViewportTop_2;
extern int d3_ViewportRight_2;
extern int d3_ViewportBottom_2;

void * d2_CreateOverlaySprite(int, int, int, int, char *, int, int);
void d2_FreeOverlaySprite(void *);
void d2_ResetDisplaySurface(void);
void d2_SetHudVisibility(int);
void d2_ShowTownOverviewOverlay(void);
void d2_MarkDialogFormControls(int);
void main_RunFrameLoop(int, int);
/* ADDRESS: GOLD 0x005d71d0 */
void d2_RunTownViewReturn(void)
{
    unsigned char *node;

    node = (unsigned char *)d2_CreateOverlaySprite(0, 0, (int)d2_ViewportWidth, (int)d2_ScreenHeight,
                                                   "BLACK", 0x1e, 1);
    while ((*node & 4) == 0) {
        main_RunFrameLoop(0, 0x24087);
    }

    if (main_ExitGameLoopFlag != 0) {
        d2_ResetDisplaySurface();
        d2_FreeOverlaySprite(node);
        d2_SceneOverlayModalCount = 6;
        return;
    }

    d2_DirtyMinX = d3_ViewportRight_2;
    d2_DirtyMaxX = d3_ViewportLeft_2;
    d2_DirtyMaxY = d3_ViewportTop_2;
    d2_DirtyMinY = d3_ViewportBottom_2;
    d2_ResetDisplaySurface();
    d2_SetHudVisibility(1);
    d2_ShowTownOverviewOverlay();
    d2_MarkDialogFormControls(0);
    d2_FreeOverlaySprite(node);
    d2_CreateOverlaySprite(0, 0, (int)d2_ViewportWidth, (int)d2_ScreenHeight, "BLACK", 0x32, 10);
}
