

int d2_DrawTintedSprite(void*, int, void*, float, int, int, int);

/* ADDRESS: GOLDDE 0x0046bb30 */
int d2_DrawSprite(void* x, int y, int unused, void* sprite)
{
	return d2_DrawTintedSprite(x, y, sprite, 1.0f, 0xc8, 0xc8, 0xc8) != 0;
}
