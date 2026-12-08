typedef unsigned char Byte;
typedef struct {
    unsigned int height;
    unsigned int angle;
} CameraPair;
typedef struct {
    char pad[0x211];
    Byte flags;
} Visual;
typedef struct {
    char pad1[0x34];
    Visual *visual;
    char pad2[0x50];
    char *universe;
} Object;

extern Byte g_6f35c4, g_6f35c5, g_6f35c6, g_6f35c7;
extern Byte g_6f35c8, g_6f35c9, g_6f35cb;
extern Byte g_5f122c, g_6f25ac, g_63373c;
extern unsigned int g_fb9260, g_fb91dc, d3_ModelDetailMode;
extern int g_633444, g_6f35cc;
extern unsigned char g_fd7c4c[];
extern int d3_ActiveScene;
extern char *g_6f2308, *g_6f230c;
extern float g_5fbd04, g_6f22d8;
extern char g_fd7ba0[];
extern Object *g_1468ae0[768];
extern CameraPair g_6237d8[], g_6237f0[], g_623808, g_623810;

extern void d3_ClearObjectOverlayCoords(void);
extern void d3_CleanupObjectAuxSlots(void);
extern char d3_VisitSceneNodes(char *, char *, unsigned int, void (*)(void));
extern void d3_InvalidateSceneRenderCache(Byte);
extern void d3_UpdateSceneDetailLevel(int, int);
extern void d3_SelectSceneContext(int, int);
extern void d3_ApplySceneDetailLevel(int, int, int);
extern void d3_SetTextureQuality(Byte, int, Byte, Byte, int);
extern void ch_SetLowPolyMode(Byte);
extern void d3_SetCameraHeightFraction(float);
extern void d3_SetFloorTextureMode(Byte);
extern void d3_ReleaseUnusedSceneObjects(void);
extern void d3_SetHighlightMode(Byte);

/* ADDRESS: GOLD 0x005d5d90 */
void d2_RunIntroCutsceneGate(void)
{
    Byte shadowOption = g_6f35c7;
    unsigned int oldSize = g_fb9260;
    unsigned int shadowSize;
    unsigned int modelDetail = 0;
    Byte shadows = 0;
    Byte modelOption;
    int context;
    Object **slot;
    Object *object;
    Visual *visual;
    unsigned int cameraIndex;

    shadowSize = oldSize;
    if (shadowOption == 0) {
        shadows = g_6f35c7;
        g_5f122c = 1;
        shadowSize = 32;
    } else if (shadowOption == 1) {
        g_5f122c = shadowOption;
        shadowSize = 32;
        shadows = 1;
    } else if (shadowOption == 2) {
        g_5f122c = 0;
        shadowSize = 64;
        shadows = 1;
    }

    if (shadowSize != g_fb9260) {
        d3_VisitSceneNodes((char*) d3_ActiveScene, 0, 64, d3_ClearObjectOverlayCoords);
        d3_VisitSceneNodes((char*) d3_ActiveScene, 0, 64, d3_CleanupObjectAuxSlots);
        g_fb9260 = shadowSize;
        if (shadowSize >= g_fb91dc)
            g_fb9260 = g_fb91dc;
        d3_InvalidateSceneRenderCache(0);
    }

    d3_UpdateSceneDetailLevel(*(int*) g_fd7c4c, 0);
    modelOption = g_6f35c6;
    if (modelOption == 0)
        modelDetail = 2;
    else if (modelOption == 1)
        modelDetail = 4;

    if (modelDetail != d3_ModelDetailMode) {
        context = g_633444;
        d3_ModelDetailMode = modelDetail;
        d3_SelectSceneContext(0, 0);
        d3_ApplySceneDetailLevel(64, 3, 0);
        d3_SelectSceneContext(context, 0);
    }

    d3_SetTextureQuality(g_6f35c8, 0, (Byte)(2 - g_6f35c5), shadows, 0);

    if (g_6f2308 == 0 && g_6f230c == 0)
        g_5fbd04 = 1.0 - (float)(g_6f35cc & 255) * 0.01;

    slot = g_1468ae0;
    do {
        object = *slot;
        if (object != 0 && object->universe == g_fd7ba0) {
            visual = object->visual;
            visual->flags ^= ((g_5f122c << 3) ^ visual->flags) & 8;
        }
        ++slot;
    } while ((long)slot < (long)(g_1468ae0 + 768));

    ch_SetLowPolyMode(g_6f35cb);
    cameraIndex = (unsigned int)g_6f35c9 << 3;
    g_623808 = *(CameraPair *)((char *)g_6237d8 + cameraIndex);
    g_623810 = *(CameraPair *)((char *)g_6237f0 + cameraIndex);

    if (g_6f25ac != 0)
        d3_SetCameraHeightFraction(g_6f22d8);

    if (g_63373c != g_6f35c8)
        d3_SetFloorTextureMode(g_6f35c8);

    context = g_633444;
    d3_SelectSceneContext(0, 1);
    d3_ReleaseUnusedSceneObjects();
    if (g_6f35c4 == 0)
        d3_SetHighlightMode(0);
    else
        d3_SetHighlightMode(1);
    d3_SelectSceneContext(context, 1);
}
