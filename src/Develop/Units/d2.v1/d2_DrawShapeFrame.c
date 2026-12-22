#include <stdio.h>
extern char str_shp_ShowShapeFromBank_Shapenr_is_invalidate_Bank[53];

void d2_BlitShape(int a, int b, int c, void* shape);

/* ADDRESS: GOLD 0x0047c6e0 */
/* ADDRESS: GOLDDE 0x0047c6f0 */
int d2_DrawSpriteFromSet(int a, int b, int c, char* shape, unsigned char frame)
{
	char buf[0x80];

	if (shape == 0) {
		return 0;
	}
	if ((unsigned short) frame > *(unsigned short*) (shape + 0x2a)) {
		sprintf(buf, str_shp_ShowShapeFromBank_Shapenr_is_invalidate_Bank, shape + 0xa);
		return 0;
	}
	d2_BlitShape(a, b, c, shape + *(int*) (shape + 0x45 + (unsigned int) frame * 4));
	return 1;
}
