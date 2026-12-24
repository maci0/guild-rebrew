extern int shp_RenderStateReady;
extern unsigned short shp_HalfPixelMask16;
extern int shp_ShapeBlendMode;
extern int shp_SuppressDraw;
#if defined(REBREW_GOLD)
/* clang-format off */
#include <stdio.h>
/* clang-format on */

extern int g_f8a64c;
extern int g_f8a630;
extern unsigned char g_14650e4;
extern unsigned char g_1463581;
extern unsigned char g_1464fc4;
extern unsigned char dd_RedShift;
extern unsigned char dd_GreenShift;
extern unsigned char dd_BlueShift;
extern unsigned short g_f8a11c;
extern unsigned int g_f8a640;
int shp_BuildLightTable(signed char bias);
#endif

/* ADDRESS: GOLDTL 0x00477520 */
/* ADDRESS: GOLDDETL 0x00469280 */
/* ADDRESS: GOLD 0x00479de0 */
/* ADDRESS: GOLDDE 0x00479df0 */
int shp_InitRenderState(int suppressDraw, int blendMode)
{
#if defined(REBREW_GOLD)
	char message[132];
	int redShift, greenShift, blueShift;
	unsigned short mask;
	unsigned int wideMask;

	if (suppressDraw == 0) {
		shp_BuildLightTable(0x30);
	}
	g_f8a64c = blendMode;
	g_f8a630 = suppressDraw;
	blueShift = dd_BlueShift;
	greenShift = dd_GreenShift;
	redShift = dd_RedShift;
	shp_RenderStateReady = 1;
	mask = (((1U << (7 - g_1464fc4)) - 1) << blueShift) | (((1U << (7 - g_1463581)) - 1) << greenShift) |
		   (((1U << (7 - g_14650e4)) - 1) << redShift);
	g_f8a11c = mask;
	wideMask = g_f8a11c;
	g_f8a640 = (wideMask << 16) | wideMask;
	sprintf(message, "HighBitMask:%i rShift:%i gShift:%i bShift:%i", (int) wideMask, redShift, greenShift, blueShift);
#elif defined(REBREW_GOLDDETL)
	shp_ShapeBlendMode = blendMode;
	shp_RenderStateReady = 1;
	shp_SuppressDraw = suppressDraw;
	shp_HalfPixelMask16 = 0xbdef;
#else
	shp_ShapeBlendMode = blendMode;
	shp_RenderStateReady = 1;
	shp_SuppressDraw = suppressDraw;
	shp_HalfPixelMask16 = 0xbdef;
#endif
	return 1;
}
