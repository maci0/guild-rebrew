extern int g_100ef80;
extern int g_100f1bc;
extern int shp_ShapeBlendMode;
extern int shp_SuppressDraw;
#if defined(REBREW_GOLD)
#include <stdio.h>

extern int g_f8a64c;
extern int g_f8a630;
extern int g_6f0450;
extern unsigned char g_14650e4;
extern unsigned char g_1463581;
extern unsigned char g_1464fc4;
extern unsigned char g_1463579;
extern unsigned char g_1463578;
extern unsigned char g_1464fbc;
extern unsigned short g_f8a11c;
extern unsigned int g_f8a640;
extern const char g_5fed80[];
int __cdecl shp_BuildLightTable(signed char bias);
int __cdecl fcn_005de7a2(char *buffer, const char *format, ...);
#endif

/* ADDRESS: GOLDTL 0x00477520 */
/* ADDRESS: GOLDDE 0x00469280 */
/* ADDRESS: GOLD 0x00479de0 */
int __cdecl shp_InitRenderState(int suppressDraw, int blendMode)
{
#if defined(REBREW_GOLD)
    char message[132];
    int redShift, greenShift, blueShift;
    unsigned short mask;
    unsigned int wideMask;

    if (suppressDraw == 0)
        shp_BuildLightTable(0x30);
    g_f8a64c = blendMode;
    g_f8a630 = suppressDraw;
    blueShift = g_1464fbc;
    greenShift = g_1463578;
    redShift = g_1463579;
    g_6f0450 = 1;
    mask = (((1U << (7 - g_1464fc4)) - 1) << blueShift)
         | (((1U << (7 - g_1463581)) - 1) << greenShift)
         | (((1U << (7 - g_14650e4)) - 1) << redShift);
    g_f8a11c = mask;
    wideMask = g_f8a11c;
    g_f8a640 = (wideMask << 16) | wideMask;
    fcn_005de7a2(message, g_5fed80, (int)wideMask, redShift, greenShift, blueShift);
#elif defined(REBREW_GOLDDE)
    shp_ShapeBlendMode = blendMode;
    *(int*) 0x71b914 = 1;
    shp_SuppressDraw = suppressDraw;
    *(unsigned short*) 0xfb66a0 = 0xbdef;
#else
    shp_ShapeBlendMode = blendMode;
    *(int*) 0x7725f4 = 1;
    shp_SuppressDraw = suppressDraw;
    *(unsigned short*) 0x100eb6c = 0xbdef;
#endif
    return 1;
}
