#ifdef REBREW_GOLD
#include <stdio.h>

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
		sprintf(buf, "shp_ShowShapeFromBank:Shapenr is invalidate! Bank:%s", shape + 0xa);
		return 0;
	}
	d2_BlitShape(a, b, c, shape + *(int*) (shape + 0x45 + (unsigned int) frame * 4));
	return 1;
}
#else
/* SIZE 0x1c */
typedef struct {
	char pad0[0x18];
	int* items;
} D2_SPRITE_SET;

int d2_DrawTintedSprite(int, int, int, float, unsigned char, unsigned char, unsigned char);

/* ADDRESS: GOLDTL 0x0047cba0 */
/* ADDRESS: GOLDDETL 0x0046bb70 */
int d2_DrawSpriteFromSet(int x, int y, int unused, D2_SPRITE_SET* set, int idx)
{
	if (set == 0) {
		return 0;
	}
	return d2_DrawTintedSprite(x, y, set->items[idx], 1.0f, 0xc8, 0xc8, 0xc8) != 0;
}
#endif
