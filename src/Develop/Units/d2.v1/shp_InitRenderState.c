extern int g_100ef80;
extern int g_100f1bc;
extern int shp_ShapeBlendMode;
extern int shp_SuppressDraw;
extern unsigned short shp_HalfPixelMask16;
#if defined(REBREW_GOLD)
#include <stdio.h>

int __cdecl shp_BuildLightTable(signed char bias);
#endif

/* ADDRESS: GOLD 0x00479de0 */
/* ADDRESS: GOLDTL 0x00477520 */
/* ADDRESS: GOLDDE 0x00469280 */
int __cdecl shp_InitRenderState(int suppressDraw, int blendMode)
{
#if defined(REBREW_GOLD)
	char message[0x84];
	int redShift;
	int greenShift;
	int blueShift;
	unsigned int mask;

	if (suppressDraw == 0)
		shp_BuildLightTable(0x30);
	g_100f1bc = blendMode;
	g_100ef80 = suppressDraw;
	blueShift = *(unsigned char*) 0x1464fbc;
	greenShift = *(unsigned char*) 0x1463578;
	redShift = *(unsigned char*) 0x1463579;
	*(int*) 0x6f0450 = 1;
	mask = ((1U << ((7U - *(unsigned char*) 0x14650e4) & 31U)) - 1) << (redShift & 31);
	mask |= ((1U << ((7U - *(unsigned char*) 0x1463581) & 31U)) - 1) << (greenShift & 31);
	mask |= ((1U << ((7U - *(unsigned char*) 0x1464fc4) & 31U)) - 1) << (blueShift & 31);
	mask = (unsigned short) mask;
	*(unsigned short*) 0xf8a11c = mask;
	*(unsigned int*) 0xf8a640 = mask | (mask << 16);
	sprintf(message, "HighBitMask:%i rShift:%i gShift:%i bShift:%i", (int) mask, redShift, greenShift, blueShift);
#elif defined(REBREW_GOLDDE)
	shp_ShapeBlendMode = blendMode;
	*(int*) 0x71b914 = 1;
	shp_SuppressDraw = suppressDraw;
	shp_HalfPixelMask16 = 0xbdef;
#else
	shp_ShapeBlendMode = blendMode;
	*(int*) 0x7725f4 = 1;
	shp_SuppressDraw = suppressDraw;
	*(unsigned short*) 0x100eb6c = 0xbdef;
#endif
	return 1;
}
